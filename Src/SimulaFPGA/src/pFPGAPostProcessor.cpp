#include "pFPGAPostProcessor.h"

//ClassImp(pFPGAPostProcessor);
pFPGAPostProcessor::pFPGAPostProcessor(){
}

pFPGAPostProcessor::~pFPGAPostProcessor(){
}

void pFPGAPostProcessor::PostProcess(){
}

//ClassImp(STD_DEV);
STD_DEV::STD_DEV(pDigitalSignal *In,pFPGAVariable *out,pFPGAVariable *First,pFPGAVariable *Last){
	input=In;
	ifirst=First;
	ilast=Last;
	Out=out;
    //printf("Out=%x\n",Out);
}

STD_DEV::~STD_DEV(){
}

void STD_DEV::PostProcess(){
	if(input==NULL) return;
	Long64_t ff=0;
	if(ifirst!=NULL) ff=ifirst->GetValueL();
	Long64_t ll=200;
	if(ilast!=NULL) ll=ilast->GetValueL();
	if(Out!=NULL) Out->SetValue(input->StdDev(ff,ll));
}

//ClassImp(SIG_AVE);
SIG_AVE::SIG_AVE(pDigitalSignal *In,pFPGAVariable *out,pFPGAVariable *First,pFPGAVariable *Last){
	input=In;
	ifirst=First;
	ilast=Last;
	Out=out;
    //printf("Out=%x\n",Out);
}

SIG_AVE::~SIG_AVE(){
}
	
void SIG_AVE::PostProcess(){
	if(input==NULL) return;
	Long64_t ff=0;
	if(ifirst!=NULL) ff=ifirst->GetValueL();
	Long64_t ll=200;
	if(ilast!=NULL) ll=ilast->GetValueL();
	if(Out!=NULL) Out->SetValue(input->Average(ff,ll));
}

//ClassImp(SNR);
SNR::SNR(pDigitalSignal *In,pFPGAVariable* out,pFPGAVariable* First,pFPGAVariable* Last){
	input=In;
	ifirst=First;
	ilast=Last;
	Out=out;
    //printf("Out=%x\n",Out);
}

SNR::~SNR(){
}

void SNR::PostProcess(){
	if(input==NULL) return;
	Long64_t Max;
	input->MaxMin(&Max,1);
	Long64_t ff=0;
	if(ifirst!=NULL) ff=ifirst->GetValueL();
	Long64_t ll=200;
	if(ilast!=NULL) ll=ilast->GetValueL();
	Double_t noise=input->StdDev(ff,ll);
	if(Out!=NULL) Out->SetValue((double)Max/noise);
}

//ClassImp(TRIG_TIME);
TRIG_TIME::TRIG_TIME(pDigitalSignal *In,pFPGAVariable* out){
	input=In;
	Out=out;
    //printf("Out=%x\n",Out);
}

TRIG_TIME::~TRIG_TIME(){
}

void TRIG_TIME::PostProcess(){
	if(input==NULL) return;
	Long64_t Max;
	Long64_t res=input->MaxMin(&Max,1);
	if(Out!=NULL) Out->SetValue((double)res);
}

/*
ClassImp(ENERGY_PT);
ENERGY_PT::ENERGY_PT(pDigitalSignal *In,int Start,int Del){
	input=In;
	istart=Start;
	del=Del;
}
	
ENERGY_PT::~ENERGY_PT(){
}

Double_t ENERGY_PT::PostProcess(){
	return (Double_t) input->At(istart+del);
}

ClassImp(MAX);
MAX::MAX(pDigitalSignal *In){
	input=In;
}

MAX::~MAX(){
}

Double_t MAX::PostProcess(){
	Long64_t max;
	input->MaxMin(&max,1);
	return (Double_t)max;
}

ClassImp(MAX_WIND);
MAX_WIND::MAX_WIND(pDigitalSignal *In,int Start,int Del,int Wind_Width){
	input=In;
	istart=Start;
	del=Del;
	wlen=Wind_Width;
}

MAX_WIND::~MAX_WIND(){
}

Double_t MAX_WIND::PostProcess(){
	Long64_t max=input->At(istart-del);
	Long64_t temp=max;
	int j;
	for(j=0;j<wlen;j++){
		temp=input->At(istart-del+j);
		if(temp>max) max=temp;
	}
	return (Double_t)max;
}
*/

//ClassImp(DNR);
DNR::DNR(pDigitalSignal *In,pDigitalSignal *trig_Sig,pFPGAVariable *out,pFPGAVariable *First,pFPGAVariable *Last){
		input=In;
		ifirst=First;
		ilast=Last;
		trigSig=trig_Sig;
		Out=out;
        //printf("Out=%x\n",Out);
}

DNR::~DNR(){
}

void DNR::PostProcess(){
	if(input==NULL) return;
	if(trigSig==NULL) return;
	Long64_t Max;
	int res=trigSig->MaxMin(&Max,1);
	Long64_t ff=0;
	if(ifirst!=NULL) ff=ifirst->GetValueL();
	Long64_t ll=200;
	if(ilast!=NULL) ll=ilast->GetValueL();
	Double_t noise=input->StdDev(ff,ll);
	Double_t der=fabs((double)input->At(res-1)-(double)input->At(res-2));
	if(Out!=NULL) Out->SetValue(der/noise);
}
/*
ClassImp(CROSSING_TIME;
 private:
	pDigitalSignal *input;
	int ifirst,ilast;
 public:
	CROSSING_TIME(pDigitalSignal *In,int First=0,int Last=200);
	~CROSSING_TIME();
	Double_t PostProcess();
	ClassDef(CROSSING_TIME,1);
};

ClassImp(CFD_SIG;
 private:
	pDigitalSignal *input;
	int ifirst,ilast;
 public:
	CFD_SIG(pDigitalSignal *In,int First=0,int Last=200);
	~CFD_SIG();
	Double_t PostProcess();
	ClassDef(CFD_SIG,1);
};*/
