//Ottanelli 21-6-17 modified class Settings. Debug variables now declared as arrays, interp and recon coeffs declared as int64_t[] instead of int[] for compatibility with new simulation
#ifndef __SIMULA_CLASSES
#define __SIMULA_CLASSES

#include <vector>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <cmath>
#define NWORD_INTERP 16
#define NWORD_UPSAMPLING 40
/*
#include <TArrayL64.h>
#include <TObject.h>
#include <TGraph.h>
#include <TF1.h>
#include <TH1F.h>
#include <TMath.h>
#include <TRandom.h>
#include <TArrayD.h>
#include <TAxis.h>
#include <TMatrixF.h>
#include <TMatrixD.h>*/


class  dspbo_param{ 
#define STRUCT_PARAM 56
public:
 	unsigned short resolv_time;
	unsigned short range;
	unsigned short gain;
    float gainF;
	unsigned short offset;
	unsigned short pretrig_bl; 
	unsigned short FT_rt;
	unsigned short FT_rt_ft;
	unsigned int   FT_thresh;
	unsigned short FT_holdoff;
	unsigned short FT_bldelay;
	unsigned short FT_bllength;
	unsigned short ST_rt;
	unsigned short ST_rt_ft;
	unsigned short ST_cut;
	unsigned short ST_shift;	
	unsigned short ST_peaktime;
	unsigned int   ST_taupz;
	unsigned short trig_selection; // MSB polarity (0,1)  LSB trigger box value (1,2,3) 
	unsigned short trig_mode; 
	short Polarity;
	unsigned short slow_sh_thr_msw;
	unsigned short slow_sh_thr_lsw;
	unsigned short bspline_shift;
	unsigned short av_lsel;
	unsigned short rec_type;
	unsigned short interp_type;
	unsigned short ena_bl_sub;
	unsigned short ena_pt_veto;
  /* now the algorihms are different for each channel  */
  unsigned short n_algs;
  unsigned short *algs;
  //Methods
  dspbo_param(){};
  dspbo_param(dspbo_param &other);
  unsigned short *ParseData(unsigned short *);
  unsigned short Radar(unsigned short *);
  void print();
  virtual ~dspbo_param(){};
};

class dspbo_data { 
#define STRUCT_DATA 456
public:
  unsigned short netid;
  unsigned short vsn;
  unsigned short group;        
  dspbo_param dsp_par[8];

  //Methods
  dspbo_data(){};
   unsigned short GetVsn();
   unsigned short GetNetId();
   dspbo_param* GetChannelParam(int);
   unsigned short *ParseData(unsigned short *);
   unsigned short Radar(unsigned short *);
   virtual ~dspbo_data(){};
};


#endif
