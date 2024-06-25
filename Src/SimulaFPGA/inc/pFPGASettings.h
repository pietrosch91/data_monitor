#ifndef __FPGA_SETTINGS
#define __FPGA_SETTINGS



#include <TObject.h>
#include <TGraph.h>
#include <TF1.h>
#include <TH1F.h>
#include <TMath.h>
#include <TRandom.h>
#include <TArrayD.h>
#include <TAxis.h>
#include <TMatrixF.h>
#include <TMatrixD.h>


#include  <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <cstdio>
#include <fstream>
#include "dspbo_board_parameters.h"



class Settings{
private:
  dspbo_param *Setting;
public:
 	//generated from Setting
	Long64_t BL_HOLDTIME;
	Long64_t TRAP_TAU;
	unsigned int Trap_TauPZ;
	int SPL_AV_LSEL,SPL_AV_BYPASS;
	Long64_t interp_coeff[NWORD_INTERP];
	Long64_t rec_coeff[NWORD_UPSAMPLING];
	//Accumulator values for offset compensation
	Long64_t TRAP_ACCU1[3];
	Long64_t TRAP_ACCU2[2];
	Long64_t TRIG_MA[4];
	Long64_t BS_MA[2];
	Long64_t PRET_LONG;
	//output variables
	Long64_t MAX_CURR;
	Long64_t ENERGY;
	//Clock
	static int ICLK;
  //Methods
  void Init_Tau();
  void Init_Av_Lsel();
  void Init_Interp_Coeff();
  void Init_Rec_Coeff();
  void Init();
  void Default();
  Settings();
  Settings(dspbo_param *);

  void SetDebugData(std::vector<unsigned short>);
  void SetDebugData();
  dspbo_param* GetParams();
};


#endif
