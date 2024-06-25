#include "garf_parsed_vsn.h"
#include <cmath>


void garf_parsed_vsn::reset(){
    dsp_scaling=0;
    dsp_bl=0;
    dsp_rawmax=0;
    dsp_slow=0;
    dsp_fast=0;
    dsp_slowpsa=0;
    dsp_max_pos=-1;
    dsp_tcfd=0;
    dsp_trise=0;
//     dsp_tref=0;
    fpga_e=0;
    fpga_i=0;
    vsn_ok=false;
}

#define Nrecurr 3

double garf_parsed_vsn::DO_CFD_INTERP(garf_algo &rawdata,size_t offset,double soglia){
     const double data[4]={rawdata[offset+2],rawdata[offset+3],rawdata[offset+4],rawdata[offset+5]};
     double fmax=(dsp_rawmax-dsp_bl)*soglia+dsp_bl;
     double xi0=(fmax-data[1])/(data[1+1]-data[1]);
     double a3=0.5*data[1]-(1./6.)*data[1-1]+(1./6.)*data[1+2]-0.5*data[1+1];
     double a2=(-data[1] + 0.5*data[1+1] + 0.5*data[1-1]);
     double a1=(- 0.5* data[1] - 1./6. *data[1+2]+ data[1+1] - 1./3.* data[1-1]);
     double a0=data[1];
     double xi=xi0;
	 for(int rec=0;rec<Nrecurr;rec++) xi += (fmax-a0-a1*xi-a2*xi*xi-a3*xi*xi*xi)/(a1+2*a2*xi+3*a3*xi*xi);
     double res=(1+xi)+rawdata[offset+1];
     res *= 8.;
     return res;
}

bool garf_parsed_vsn::parse_algo(uint8_t algo_id,garf_vsn& raw){
    if(!raw.has_algo(algo_id)) return false;
    garf_algo data;
    switch(algo_id){
        case ALG_DSP_MAX_LB:
            {
                data=raw[algo_id];
                dsp_rawmax=(double)data[2];
                uint32_t v_bl=((uint32_t)data[0]<<16)+data[1];
                dsp_bl=(double)v_bl/16.;
                if(data.get_size()==4){
                    dsp_max_pos=8.*(double)data[3];
                }
            }
            break;
        case ALG_DSP_SCALING:
            data=raw[algo_id];
            dsp_scaling=(double)data[0];
            break;
        case ALG_DSP_SLOW_MAX:
            {
                data=raw[algo_id];
                uint32_t v_slow=((uint32_t)data[1]<<16)+data[0];
                dsp_slow=(double)v_slow/pow(2.,dsp_scaling);
            }
            break;
        case ALG_DSP_FAST_MAX:
            {
                data=raw[algo_id];
                uint32_t v_fast=((uint32_t)data[1]<<16)+data[0];
                dsp_fast=(double)v_fast/pow(2.,dsp_scaling);;
            }
            break;
        case ALG_DSP_LIN_CFD:
            {
                data=raw[algo_id];
                double k0A=(double)data[0];
                double k0BC=(double)data[1];
                dsp_tcfd=(k0A/(1<<15)+k0BC)*8.;
            }
            break;
        case ALG_DSP_TZERO_CUB:
            data=raw[algo_id];
            dsp_tcfd=DO_CFD_INTERP(data,0,0.25);
            break;
        case ALG_DSP_RISETIME:
            {
                data=raw[algo_id];
                double tcfd1=DO_CFD_INTERP(data,0,1./8.);
                double tcfd2=DO_CFD_INTERP(data,6,5./8.);
                dsp_trise=tcfd2-tcfd1;
            }
            break;
        case ALG_FPGA_E_I:
            {
                data=raw[algo_id];
                uint32_t v_e=((uint32_t)data[1])<<16 + data[0];
                uint32_t v_i=((uint32_t)data[3])<<16 + data[2];
                fpga_e=(double)v_e;
                fpga_i=(double)v_i;
            }
            break;
        default:
            break;
    }
    return true;
}

void garf_parsed_vsn::parse(std::istringstream &iss){
    reset();
    garf_vsn rawdata(iss);

    vsn=rawdata.get_vsn();
    vsn_ev=rawdata.get_vsn_ev();
    if(!parse_algo(ALG_DSP_MAX_LB,rawdata)) return;
    if(!parse_algo(ALG_DSP_SCALING,rawdata)) return;
    parse_algo(ALG_DSP_SLOW_MAX,rawdata);
    parse_algo(ALG_DSP_FAST_MAX,rawdata);
    dsp_slowpsa=dsp_slow-4*dsp_fast;
    if(!parse_algo(ALG_DSP_TZERO_CUB,rawdata)){
        parse_algo(ALG_DSP_LIN_CFD,rawdata);
    }
    parse_algo(ALG_DSP_RISETIME,rawdata);
    parse_algo(ALG_FPGA_E_I,rawdata);
    vsn_ok=true;
}




garf_parsed_vsn::garf_parsed_vsn(std::istringstream &iss){
   parse(iss);
}

garf_parsed_vsn::garf_parsed_vsn(){
    reset();
}

uint16_t garf_parsed_vsn::get_vsn() const{
    return vsn;
}

uint16_t garf_parsed_vsn::get_vsn_ev() const{
    return vsn_ev;
}


uint8_t string2id(const char* str){
    if(!strcmp(str,"dsp_scaling")){
        return ID_DSP_SCALING;
    }
    else if(!strcmp(str,"dsp_bl")){
        return ID_DSP_BL;
    }
    else if(!strcmp(str,"dsp_rawmax")){
        return ID_DSP_RAWMAX;
    }
    else if(!strcmp(str,"dsp_slow")){
        return ID_DSP_SLOW;
    }
    else if(!strcmp(str,"dsp_fast")){
        return ID_DSP_FAST;
    }
    else if(!strcmp(str,"dsp_slowpsa")){
        return ID_DSP_SLOWPSA;
    }
    else if(!strcmp(str,"dsp_max_pos")){
        return ID_DSP_MAX_POS;
    }
    else if(!strcmp(str,"dsp_tcfd")){
        return ID_DSP_TCFD;
    }
    else if(!strcmp(str,"dsp_trise")){
        return ID_DSP_TRISE;
    }
    else if(!strcmp(str,"fpga_e")){
        return ID_FPGA_E;
    }
    else if(!strcmp(str,"fpga_i")){
        return ID_FPGA_I;
    }
    else{
        return 0xFF;
    }
}
