// #include "garf_parsed_vsn.h"
#include "monitor_event.h"
#include "monitor_channel.h"
// #include "monitor_manager.h"
#include "monitor_configuration.h"
#include "monitor_calibrator.h"
#include "dspbo_board_parameters.h"

#define BIG2LITTLE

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


bool garf_parse_vsn_fast(monitor_event* event,uint16_t vsn,const uint32_t* udata,size_t vsn_len){
    monitor_channel *cc=event->get_next_empty();
    if(cc==nullptr){
//      printf("Reached channel limit\n");
        return false;
    }
    bool debug=false;
//     if(vsn==2030) debug=true;


    cc->reset();
    cc->set_channel(vsn);
    const uint16_t *udata16=(const uint16_t *)udata; //Only the odd data are meaningful

    const uint16_t *algodata;
    if(debug){
        for(int i=0;i<2*vsn_len;i++){
            printf("%4.4x ",udata16[i]);
        }
        printf("\n");
    }
    size_t start_algo=1; //skip first data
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
        algodata=udata16+2*start_algo;
        algo_id=(uint8_t)((algodata[0]>>8) & 0xFF);
        if(algo_id & 0x80) algo_id = algo_id & 0x7F;
        algo_len=(size_t)(algodata[0] & 0xFF);
        if(debug) printf("Parsing algo %d with %d data\n",algo_id,algo_len);
        algodata+=2;  //Now points to the effective data
        //parse algo
        switch(algo_id){
            case ALG_DSP_MAX_LB:
                {
                    v_dsp_rawmax=(double)algodata[4];
                    uint32_t v_bl=((uint32_t)algodata[0]<<16)+algodata[2];
                    v_dsp_bl=(double)v_bl/16.;
                    if(algo_len==4){
                        v_dsp_max_pos=8.*(double)algodata[6];
                    }
                }
                break;
            case ALG_DSP_SCALING:
                v_dsp_scaling=(double)algodata[0];
                break;
            case ALG_DSP_SLOW_MAX:
                {
                    uint32_t v_slow=((uint32_t)algodata[2]<<16)+algodata[0];
                    v_dsp_slow=(double)v_slow/pow(2.,v_dsp_scaling);
                    if(debug) printf("slow_value = %lf\n",v_dsp_slow);
                }
                break;
            case ALG_DSP_FAST_MAX:
                {
                    uint32_t v_fast=((uint32_t)algodata[2]<<16)+algodata[0];
                    v_dsp_fast=(double)v_fast/pow(2.,v_dsp_scaling);;
                }
                break;
            case ALG_DSP_LIN_CFD:
                {
                    double k0A=(double)algodata[0];
                    double k0BC=(double)algodata[2];
                    v_dsp_tcfd=(k0A/(1<<15)+k0BC)*8.;
                }
                break;
            case ALG_DSP_TZERO_CUB:
                v_dsp_tcfd=FAST_CFD_INTERP(algodata[2],algodata[4],algodata[6],algodata[8],algodata[10],v_dsp_rawmax,v_dsp_bl,0.25);
                break;
            case ALG_DSP_RISETIME:
                {
                    double tcfd1=FAST_CFD_INTERP(algodata[2],algodata[4],algodata[6],algodata[8],algodata[10],v_dsp_rawmax,v_dsp_bl,1./8.);
                    double tcfd2=FAST_CFD_INTERP(algodata[12],algodata[14],algodata[16],algodata[18],algodata[20],v_dsp_rawmax,v_dsp_bl,5./8.);
                    v_dsp_trise=tcfd2-tcfd1;
                }
                break;
            case ALG_FPGA_E_I:
                {
//                 data=raw[algo_id];
                    uint32_t v_e=((uint32_t)algodata[2])<<16 + algodata[0];
                    uint32_t v_i=((uint32_t)algodata[6])<<16 + algodata[4];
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
    if(debug){
        for(int i=0;i<11;i++) printf("%lf  ",(*cc)[i]);
        printf("\nEnded VSN %d Parsing\n",vsn);
    }
    return true;
}


bool garf_parse_fast(std::string *data,monitor_event* event){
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
    event->map_event();/*
#ifdef BIG2LITTLE
    big2little(data);
#endif*/
    return true;
}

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
