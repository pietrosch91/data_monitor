#include "pFPGAVariable.h"

pFPGAVariable::pFPGAVariable(Double_t val){
	type=0;
	ValueD=val;
}

pFPGAVariable::pFPGAVariable(Long64_t val){
	type=1;
	ValueL=val;
}

pFPGAVariable::~pFPGAVariable(){
}

Double_t pFPGAVariable::GetValueD(){
	Double_t res=ValueD;
	if(type) res=(Double_t)ValueL;
	return res;
}

Long64_t pFPGAVariable::GetValueL(){
	Long64_t res=ValueL;
	if(!type){
		 res=(Long64_t)ValueD;
		 printf("Warning: converting double to long\n");
	 }
	 return res;
 }
 
void pFPGAVariable::SetValue(Double_t val){
	type=0;
	ValueD=val;
	ValueL=0;
}
	
void pFPGAVariable::SetValue(Long64_t val){
	type=1;
	ValueL=val;
	ValueD=0;
}
