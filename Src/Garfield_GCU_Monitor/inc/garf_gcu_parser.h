// #include "garf_parsed_vsn.h"
#include "monitor_event.h"
#include "monitor_channel.h"
// #include "monitor_manager.h"
#include "monitor_configuration.h"
#include "monitor_calibrator.h"
#include "gcu_file_receiver.h"
//#include "dspbo_board_parameters.h"


//#define GCU_PARSER_DEBUG
#define BIG2LITTLE
//OK
void big2little(std::string &data){
    if(data.length()%4!=0){
        printf("Wrong string length\n");
    }
    int nstep=data.length()/4;
    for(int i=0;i<nstep;i++){
        std::swap(data[4*i],data[4*i+3]);
        std::swap(data[4*i+1],data[4*i+2]);
    }
}

void reorder_evt_bytes(std::string &data){
    if(data.length()%4!=0){
        printf("Wrong string length\n");
    }
    int nstep=data.length()/4;
    for(int i=2;i<nstep;i++){
        std::swap(data[4*i],data[4*i+2]);
        std::swap(data[4*i+1],data[4*i+3]);
    }    
}
//OK
void garf_vmap(){
    monitor_configuration::addVariable(std::string("dsp_scaling"),0);
    monitor_configuration::addVariable(std::string("dsp_bl"),1);
    monitor_configuration::addVariable(std::string("dsp_rawmax"),2);
    monitor_configuration::addVariable(std::string("dsp_slow"),3);
    monitor_configuration::addVariable(std::string("dsp_fast"),4);
    monitor_configuration::addVariable(std::string("dsp_slowpsa"),5);
    monitor_configuration::addVariable(std::string("dsp_max_pos"),6);
    monitor_configuration::addVariable(std::string("dsp_tcfd"),7);
    monitor_configuration::addVariable(std::string("dsp_trise"),8);
    monitor_configuration::addVariable(std::string("fpga_e"),9);
    monitor_configuration::addVariable(std::string("fpga_i"),10);
}
//OK
void reset_calibrator(monitor_channel_calibrator *ch){
    ch->calibs[0].reset();
    ch->calibs[1].reset();
    ch->calibs[2].reset();
//     ch->calibs[3].reset();
//     ch->calibs[4].reset();
//     ch->calibs[5].reset();
    ch->calibs[3].set(4096./10e6,500);
    ch->calibs[4].set(4096./10e6,500);
    ch->calibs[5].set(0.7*4096./2e6,500);
    ch->calibs[6].reset();
    ch->calibs[7].reset();
    ch->calibs[8].reset();
    ch->calibs[9].reset();
    ch->calibs[10].reset();
}


#define ALG_DSP_MAX_LB     0
#define ALG_DSP_SCALING    1
#define ALG_DSP_SLOW_SHAPE 2   // no data
#define ALG_DSP_FAST_SHAPE 3   // no data
#define ALG_DSP_SLOW_MAX   4
#define ALG_DSP_FAST_MAX   5
#define ALG_DSP_LIN_CFD    6
#define ALG_DSP_INTA       7
#define ALG_DSP_INTB       8
#define ALG_DSP_TZERO_CUB  9
#define ALG_DSP_SYNC      10
#define ALG_ALL_SAMPLES   11
#define ALG_DSP_RISETIME  12
#define ALG_DSP_BIT_PAT   13
#define ALG_DSP_MICRO     14
#define ALG_DSP_SMOOTH_RT 15
#define ALG_DSP_TRAP_FILT 16
#define ALG_FPGA_E_I      17
#define ALG_FPGA_DEBUG    18

double FAST_CFD_INTERP(uint16_t p0,uint16_t d0,uint16_t d1,uint16_t d2,uint16_t d3,double vmax,double vbl,double soglia){
     const double data[4]={(double)d0,(double)d1,(double)d2,(double)d3};
     double fmax=(vmax-vbl)*soglia+vbl;
     double xi0=(fmax-data[1])/(data[1+1]-data[1]);
     double a3=0.5*data[1]-(1./6.)*data[1-1]+(1./6.)*data[1+2]-0.5*data[1+1];
     double a2=(-data[1] + 0.5*data[1+1] + 0.5*data[1-1]);
     double a1=(- 0.5* data[1] - 1./6. *data[1+2]+ data[1+1] - 1./3.* data[1-1]);
     double a0=data[1];
     double xi=xi0;
	 for(int rec=0;rec<3;rec++) xi += (fmax-a0-a1*xi-a2*xi*xi-a3*xi*xi*xi)/(a1+2*a2*xi+3*a3*xi*xi);
     double res=(1+xi)+(double)p0;
     res *= 8.;
     return res;
}


bool garf_gcu_parse_vsn_fast(monitor_event* event,uint16_t vsn,const uint16_t* udata,size_t vsn_len){
    monitor_channel *cc=event->get_next_empty();
    if(cc==nullptr){
#ifdef GCU_PARSER_DEBUG
        printf("Reached channel limit\n");
#endif
        return false;
    }
    bool debug=true;
//     if(vsn==2030) debug=true;


    cc->reset();
    cc->set_channel(vsn);
    
    const uint16_t *algodata;
#ifdef GCU_PARSER_DEBUG
    if(debug){
        for(int i=0;i<vsn_len;i++){
            printf("%2.2x ",udata[i]);
        }
        printf("\n");
    }
#endif
    size_t start_algo=3; //skip first 3 data
    uint8_t algo_id;
    size_t algo_len;
    size_t end_algo;

    //variabili
    double v_dsp_scaling=0;
    double v_dsp_bl=0;
    double v_dsp_rawmax=0;
    double v_dsp_slow=0;
    double v_dsp_fast=0;
    double v_dsp_slowpsa=0;
    double v_dsp_max_pos=-1;
    double v_dsp_tcfd=0;
    double v_dsp_trise=0;
    double v_fpga_e=0;
    double v_fpga_i=0;

    while(start_algo<vsn_len){
        algodata=udata+start_algo;
        algo_id=(uint8_t)((algodata[0]>>8) & 0xFF);
        if(algo_id & 0x80) algo_id = algo_id & 0x7F;
        algo_len=(size_t)(algodata[0] & 0xFF);
        if(debug) printf("Parsing algo %d with %d data\n",algo_id,algo_len);
        algodata++;  //Now points to the effective data
        //parse algo
        switch(algo_id){
            case ALG_DSP_MAX_LB:
                {
                    v_dsp_rawmax=(double)algodata[2];
                    uint32_t v_bl=((uint32_t)algodata[0]<<16)+algodata[1];
                    v_dsp_bl=(double)v_bl/16.;
                    if(algo_len==4){
                        v_dsp_max_pos=8.*(double)algodata[3];
                    }
                }
                break;
            case ALG_DSP_SCALING:
                v_dsp_scaling=(double)algodata[0];
                break;
            case ALG_DSP_SLOW_MAX:
                {
                    uint32_t v_slow=((uint32_t)algodata[1]<<16)+algodata[0];
                    v_dsp_slow=(double)v_slow/pow(2.,v_dsp_scaling);
                    if(debug) printf("slow_value = %lf\n",v_dsp_slow);
                }
                break;
            case ALG_DSP_FAST_MAX:
                {
                    uint32_t v_fast=((uint32_t)algodata[1]<<16)+algodata[0];
                    v_dsp_fast=(double)v_fast/pow(2.,v_dsp_scaling);;
                }
                break;
            case ALG_DSP_LIN_CFD:
                {
                    double k0A=(double)algodata[0];
                    double k0BC=(double)algodata[1];
                    v_dsp_tcfd=(k0A/(1<<15)+k0BC)*8.;
                }
                break;
            case ALG_DSP_TZERO_CUB:
                v_dsp_tcfd=FAST_CFD_INTERP(algodata[1],algodata[2],algodata[3],algodata[4],algodata[5],v_dsp_rawmax,v_dsp_bl,0.25);
                break;
            case ALG_DSP_RISETIME:
                {
                    double tcfd1=FAST_CFD_INTERP(algodata[1],algodata[2],algodata[3],algodata[4],algodata[5],v_dsp_rawmax,v_dsp_bl,1./8.);
                    double tcfd2=FAST_CFD_INTERP(algodata[6],algodata[7],algodata[8],algodata[9],algodata[10],v_dsp_rawmax,v_dsp_bl,5./8.);
                    v_dsp_trise=tcfd2-tcfd1;
                }
                break;
            case ALG_FPGA_E_I:
                {
//                 data=raw[algo_id];
                    uint32_t v_e=((uint32_t)algodata[1])<<16 + algodata[0];
                    uint32_t v_i=((uint32_t)algodata[3])<<16 + algodata[2];
                    v_fpga_e=(double)v_e;
                    v_fpga_i=(double)v_i;
                }
                break;
            case ALG_ALL_SAMPLES:
                start_algo=vsn_len;
                continue;
            default:
                break;
        }
        start_algo+=algo_len+1;
    }

    v_dsp_slowpsa=v_dsp_slow-4*v_dsp_fast;

    cc->push_data(v_dsp_scaling);
    cc->push_data(v_dsp_bl);
    cc->push_data(v_dsp_rawmax);
    cc->push_data(v_dsp_slow);
    cc->push_data(v_dsp_fast);
    cc->push_data(v_dsp_slowpsa);
    cc->push_data(v_dsp_max_pos);
    cc->push_data(v_dsp_tcfd);
    cc->push_data(v_dsp_trise);
    cc->push_data(v_fpga_e);
    cc->push_data(v_fpga_i);
    event->increment_channel();
#ifdef GCU_PARSER_DEBUG
    if(debug){
        for(int i=0;i<11;i++) printf("%lf  ",(*cc)[i]);
        printf("\nEnded VSN %d Parsing\n",vsn);
    }
#endif
    return true;
}


bool garf_gcu_parse_fast(std::string *data,monitor_event* event){
    //reset the event
    event->prepare_event();
#ifdef GCU_PARSER_DEBUG
    printf("beginning of garf_gcu_parse_fast\n");
#endif
    reorder_evt_bytes(*data);
    const uint16_t *udata=((const uint16_t *)data->c_str())+4; //skip first 4 16bit words containing header and length
    
    const uint16_t evlen_16=data->length()/2-4;
    size_t vsn_start=0;
    size_t vsn_end=0;
    size_t vsn_len;
    uint16_t vsn;
    //loop to find the vsn starting point
    /*Example event with two VSN
    0x07    0x8000  0x18    0x00 //EVENT HEADER (SKIPPED)
    0x14    0x15    0x08//VSN HEADER (VSN LENGTH COUNTER)
    0x04  0x00    0x858   0x8e    0x10a   0x101   0x07    0x402   0x4a9d  0x16    0x502   0xf80d  0x00    0x606   0x00    0x08    0x87  0x86    0x88    0x88    0xffff  //VSN REPORT (INCLUDE FFFF for odd-length reports)
    0x25    0x15  0x08    //VSN HEADER (VSN LENGTH COUNTER)
    0x04  0x00    0xaf8   0xbb    0x2ff   0x101   0x07    0x402   0xa39f  0x0f    0x502   0xbd41  0x03    0x606   0x00    0x1d    0xb1  0xb0    0xb3    0xb3    0xffff  //VSN REPORT (INCLUDE FFFF for odd-length reports)
    */
    while(vsn_start<evlen_16){
        //load VSN
        vsn=udata[vsn_start];
#ifdef GCU_PARSER_DEBUG
        printf("beginning of vsn %d %2.2x %2.2x %2.2x\n",vsn,udata[0],udata[1],udata[2]);
#endif
        vsn_len=udata[vsn_start+1]+2;
        vsn_end=vsn_start+vsn_len-1;
        if(vsn_end%2 ==0) vsn_end++; //correction for odd-length vsn reports
        if(vsn_len<3){
            vsn_start=vsn_end+1;
#ifdef GCU_PARSER_DEBUG
            printf("skipping vsn %d\n",vsn);
#endif
            continue;
        }
#ifdef GCU_PARSER_DEBUG
        printf("parsing of vsn %d\n",vsn);
#endif
        garf_gcu_parse_vsn_fast(event,vsn,udata+vsn_start,vsn_len);
        vsn_start=vsn_end+1;
    }
    event->map_event();
    return true;
}

/*
    //temporaneo! faccio il parsing in una struttura garf_event
    //garf_event _ev(data);
//     printf("Entro nel parser\n");
    //reset the event
    event->prepare_event();
//     printf("Dopo Prepare\n");
#ifdef BIG2LITTLE
    big2little(*data);
#endif
    size_t ev_size=data->length()/4;
    const uint32_t *udata=(const uint32_t *)data->c_str();
    size_t vsn_start=0;
    size_t vsn_end=0;
    size_t vsn_len;
    uint16_t vsn;
    while(vsn_start<ev_size){
        //Check where the next vsn starts
        for(auto i=vsn_start;i<ev_size;i++){
            if(udata[i] & 0x80000000){
                vsn=udata[i] & 0xFFFF;
                vsn_len=i-vsn_start+1;
                vsn_end=i;
                break;
            }
        }
        if(vsn_len<3){
            vsn_start=vsn_end+1;
            continue;
        }
        //Good vsn
        garf_parse_vsn_fast(event,vsn,udata+vsn_start,vsn_len);
        vsn_start=vsn_end+1;
    }
//     printf("Ended Event Parsing\n");
    event->map_event();

    reorder_evt_bytes(*data);
    const uint16_t *udata=(const uint16_t *)data->c_str();
    for(int i=0;i<data->length()/2;i++) printf("0x%2.2x ",udata[i]);
    printf("\n");
    return true;

}*/


void set_mobo_fpga_gain(DB_Entry* board){
    uint16_t b_vsn=board->VSN<<4;
    for(int ch=0;ch<8;ch++){
        ChannelSettings ch_data=board->channels[ch];
        if(!ch_data.ch_enabled) continue;
        if(ch_data.ch_type==TYPE_FI) continue;
        uint16_t c_vsn=b_vsn+ch;
        monitor_channel_calibrator* cc=monitor_configuration::get_channel_calibrator(c_vsn);
        if(cc==nullptr) continue;
        double strt= (double)ch_data.TrapRT;
        double exponent=15.+ch_data.TrapSHIFT-ch_data.TrapCUT;
        double efpga_gain=pow(2.,exponent)*strt;
        cc->calibs[9].set(1./efpga_gain,0);
    }
}

/*
void load_fpga_settings_from_binary(std::string bdata){
    size_t offset=10+sizeof(unsigned short);
    std::string real_data=bdata.substr(offset);
    size_t nbd=real_data.size()/sizeof(dspbo_data);
    dspbo_data* allsettings=(dspbo_data*)real_data.c_str();
//     std::istringstream iss(bdata.substr(offset));
    dspbo_data *bd_settings;
//     uint16_t channel=vsn%10;
//     uint16_t netid_to_search=(vsn-channel)/10;
    for(int bd=0;bd<nbd;bd++){
        bd_settings=allsettings+bd;
        uint16_t vsn=bd_settings->GetVsn();
        for(int i=0;i<8;i++){
            printf("Loadng VSN %d\n",vsn+i);
            int32_t rvsn=vsn+i;
            monitor_channel_calibrator* cc=monitor_configuration::get_channel_calibrator(rvsn);
            if(cc==nullptr) continue;
            dspbo_param *fpga_settings=bd_settings->GetChannelParam(i);
            double strt= (double)fpga_settings->ST_rt;
            double exponent=15.+fpga_settings->ST_shift-fpga_settings->ST_cut;
            double efpga_gain=pow(2.,exponent)*strt;
            cc->calibs[9].set(1./efpga_gain,0);
        }
    }
}

void load_fpga_settings_from_daq_binary(std::string bdata){
//     size_t offset=10+sizeof(unsigned short);
//     std::istringstream iss(bdata.substr(offset));
//     std::string bdata_real=bdata.substr(offset);
    dspbo_data bd_settings;
    unsigned short *dati=(unsigned short*)bdata.c_str();
    int ndati=bdata.size()/2-6;
    dati+=6;
//     FILE *ff=fopen("PARAMETERS.dump","w");
//     for(int i=0;ndati;i++){
//         fprintf(ff,"%2.2x ",dati[i]);
//         if((i%20)==19) fprintf(ff,"\n");
//     }
//     fprintf(ff,"\n");
    size_t nvsn=2*ndati/STRUCT_DATA;
//     uint16_t channel=vsn%10;
//     uint16_t netid_to_search=(vsn-channel)/10;
    for(int i=0;i<nvsn;i++){
//         fprintf(ff,"VSN_START : %2.2x %2.2x %2.2x\n",dati[0],dati[1],dati[2]);
        dati=bd_settings.ParseData(dati);
        uint16_t vsn=bd_settings.GetVsn();
        for(int i=0;i<8;i++){
            int32_t rvsn=vsn+i;
            monitor_channel_calibrator* cc=monitor_configuration::get_channel_calibrator(rvsn);
            if(cc==nullptr) continue;
            dspbo_param *fpga_settings=bd_settings.GetChannelParam(i);
            double strt= (double)fpga_settings->ST_rt;
            double exponent=15.+fpga_settings->ST_shift-fpga_settings->ST_cut;
            double efpga_gain=pow(2.,exponent)*strt;
            cc->calibs[9].set(1./efpga_gain,0);
        }
    }
}

void load_fpga_settings(std::vector<dspbo_data*>* db){
    for(int i=0;i<db->size();i++){
        dspbo_data *bd_settings=(*db)[i];
        if(bd_settings==nullptr) continue;
         uint16_t vsn=bd_settings->GetVsn();
        for(int i=0;i<8;i++){
            printf("Loadng VSN %d\n",vsn+i);
            int32_t rvsn=vsn+i;
            monitor_channel_calibrator* cc=monitor_configuration::get_channel_calibrator(rvsn);
            if(cc==nullptr) continue;
            dspbo_param *fpga_settings=bd_settings->GetChannelParam(i);
            double strt= (double)fpga_settings->ST_rt;
            double exponent=15.+fpga_settings->ST_shift-fpga_settings->ST_cut;
            double efpga_gain=pow(2.,exponent)*strt;
            cc->calibs[9].set(1./efpga_gain,0);
        }
    }
}
*/