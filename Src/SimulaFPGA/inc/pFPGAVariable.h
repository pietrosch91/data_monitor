#ifndef p_FPGAVAR
#define p_FPGAVAR

#include  <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <cstdio>
#include <fstream>
#include <TROOT.h>


using namespace std;

class pFPGAVariable{
	private:
		int type;
		Double_t ValueD;
		Long64_t ValueL;
	public:
		pFPGAVariable(Double_t val=0);
		pFPGAVariable(Long64_t val);
		~pFPGAVariable();
		Double_t GetValueD();
		Long64_t GetValueL();
		void SetValue(Double_t val);
		void SetValue(Long64_t val);
};
#endif
