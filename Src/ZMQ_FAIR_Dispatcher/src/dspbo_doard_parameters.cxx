//Ottanelli 21-6-2017 Modified according to modifications in SimulaClasses.h

#include "dspbo_board_parameters.h"


  
  unsigned short *dspbo_param::ParseData(unsigned short *dati){
    range=Radar(dati++);
    gain=Radar(dati++);
    offset=Radar(dati++);
    pretrig_bl=Radar(dati++);
    FT_rt=Radar(dati++);
    FT_rt_ft=Radar(dati++);
    unsigned short secondo=Radar(dati++);
    FT_thresh=(secondo<<16)|Radar(dati++);
    FT_holdoff=Radar(dati++);
    FT_bldelay=Radar(dati++);
    FT_bllength=Radar(dati++);
    ST_rt=Radar(dati++);
    ST_rt_ft=Radar(dati++);
    ST_cut=Radar(dati++);
    ST_shift=Radar(dati++);
    ST_peaktime=Radar(dati++);
    secondo=Radar(dati++);
    ST_taupz=(secondo<<16)|Radar(dati++);
    trig_selection=Radar(dati++); // MSB polarity (0,1)  LSB trigger box value (1,2,3) 
    slow_sh_thr_msw=Radar(dati++);
    slow_sh_thr_lsw=Radar(dati++);
    bspline_shift=Radar(dati++);
    av_lsel=Radar(dati++);
    rec_type=Radar(dati++);
    interp_type=Radar(dati++);
    ena_bl_sub=1;
	ena_pt_veto=0;
    return dati+3;}
    
  void dspbo_param::print()
  {
   std::cout << "Slow: rt,rt_ft,cut,shift,peak,tau\n" << ST_rt << " " << ST_rt_ft <<
              " " << ST_cut << " " << ST_shift << " " << ST_peaktime << " " << ST_taupz << std::endl;
  }
  
  unsigned short dspbo_param::Radar(unsigned short *dato)
  {
    unsigned short otad=(((*dato)&(0xFF))<<8) | (((*dato)&0xFF00) >> 8);
    return otad;
  };
  
  dspbo_param::dspbo_param(dspbo_param &other){
	resolv_time=other.resolv_time;
	range=other.range;
	gain=other.gain;
    gainF=other.gainF;
	offset=other.offset;
	pretrig_bl=other.pretrig_bl; 
	FT_rt=other.FT_rt;
	FT_rt_ft=other.FT_rt_ft;
	FT_thresh=other.FT_thresh;
	FT_holdoff=other.FT_holdoff;
	FT_bldelay=other.FT_bldelay;
	FT_bllength=other.FT_bllength;
	ST_rt=other.ST_rt;
	ST_rt_ft=other.ST_rt_ft;
	ST_cut=other.ST_cut;
	ST_shift=other.ST_shift;	
	ST_peaktime=other.ST_peaktime;
	ST_taupz=other.ST_taupz;
	trig_mode=other.trig_mode; 
	Polarity=other.Polarity;
	slow_sh_thr_msw=other.slow_sh_thr_msw;
	slow_sh_thr_lsw=other.slow_sh_thr_lsw;
	bspline_shift=other.bspline_shift;
	av_lsel=other.av_lsel;
	rec_type=other.rec_type;
	interp_type=other.interp_type;
	ena_bl_sub=other.ena_bl_sub;
	ena_pt_veto=other.ena_pt_veto;
}
  
  
  
  
  unsigned short dspbo_data::GetVsn(){
    return vsn;
  }
    unsigned short dspbo_data::GetNetId(){
    return netid;
  }
   dspbo_param* dspbo_data::GetChannelParam(int index){
    if((index<0)||(index>7)) return new dspbo_param();
    return &dsp_par[index];
  }
   unsigned short *dspbo_data::ParseData(unsigned short *dati){
    netid=Radar(dati++);
    vsn=Radar(dati++);
    group=*dati;
    dati++;
    dati++;
    for(int j=0;j<8;j++)
      {
	dati=dsp_par[j].ParseData(dati);
      }
    return dati;
  };
    unsigned short dspbo_data::Radar(unsigned short *dato)
  {
    unsigned short otad=(((*dato)&(0xFF))<<8) | (((*dato)&0xFF00) >> 8);
    return otad;
  };
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
