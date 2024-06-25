#include "pFPGASimulatorBis.h"
void pFPGASimulatorBis::InitFromFile(char *fname){//,int isembedded,string emb_name){
	printf("Init from file\n");
	pFPGANetlistParser::ParseFile(fname);//,(char*)(string(fname)+".parsed").c_str());
	input.open((char*)(string(fname)+".parsed").c_str());
	Do_Debug=false;
	NP=NPConst=NPIn=NPOut=NS=NSIn=NSOut=NSInt=NSVis=NPP=NBlocks=NDebuggers=0;
	int nRead;//number of entries to read for each stage of the input file
	int nbits,issigned,selectable;//signal characteristics
	string theName;//storing of object names
	int theMult;//storing of object multiplicity
	Long64_t cValL;
	//Double_t cValD;
	int j,k;
	currentSig=currentPar=current_costant=0;

	//Input Signals
	input>>nRead;
	NSIn=nRead;
    //printf("Found %d input signals\n",NSIn);
	for(j=0;j<NSIn;j++){
		input>> theName>>theMult;
		sigMulti.push_back(theMult);
		sigNames.push_back(theName);
		sigProp.push_back(3);//input signal, visible
		signals.push_back(new pDigitalSignal[theMult]);
		currentSig++;
	}
	
	//Output Signals
	input>>nRead;
	NSOut=nRead;
    //printf("Found %d output signals\n",NSOut);
	for(j=0;j<NSOut;j++){
		input>>theName>>theMult>>nbits>>issigned;
		sigMulti.push_back(theMult);
		sigNames.push_back(theName);
		sigProp.push_back(5);//output signal, visible
		signals.push_back(new pDigitalSignal[theMult]);
		for(k=0;k<theMult;k++){
			(signals[currentSig]+k)->SetSigned(issigned);
			(signals[currentSig]+k)->SetNbits(nbits);
		}
		currentSig++;
	}
	
	//Input Parameters
	input>>nRead;
	NPIn=nRead;
    //printf("Found %d user modifiable input parameters\n",NPIn);
	for(j=0;j<NPIn;j++){
		input>>theName>>theMult;
		parMulti.push_back(theMult);
		parNames.push_back(theName);
		parProp.push_back(0);//non constant input parameter
		parameters.push_back(new pFPGAVariable[theMult]);
		for(k=0;k<theMult;k++){
			input>>cValL;
			(parameters[currentPar]+k)->SetValue(cValL);
		}
		currentPar++;
	}
	
	//Output Variables Adding
	input>>nRead;
	NPOut=nRead;
    //printf("Found %d output variables\n",NPOut);
	for(j=0;j<NPOut;j++){
		input>>theName>>theMult;
		parMulti.push_back(theMult);
		parNames.push_back(theName);
		parProp.push_back(2);//non constant output parameter
		parameters.push_back(new pFPGAVariable[theMult]);
		currentPar++;
	}
	
	//Intermediate signals
	input>>nRead;
	NSInt=nRead;
    //printf("Found %d intermediate signals\n",NSInt);
	for(j=0;j<NSInt;j++){
		input>>theName>>theMult>>nbits>>issigned>>selectable;
		sigMulti.push_back(theMult);
		sigNames.push_back(theName);
		sigProp.push_back(8+selectable);//intermediate signal, (visible)
		signals.push_back(new pDigitalSignal[theMult]);
		for(k=0;k<theMult;k++){
			(signals[currentSig]+k)->SetSigned(issigned);
			(signals[currentSig]+k)->SetNbits(nbits);
		}
		currentSig++;
	}
	NS=NSIn+NSOut+NSInt;
	NP=NPIn+NPOut+NPConst;
	PrintSignals();
	PrintParameters();
	
	//BLOCKS
	input>>nRead;
	NBlocks=nRead;
    //printf("Found %d Blocks\n",NBlocks);
	int lastadded=0;
	for(j=0;j<NBlocks;j++){
		lastadded=LoadBlock(input);
	}	
	
	//DEBUGGERS
	input>>nRead;
	NDebuggers=nRead;
    //printf("Found %d debuggers\n",NDebuggers);
	for(j=0;j<NDebuggers;j++) LoadDebugger(input,j);
	
	//POST_PROCESSORS
	input>>nRead;
	NPP=nRead;
    //printf("Found %d post processing units\n",NPP);
	for(j=0;j<NPP;j++) LoadPostProcessor(input,j);
	InitManagers();
	EvalExecPattern();
	input.close();
	UpdateCounters();
}

int pFPGASimulatorBis::LoadBlock(ifstream& InStream){
  string type;
  int loc;
  InStream>>loc>>type;
  string temp;
  int numtype;
  pDigitalSignal **Signals;
  pFPGAVariable **params;
 // int i;
  
  //BLOCK CASE DEFINITION
  numtype=type.compare("SIMPLE_DELAY");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    params=new pFPGAVariable*[1];
    Signals=new pDigitalSignal*[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    //cout<<Signals[0]<<" "<<Signals[1]<<" "<<params[0]<<endl;
    theFirmware.push_back(new SIMPLE_DELAY(Signals[0],Signals[1],params[0]));
    delete[] params;
    delete[] Signals;
    return loc;
  }
  
  numtype=type.compare("SIMPLE_SUB");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[3];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    theFirmware.push_back(new SIMPLE_SUB(Signals[0],Signals[1],Signals[2]));
    delete[] Signals;
    return loc;
  }
  
  numtype=type.compare("CONST_SUB");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable *[1];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new CONST_SUB(Signals[0],Signals[1],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("SIMPLE_SUM");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[3];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    theFirmware.push_back(new SIMPLE_SUM(Signals[0],Signals[1],Signals[2]));
    delete[] Signals;
    return loc;
  }
  
  numtype=type.compare("RETARD_LINE");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    int len=0;
    params=new pFPGAVariable*[1];
    Signals=new pDigitalSignal*[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>len;
    theFirmware.push_back(new RETARD_LINE(len,Signals[0],Signals[1],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("ACCUMULATOR");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    theFirmware.push_back(new ACCUMULATOR(Signals[0],Signals[1]));
    delete[] Signals;
    return loc;
  }
  
  numtype=type.compare("MULTIPLYER");
  if(numtype==0){
    int optype;
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[3];
    params=new pFPGAVariable*[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    params[1]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    if(temp.compare("SUB")==0) optype=SUBTRACT;
    else optype=SUMMATE;
    theFirmware.push_back(new MULTIPLYER(Signals[0],Signals[1],Signals[2],params[0],params[1],optype));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("SHIFTER");
  if(numtype==0){
   // printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable*[1];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new SHIFTER(Signals[0],Signals[1],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("CUTTER");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable*[1];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new CUTTER(Signals[0],Signals[1],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("MOVING_AVERAGE_FIRST");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable*[1];
    InStream>>temp;
    //cout<<temp<<endl;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    //cout<<temp<<endl;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    //cout<<temp<<endl;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    printf("here\n");
    theFirmware.push_back(new MOVING_AVERAGE_FIRST(Signals[0],Signals[1],params[0]));
    printf("here\n");
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("MOVING_AVERAGE_SECOND");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable*[1];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new MOVING_AVERAGE_SECOND(Signals[0],Signals[1],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("SIGNAL_HOLDER");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[3];
    params=new pFPGAVariable *[1];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new SIGNAL_HOLDER(Signals[0],Signals[1],Signals[2],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("TRIG_MAIN");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[5];
    params=new pFPGAVariable *[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[3]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[4]=SearchSignalByName((char*)temp.c_str());    
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    params[1]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new TRIG_MAIN(Signals[0],Signals[1],Signals[2],Signals[3],Signals[4],params[0],params[1]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("AVERAGE");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable *[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    params[1]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new AVERAGE(Signals[0],Signals[1],params[0],params[1]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("BSPLINE_SIGDELAYER");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    theFirmware.push_back(new BSPLINE_SIGDELAYER(Signals[0],Signals[1]));
    delete[] Signals;
    return loc;
  }
  
  numtype=type.compare("SPLINE_SHIFTER");
  if(numtype==0){
   // printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable *[1];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new SPLINE_SHIFTER(Signals[0],Signals[1],params[0]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("MULTIPLYER_U16_S16_X4");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    params=new pFPGAVariable *[4];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    params[0]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    params[1]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    params[2]=SearchInputParByName((char*)temp.c_str(),1);
    InStream>>temp;
    params[3]=SearchInputParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new MULTIPLYER_U16_S16_X4(Signals[0],Signals[1],params[0],params[1],params[2],params[3]));
    delete[] Signals;
    delete[] params;
    return loc;
  }
  
  numtype=type.compare("SIG_ZEROER");
  if(numtype==0){
    //printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[2];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    theFirmware.push_back(new SIG_ZEROER(Signals[0],Signals[1]));
    delete[] Signals;
    return loc;
  }
  
  numtype=type.compare("SIMPLE_COMPARER");
  if(numtype==0){
   // printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[3];
    InStream>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    InStream>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    theFirmware.push_back(new SIMPLE_COMPARER(Signals[0],Signals[1],Signals[2]));
    delete[] Signals;
    return loc;
  }
 
 /* numtype=type.compare("IMAX_MAIN");
  if(numtype==0){
    printf("Adding %s BLOCK.\n",type.c_str());
    Signals=new pDigitalSignal*[3];
    params=new pFPGAVariable *[2];
    input>>temp;
    Signals[0]=SearchSignalByName((char*)temp.c_str());
    input>>temp;
    Signals[1]=SearchSignalByName((char*)temp.c_str());
    input>>temp;
    Signals[2]=SearchSignalByName((char*)temp.c_str());
    input>>temp;
    params[0]=SearchParByName((char*)temp.c_str(),1);
    input>>temp;
    params[1]=SearchParByName((char*)temp.c_str(),1);
    theFirmware.push_back(new IMAX_MAIN(Signals[0],Signals[1],Signals[2],params[0],params[1])(;
    return loc;
  }*/

 return -1;
}

void pFPGASimulatorBis::LoadPostProcessor(ifstream& InStream,int j){
	string type,out_name,in_name;
	InStream>>type>>in_name>>out_name;
	pFPGAVariable *out_ptr=SearchOutputParByName((char*)out_name.c_str());
	string temp;
	int numtype;
	pDigitalSignal *in_ptr=SearchSignalByName((char*)in_name.c_str());
	pDigitalSignal **moreSignals;
	pFPGAVariable **params;
//	int i;
    //printf("Adding %s Post Processor.\n",type.c_str());

	//PPROC CASE DEFINITION
	numtype=type.compare("STD_DEV");
	if(numtype==0){
		params=new pFPGAVariable*[2];
		InStream>>temp;
		params[0]=SearchParByName((char*)temp.c_str(),1);
		InStream>>temp;
		params[1]=SearchParByName((char*)temp.c_str(),1);	
		pprocs.push_back(new STD_DEV(in_ptr,out_ptr,params[0],params[1]));
		delete[] params;
		return;
	}

	numtype=type.compare("SIG_AVE");
	if(numtype==0){
		params=new pFPGAVariable*[2];
		InStream>>temp;
		params[0]=SearchParByName((char*)temp.c_str(),1);
		InStream>>temp;
		params[1]=SearchParByName((char*)temp.c_str(),1);	
		pprocs.push_back(new SIG_AVE(in_ptr,out_ptr,params[0],params[1]));
		delete[] params;
		return;
	}

	numtype=type.compare("SNR");
	if(numtype==0){
		params=new pFPGAVariable*[2];
		InStream>>temp;
		params[0]=SearchParByName((char*)temp.c_str(),1);
		InStream>>temp;
		params[1]=SearchParByName((char*)temp.c_str(),1);	
		pprocs.push_back(new SNR(in_ptr,out_ptr,params[0],params[1]));
		delete[] params;
		return;
	}

	numtype=type.compare("DNR");
	if(numtype==0){
		moreSignals=new pDigitalSignal*[1];
		params=new pFPGAVariable*[2];
		InStream>>temp;
		moreSignals[0]=SearchSignalByName((char*)temp.c_str());
		InStream>>temp;
		params[0]=SearchParByName((char*)temp.c_str(),1);
		InStream>>temp;
		params[1]=SearchParByName((char*)temp.c_str(),1);	
		pprocs.push_back(new DNR(in_ptr,moreSignals[0],out_ptr,params[0],params[1]));
		delete[] moreSignals;
		delete[] params;
		return;
	}
}

void pFPGASimulatorBis::LoadDebugger(ifstream& InStream,int j){
  pDigitalSignal *target;
  int np;
  char targ[200];
  string temp;
  pFPGAVariable *fv,*pret,*byp;
  InStream>>temp;
  target=SearchSignalByName((char*)temp.c_str());
  strcpy(targ,(char*)temp.c_str());
  InStream>>temp;
  fv=SearchInputParByName((char*)temp.c_str(),1);
  InStream>>np;
  InStream>>temp;
  pret=SearchInputParByName((char*)temp.c_str(),1);
  InStream>>temp;
  byp=SearchInputParByName((char*)temp.c_str(),1);
  
  //modify....
  int tint;
  InStream>>tint;
  debugpoint.push_back(tint);
  //debugpointordered[j]=debugpoint[j];
  //debuggerorder[j]=j;
  debuggers.push_back(new SIGNAL_DEBUGGER(target,fv,np,pret,targ,byp));
  return;
}

void pFPGASimulatorBis::UpdateCounters(){
	NP=NPConst=NPIn=NPOut=NS=NSIn=NSOut=NSInt=NSVis=NPP=NBlocks=NDebuggers=0;
	//Parameters
	int i;
	NP=parameters.size();
	for(i=0;i<NP;i++){
		if(parProp[i] & 1) NPConst++;
		if(parProp[i]==0) NPIn++;
		if(parProp[i]==2) NPOut++;
	}
	NS=signals.size();
	for(i=0;i<NS;i++){
		if(sigProp[i] & 1) NSVis++;
		if(sigProp[i] & 2) NSIn++;
		if(sigProp[i] & 4) NSOut++;
		if(sigProp[i] & 8) NSInt++;
	}
	NPP=pprocs.size();
	NBlocks=theFirmware.size();
	NDebuggers=debuggers.size();
    //printf("Summary of internal structure\n Found %d signals of wich:\n\t%d are input\n\t%d are output\n\t%d are internal\n\t%d are visible\n\n"
    //"Found %d parameters of which:\n\t%d are constant\n\t%d are input\n\t%d are output\n\n", NS,NSIn,NSOut,NSInt,NSVis,NP,NPConst,NPIn,NPOut);
}

void pFPGASimulatorBis::InitManagers(){
	int i;
	//pDigitalSignal ** t=NULL;
	for(i=0;i<NS;i++){
		if(sigProp[i] & 2){
			InputManager.push_back(new pDigitalSignal (1));
			InputNames.push_back(sigNames[i]);
			InputPtr.push_back(signals[i]);
			InputActive.push_back(0);
			InputMulti.push_back(sigMulti[i]);
		}
		if(sigProp[i] & 4){
			OutputManager.push_back(new pDigitalSignal (1));
			OutputNames.push_back(sigNames[i]);
			OutputPtr.push_back(signals[i]);
			OutputActive.push_back(0);
			OutputMulti.push_back(sigMulti[i]);
		}
	}	
	for(i=0;i<NP;i++){
		if(parProp[i]==0){
			InputParManager.push_back(new Long64_t(0));
			InputParNames.push_back(parNames[i]);
			InputParPtr.push_back(parameters[i]);
			InputParActive.push_back(0);
			InputParMulti.push_back(parMulti[i]);
		}
		if(parProp[i]==2){
			OutputParManager.push_back(new Double_t(0));
			OutputParNames.push_back(parNames[i]);
			OutputParPtr.push_back(parameters[i]);
			OutputParActive.push_back(0);
			OutputParMulti.push_back(parMulti[i]);
		}
	}	
}

/*
void pFPGASimulatorBis::OrderDebuggers(){
  int didsomething=0;
  int i;
  int temp;
  do{
    didsomething=0;
    for(i=0;i<NDebuggers-1;i++){
      if(debugpointordered[i]>debugpointordered[i+1]){
	temp=debugpointordered[i+1];
	debugpointordered[i+1]=debugpointordered[i];
	debugpointordered[i]=temp;
	temp=debuggerorder[i+1];
	debuggerorder[i+1]=debuggerorder[i];
	debuggerorder[i]=temp;
	didsomething=1;
      }
    }
  }while(didsomething!=0);
}
*/

void pFPGASimulatorBis::EvalExecPattern(){
  printf("Evaluating execution pattern...\n");
  int jdebug,iblock;
  iblock=0;
  jdebug=0;
  int currfirst=0;
  string currtype="";
  Nexec=0;
  int i;
  for(iblock=0;iblock<NBlocks;iblock++){
	//printf("iblock=%d\n",iblock);
	if(NDebuggers>0){
		while((debugpoint[jdebug]==(iblock-1))&&(jdebug<NDebuggers)){
			if(currtype.compare("STD")==0){
				currtype="";
				type.push_back("STD");
				first.push_back(currfirst);
				last.push_back(iblock-1);
			}
			type.push_back("DEB");
			first.push_back(jdebug++);
			last.push_back(0);
		}
	}
    if(currtype.compare("")==0){
		currtype="STD";
		currfirst=iblock;	
     }
  }
  //close last interval
  if(currtype.compare("STD")==0){
    currtype="";
    type.push_back("STD");
    first.push_back(currfirst);
    last.push_back(iblock-1);
  }
  //check final debuggers
  if(NDebuggers>0){
	while((debugpoint[jdebug]==(iblock-1))&&(jdebug<NDebuggers)){
	  type.push_back("DEB");
      first.push_back(jdebug++);
      last.push_back(0);
	}
  }
  Nexec=type.size();
 // printf("..........Done\n");
  for(i=0;i<Nexec;i++){
    //  cout<<type[i]<<"\t"<<first[i]<<"\t"<<last[i]<<endl;
  }
}



int pFPGASimulatorBis::GetSignalMulti(char* name){
	int i;
	int res;
	string Name(name);
	for(i=0;i<NS;i++){
		if(Name.compare(sigNames[i])==0){
		res=sigMulti[i];
		//if((convnumber>=0)&&(convnumber<inmult[i])) res=&(in[i])+convnumber;
		return res;
		}
	}
	return 0;
}
	
	

int pFPGASimulatorBis::GetParMulti(char* name){
	int i;
	int res;
	string Name(name);
	for(i=0;i<NP;i++){
		if(Name.compare(parNames[i])==0){
		res=parMulti[i];
		//if((convnumber>=0)&&(convnumber<inmult[i])) res=&(in[i])+convnumber;
		return res;
		}
	}
	return 0;
}


 
int pFPGASimulatorBis::SearchInputManagerByName(char* name){
  int i;
  string Name(name);
  int convnumber=-1;
  size_t slashpos=Name.find_first_of('/',0);
  if(slashpos!=string::npos){
    string number=Name.substr(slashpos+1);
    Name=Name.substr(0,slashpos);
    //printf("%s\n%s\n",Name.c_str(),number.c_str());
    istringstream iss(number);
    iss>>convnumber;
    }
  int res=-1;
  for(i=0;i<NSIn;i++){
    if(Name.compare(InputNames[i])==0){
      res=i;
      //if((convnumber>=0)&&(convnumber<inmult[i])) res=&(in[i])+convnumber;
      return res;
    }
  }
  return -1;
}

pDigitalSignal *pFPGASimulatorBis::SearchInputByName(char* name){
	int i;
	string Name(name);
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
        //printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
    }
	pDigitalSignal *res=NULL;
	for(i=0;i<NS;i++){
		if(sigProp[i] & 2){//signal is input
			if(Name.compare(sigNames[i])==0){//name corresponds
				res=signals[i];
				if((convnumber>=0)&&(convnumber<sigMulti[i])) res=res+convnumber;
				return res;
			}
		}
	}
	return NULL;
}

pDigitalSignal* pFPGASimulatorBis::SearchIntermByName(char* name){
	int i;
	string Name(name);
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
        //printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	pDigitalSignal *res=NULL;
	for(i=0;i<NS;i++){
		if(sigProp[i] & 8){//signal is intermediate
			if(Name.compare(sigNames[i])==0){//name corresponds
				res=signals[i];
				if((convnumber>=0)&&(convnumber<sigMulti[i])) res=res+convnumber;
				return res;
			}
		}
	}
	return NULL;
}

pDigitalSignal* pFPGASimulatorBis::SearchOutputByName(char* name){
	int i;
	string Name(name);
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
		printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	pDigitalSignal *res=NULL;
	for(i=0;i<NS;i++){
		if(sigProp[i] & 4){//signal is output
			if(Name.compare(sigNames[i])==0){//name corresponds
				res=signals[i];
				if((convnumber>=0)&&(convnumber<sigMulti[i])) res=res+convnumber;
				return res;
			}
		}
	}
	return NULL;
}


int pFPGASimulatorBis::SearchOutputManagerByName(char* name){
  int i;
  string Name(name);
  int convnumber=-1;
  size_t slashpos=Name.find_first_of('/',0);
  if(slashpos!=string::npos){
    string number=Name.substr(slashpos+1);
    Name=Name.substr(0,slashpos);
    //printf("%s\n%s\n",Name.c_str(),number.c_str());
    istringstream iss(number);
    iss>>convnumber;
  }
  int res=-1;
  for(i=0;i<NSOut;i++){
    if(Name.compare(OutputNames[i])==0){
      res=i;
      //if((convnumber>=0)&&(convnumber<inmult[i])) res=&(in[i])+convnumber;
      return res;
    }
  }
  return -1;
}

pDigitalSignal* pFPGASimulatorBis::SearchVisibleByName(char* name){
	int i;
	string Name(name);
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
        //printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	pDigitalSignal *res=NULL;
	for(i=0;i<NS;i++){
		if(sigProp[i] & 1){//signal is visible
			if(Name.compare(sigNames[i])==0){//name corresponds
				res=signals[i];
				if((convnumber>=0)&&(convnumber<sigMulti[i])) res=res+convnumber;
				return res;
			}
		}
	}	
	return NULL;
}

pDigitalSignal* pFPGASimulatorBis::SearchSignalByName(char* name){
	int i;
	string Name(name);
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
        //printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	pDigitalSignal *res=NULL;
	for(i=0;i<NS;i++){
		if(Name.compare(sigNames[i])==0){//name corresponds
			res=signals[i];
			if((convnumber>=0)&&(convnumber<sigMulti[i])) res=res+convnumber;
			return res;
		}
	}	
	return NULL;
}

pFPGAVariable* pFPGASimulatorBis::SearchInputParByName(char* name,int createifcostant){
	string Name(name);
	if(createifcostant!=0){
		if(Name.compare("CONST")==0){
			ios state(NULL);
			state.copyfmt(input);
			Long64_t temp;
			input>>hex>>temp;
            //printf("Found Constant parameter, value = %Ld\n",temp);
			input.copyfmt(state);
			/*char *numero;
			sprintf(numero,"%Ld",current_costant);
			printf("here1\n");
			string theName(numero);*/
			char number[100];
			sprintf(number,"CONST_%d",current_costant);
			string theName=number;
			//string theName="CONST_"+std::to_string(current_costant);
			parMulti.push_back(1);
			parNames.push_back(theName);
			parProp.push_back(1);//constant input parameter
			//printf("here2\n");
			parameters.push_back(new pFPGAVariable(temp));
			currentPar++;
			current_costant++;
			return parameters[currentPar-1];
		}
	}	
	int i;
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
        //printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	pFPGAVariable *res=NULL;
	for(i=0;i<NP;i++){
		if(!(parProp[i] & 2)){//is input
			if(Name.compare(parNames[i])==0){//name corresponds
				res=parameters[i];
				if((convnumber>=0)&&(convnumber<parMulti[i])) res=res+convnumber;
				return res;
			}
		}
	}
	return NULL;
}

int pFPGASimulatorBis::SearchInputParManagerByName(char* name){
  int i;
  string Name(name);
  int convnumber=-1;
  size_t slashpos=Name.find_first_of('/',0);
  if(slashpos!=string::npos){
    string number=Name.substr(slashpos+1);
    Name=Name.substr(0,slashpos);
    //printf("%s\n%s\n",Name.c_str(),number.c_str());
    istringstream iss(number);
    iss>>convnumber;
  }
  int res=-1;
  for(i=0;i<NPIn;i++){
    if(Name.compare(InputParNames[i])==0){
      res=i;
      //if((convnumber>=0)&&(convnumber<inmult[i])) res=&(in[i])+convnumber;
      return res;
    }
  }
  return -1;
}

pFPGAVariable* pFPGASimulatorBis::SearchOutputParByName(char* name){
	string Name(name);
	int i;
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
		printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	pFPGAVariable *res=NULL;
	for(i=0;i<NP;i++){
		if(parProp[i] & 2){//parameter is output
			if(Name.compare(parNames[i])==0){
				res=parameters[i];
				if((convnumber>=0)&&(convnumber<parMulti[i])) res=res+convnumber;
				return res;
			}
		}
	}
	return NULL;
}
 
pFPGAVariable* pFPGASimulatorBis::SearchParByName(char * name,int createifcostant){
	pFPGAVariable *res=NULL;
	res=SearchOutputParByName(name);
	if(res==NULL) res=SearchInputParByName(name,createifcostant);
	return res;
}

int pFPGASimulatorBis::SearchOutputParManagerByName(char* name){
	int i;
	string Name(name);
	int convnumber=-1;
	size_t slashpos=Name.find_first_of('/',0);
	if(slashpos!=string::npos){
		string number=Name.substr(slashpos+1);
		Name=Name.substr(0,slashpos);
		printf("%s\n%s\n",Name.c_str(),number.c_str());
		istringstream iss(number);
		iss>>convnumber;
	}
	 int res=-1;
	for(i=0;i<NPOut;i++){
		if(Name.compare(OutputParNames[i])==0){
		res=i;
      //if((convnumber>=0)&&(convnumber<inmult[i])) res=&(in[i])+convnumber;
      return res;
    }
  }
  return -1;
}



//setters
void pFPGASimulatorBis::SetInputSignal(pDigitalSignal *sin,char* name){
  int index=SearchInputManagerByName(name);
  printf("Index=%d\n",index);
  if(index>=0){
	   InputManager[index]=sin;
	   InputActive[index]=1;
   }
  else printf("Input %s does not exist\n",name);
}

void pFPGASimulatorBis::SetInputSignalValue(pDigitalSignal *sin,char* name){
  int index=SearchInputManagerByName(name);
  int i;
  if(index>=0){
	   for(i=0;i<InputMulti[index];i++) *(InputPtr[index]+i)=*(sin+i);
	   InputActive[index]=0;
   }
  else printf("Input %s does not exist\n",name);
}

void pFPGASimulatorBis::SetOutputSignal(pDigitalSignal *sout,char* name){
  int index=SearchOutputManagerByName(name);
  if(index>=0){
	   OutputManager[index]=sout;
	   OutputActive[index]=1;
   }
  else printf("Output %s does not exist\n",name);
 }
 
void pFPGASimulatorBis::UnSetOutputSignal(char* name){
  int index=SearchOutputManagerByName(name);
  if(index>=0){
	  // *OutputManager[index]=sout;
	   OutputActive[index]=0;
   }
  else printf("Output %s does not exist\n",name);
 } 
 
void pFPGASimulatorBis::SetParameter(Long64_t *value,char* name){
	int index=SearchInputParManagerByName(name);
	if(index>=0){
	   InputParManager[index]=value;
       InputParActive[index]=1;
   }
   else printf("Parameter %s does not exist\n",name);
}
				
void pFPGASimulatorBis::SetParameterValue(Long64_t *value,char* name){
	int index=SearchInputParManagerByName(name);
	int i;
	if(index>=0){
	   for(i=0;i<InputParMulti[index];i++) (InputParPtr[index]+i)->SetValue(*(value+i));
       InputParActive[index]=0;
   }
   else printf("Parameter %s does not exist\n",name);
}

void pFPGASimulatorBis::SetParameterValue(Long64_t value,char* name){
	int index=SearchInputParManagerByName(name);
	//int i;
	if(index>=0){
	   InputParPtr[index]->SetValue(value);
       InputParActive[index]=0;
   }
   else printf("Parameter %s does not exist\n",name);
}
void pFPGASimulatorBis::SetVariableCopy(Double_t *value,char* name){
	int index=SearchOutputParManagerByName(name);
	if(index>=0){
	   OutputParManager[index]=value;
	   OutputParActive[index]=1;
   }
   else printf("Variable %s does not exist\n",name);
}

void pFPGASimulatorBis::UnSetVariableCopy(char* name){
  int index=SearchOutputParManagerByName(name);
  if(index>=0){
	  // *OutputManager[index]=sout;
	   OutputParActive[index]=0;
   }
  else printf("Variable %s does not exist\n",name);
}

Long64_t pFPGASimulatorBis::GetInputPar(char* name){
  pFPGAVariable* index=SearchInputParByName(name);
  if(index!=NULL) return index->GetValueL();
  else printf("Parameter %s does not exist\n",name);
  return 0;
}

pDigitalSignal *pFPGASimulatorBis::GetOutputSignal(char* name){
  pDigitalSignal* index=SearchOutputByName(name);
  if(index!=NULL) return index;
  else printf("Output %s does not exist\n",name);
  return index;
}

pDigitalSignal *pFPGASimulatorBis::GetVisibleSignal(char* name){
  pDigitalSignal* index=SearchVisibleByName(name);
  if(index!=NULL) return index;
  else printf("Signal %s does not exist or is not visible\n",name);
  return index;
}


int pFPGASimulatorBis::GetNInputs(){
  return NSIn;
}

int pFPGASimulatorBis::GetNOutputs(){
  return NSOut;
}

int pFPGASimulatorBis::GetNParameters(){
  return NP;
}

int pFPGASimulatorBis::GetNVisibles(){
  return NSVis;
}

int pFPGASimulatorBis::GetNVar(){
	return NPOut;
}

Double_t pFPGASimulatorBis::GetVar(char *name){
	pFPGAVariable* index=SearchOutputParByName(name);
	if(index!=NULL) return index->GetValueD();
	else printf("Variable %s does not exist\n",name);
	return 0;
}


pFPGASimulatorBis::pFPGASimulatorBis(char* fname){//,int isembedded,string emb_name){
  printf("Creating new Simulator\n");
  InitFromFile(fname);//,isembedded,emb_name);
  //temp
 // pproc=new SNR(SearchSignalByName("FS_OUT"),10,100);
}

pFPGASimulatorBis::~pFPGASimulatorBis(){
	//Must Be Implemented
}

 int pFPGASimulatorBis::isFPGA(){
   return 1;
 }


void pFPGASimulatorBis::Process(){
  printf("Processing Event\n");
	int i;
	int j;
	int halt=0;
	 //for(i=0;i<NP;i++)printf("%s =%f %Ld\n",parNames[i].c_str(),parameters[i]->GetValueD(),parameters[i]->GetValueL());
		 
	
	
	
    //printf("NIn=%d\n",NSIn);
    //printf("%d\n",InputActive.size());
	//copy inputs
	for(i=0;i<NSIn;i++){
       // printf("%d   %d\n",i,InputActive[i]);
		if(InputActive[i]){
			if(InputManager[i]!=NULL){
              //  printf("Found Active Input Sig manager\n");
				for(j=0;j<InputMulti[i];j++) *(InputPtr[i]+j)=*(InputManager[i]+j);
			}
			else{
				printf("NULLPOINTER!!!!!\n");
				halt=1;
				break;
			}
		}
	}
	for(i=0;i<NPIn;i++){
		if(InputParActive[i]){
			if(InputParManager[i]!=NULL){
			//	printf("Found Active Input Par manager:%s\n",InputParNames[i].c_str());
				for(j=0;j<InputParMulti[i];j++){
				//	printf("InputPtr=%4.4x\n",(InputParPtr[i]+j));
					(InputParPtr[i]+j)->SetValue(*(InputParManager[i]+j));
				//	printf("%Ld %Ld\n",*(InputParManager[i]+j),(InputParPtr[i]+j)->GetValueL());
				}
			}
			else{
				printf("NULLPOINTER!!!!!\n");
				halt=1;
				break;
			}
		}
	}
	if(!halt){
		//find minimum length signal, now choose zero....
		int N=1e8;
		double Ts=1;
		for(i=0;i<NS;i++){
			 if(sigProp[i]&2){
				 if(signals[i]->GetN()<N){
					  N=signals[i]->GetN();
					  Ts=signals[i]->GetTs();
				 }
			}
		}
		for(i=0;i<NS;i++){
			if(!(sigProp[i] & 2)){
				for(j=0;j<sigMulti[i];j++){
					signals[i][j].SetN(N);
					signals[i][j].SetTs(Ts);
				}
			}
		}
		//Reset all blocks;
		for(i=0;i<NBlocks;i++){
            //printf("Resetting Block %d\n",i);
			theFirmware[i]->Reset();
			theFirmware[i]->Init();
            //printf("Resetted\n");
		}
        //printf("Blocks resetted\n");
		int k,fs,ls;
		string extype;
		for(k=0;k<Nexec;k++){
			extype=type[k];
			fs=first[k];
			ls=last[k];
			if(extype.compare("STD")==0){
                //printf("Processing STD BLOCKS %d to %d\n",fs,ls);
				for(i=0;i<=N;i++){
                //	printf("Clock cycle %d\n",i);
					for(j=fs;j<=ls;j++){
                       // printf("Processing block %d\n",j);
                       // theFirmware[j]->Debug();
						theFirmware[j]->Process();

					}
				}
			}
			else if(extype.compare("DEB")==0){
                //printf("Processing DEBUGGER %d\n",fs);
				if(Do_Debug){
					debuggers[fs]->Apply_Correction();
				}
			}    
		}
	}
    printf("Starting post-processing...\n");
	for(i=0;i<NPP;i++) pprocs[i]->PostProcess();
    //printf("Post-processing ended\n");
    //printf("Copying output signals\n");
	for(i=0;i<NSOut;i++){
		if(OutputActive[i]){
			if(OutputManager[i]!=NULL){
				for(j=0;j<OutputMulti[i];j++) *(OutputManager[i]+j)=*(OutputPtr[i]+j);
			}
			else{
				printf("NULLPOINTER!!!!!\n");
			}
		}
	}
	
    //printf("Copying output variables\n");
	//printf("%s:Variables\t%d\n",embed_name.c_str(),NPout);
	for(i=0;i<NPOut;i++){
		if(OutputParActive[i]){
			if(OutputParManager[i]!=NULL){
				for(j=0;j<OutputParMulti[i];j++) *(OutputParManager[i]+j)=(OutputParPtr[i]+j)->GetValueD();
			}
			else{
				printf("NULLPOINTER!!!!!\n");
			}
		}
	}
  printf("Event Processing Ended\n");
}


 void pFPGASimulatorBis::PrintVisibles(){
	 printf("PRINTING VISIBLE SIGNALS\nName\t\t\tWidth\tAddress\n");
	 int j;
	 for(j=0;j<NS;j++){
		 if(sigProp[j]&1){
			 printf("%-20s\t%d\t0x%p\n",sigNames[j].c_str(), sigMulti[j],signals[j]);
		 }
	}
	printf("\n");
}
 
 void pFPGASimulatorBis::PrintSignals(){
	// printf("PRINTING SIGNALS\n/**************************/\n");
	 int j;
	 string vv;
	 printf("PRINTING SIGNALS\nName\t\t\tWidth\tAddress\t\tProperty\n");
	 for(j=0;j<NS;j++){
		  //vv="yes";
		  //if(SearchVisibleByName((char*)innames[j].c_str())==NULL) vv="no";
		  printf("%-20s\t%d\t0x%p\t%d\n",sigNames[j].c_str(), sigMulti[j],signals[j],sigProp[j]);
		}	 
	 }
	 
 void pFPGASimulatorBis::PrintParameters(){
	 printf("PRINTING PARAMETERS\nName\t\t\tWidth\tAddress\t\tValue\n");
	 int j;
	 for(j=0;j<NP;j++) printf("%-20s\t%d\t0x%p\t%lf\n",parNames[j].c_str(), parMulti[j],parameters[j],parameters[j]->GetValueD());
	 printf("\n");
	 }

/*	 
void pFPGASimulatorBis::PrintVariables(){
	 printf("PRINTING Variables\nName\t\t\tWidth\tAddress\t\tValue\n");
	 int j;
	 for(j=0;j<NPout;j++) printf("%-20s\t%d\t0x%4.4x\t%f\n",Poutnames[j].c_str(), Poutmult[j],Pout[j],Pout[j][0]);
	 printf("\n");
	 }
*/

 void pFPGASimulatorBis::PrintBlocks(){}
 
 void pFPGASimulatorBis::PrintDebuggers(){}
 
 void pFPGASimulatorBis::Print(){
	 PrintSignals();
	 PrintParameters();
	 PrintBlocks();
	 PrintDebuggers();
	 }
	 
 void pFPGASimulatorBis::PrintActiveInput(){
     int i;
     for(i=0;i<NSIn;i++){
         printf("%d ",InputActive[i]);
     }
     printf("\n");
 }

/*	 
 void pFPGASimulatorBis::DrawVisibles(){
	 int i,j,k;
	 if(Nvis==0) return;
	 //TCanvas *cc=new TCanvas("cc","cc",800,600);
	 int temp=0;
	 k=0;
	 for(i=0;i<Nvis;i++){
		 for(j=0;j<vismult[i];j++){
			 vis[i][j].SetLineColor((k%9)+1);
			 k++;
			 if(temp==0){
				 temp=1;
				 vis[i][j].Draw("al");
			 }
			 else{
				 vis[i][j].Draw("samel");
			 }
			 vis[i][j].SetLineColor(1);
		 }
	 }
 }
 */
 void pFPGASimulatorBis::DrawSignal(char* name,Option_t *option){
	 pDigitalSignal *temp=GetVisibleSignal(name);
	 if(temp!=NULL) temp->Draw(option);
	 else printf("Signal not found\n");
 }

void pFPGASimulatorBis::SetDebug(bool val){
	Do_Debug=val;
}

void pFPGASimulatorBis::EnableDebug(){
	Do_Debug=true;
}

void pFPGASimulatorBis::DisablDebug(){
	Do_Debug=false;
}

bool pFPGASimulatorBis::GetDebug(){
	return Do_Debug;
}

