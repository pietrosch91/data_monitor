#ifndef p_FPGAPP
#define p_FPGAPP

#include  <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <cstdio>
#include <fstream>
#include "pDigitalSignal.h"
#include "pFPGAVariable.h"


using namespace std;

class pFPGAPostProcessor {
 public:
	pFPGAPostProcessor();
	virtual ~pFPGAPostProcessor();
	virtual void PostProcess();
//	ClassDef(pFPGAPostProcessor,1);
};

class STD_DEV : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	pFPGAVariable *ifirst,*ilast;
	pFPGAVariable *Out;
 public:
	STD_DEV(pDigitalSignal *In,pFPGAVariable* out=NULL,pFPGAVariable *First=NULL,pFPGAVariable *Last=NULL);
	~STD_DEV();
	void PostProcess();
	//ClassDef(STD_DEV,1);
};

class SIG_AVE : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	pFPGAVariable *ifirst,*ilast;
	pFPGAVariable *Out;
 public:
	SIG_AVE(pDigitalSignal *In,pFPGAVariable* out=NULL,pFPGAVariable *First=NULL,pFPGAVariable *Last=NULL);
	~SIG_AVE();
	void PostProcess();
	//ClassDef(SIG_AVE,1);
};

class SNR : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	pFPGAVariable *ifirst,*ilast;
	pFPGAVariable *Out;
 public:
	SNR(pDigitalSignal *In,pFPGAVariable *out=NULL,pFPGAVariable *First=NULL,pFPGAVariable *Last=NULL);
	~SNR();
	void PostProcess();
	//ClassDef(SNR,1);
};

class TRIG_TIME : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	pFPGAVariable *Out;
 public:
	TRIG_TIME(pDigitalSignal *In,pFPGAVariable *out=NULL);
	~TRIG_TIME();
	void PostProcess();
	//ClassDef(TRIG_TIME,1);
};
/*
class ENERGY_PT : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	int istart,del;
 public:
	ENERGY_PT(pDigitalSignal *In,int Start=0,int Del=200);
	~ENERGY_PT();
	Double_t PostProcess();
	ClassDef(ENERGY_PT,1);
};

class MAX : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	//int ifirst,ilast;
 public:
	MAX(pDigitalSignal *In);
	~MAX();
	Double_t PostProcess();
	ClassDef(MAX,1);
};

class MAX_WIND : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	int istart,del,wlen;
 public:
	MAX_WIND(pDigitalSignal *In,int Start=0,int Del=0,int Wind_Width=100);
	~MAX_WIND();
	Double_t PostProcess();
	ClassDef(MAX_WIND,1);
};*/

class DNR : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	pDigitalSignal *trigSig;
	pFPGAVariable *Out;
	pFPGAVariable *ifirst,*ilast;
 public:
	DNR(pDigitalSignal *In,pDigitalSignal *trig_Sig,pFPGAVariable* out,pFPGAVariable *First,pFPGAVariable *Last);
	~DNR();
	void PostProcess();
	//ClassDef(DNR,1);
};
/*
class CROSSING_TIME : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	int ifirst,ilast;
 public:
	CROSSING_TIME(pDigitalSignal *In,int First=0,int Last=200);
	~CROSSING_TIME();
	Double_t PostProcess();
	ClassDef(CROSSING_TIME,1);
};

class CFD_SIG : public pFPGAPostProcessor {
 private:
	pDigitalSignal *input;
	int ifirst,ilast;
 public:
	CFD_SIG(pDigitalSignal *In,int First=0,int Last=200);
	~CFD_SIG();
	Double_t PostProcess();
	ClassDef(CFD_SIG,1);
};*/
#endif
