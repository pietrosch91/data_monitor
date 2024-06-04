#ifndef p_FPGASIMULATORB
#define p_FPGASIMULATORB

#include  <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <cstdio>
#include <fstream>
#include "pDigitalSignal.h"
#include "pFPGANetlistParser.h"
#include "pFPGAVariable.h"
#include "pFPGABlock.h"
#include "pFPGAPostProcessor.h"



using namespace std;

class pFPGASimulatorBis : public BLOCK{
 private:
  bool Do_Debug;
  ifstream input;
  int current_costant;
//Variables:
  int currentPar;
  int NP,NPConst,NPIn,NPOut;
  vector<pFPGAVariable *> parameters;
  vector<int> parMulti;
  vector<string> parNames;
  vector<int> parProp; //2 bits: bits 0->constant/not constant bits 1->directionality
  //input manager
  vector<Long64_t*> InputParManager;
  vector<string> InputParNames;
  vector<pFPGAVariable*> InputParPtr;
  vector<int> InputParActive;
  vector<int> InputParMulti;
  //output manager
  vector<Double_t*> OutputParManager;
  vector<string> OutputParNames;
  vector<pFPGAVariable*> OutputParPtr;
  vector<int> OutputParActive;
  vector<int> OutputParMulti;

//Signals
	int currentSig;
	int NS,NSIn,NSOut,NSInt,NSVis;
	vector<pDigitalSignal *> signals;
	vector<int> sigMulti;
	vector<string> sigNames;
	vector<int> sigProp;
    //input manager
    vector<pDigitalSignal*> InputManager;
    vector<string> InputNames;
    vector<pDigitalSignal*> InputPtr;
    vector<int> InputActive;
    vector<int> InputMulti;
    //output manager
    vector<pDigitalSignal*> OutputManager;
    vector<string> OutputNames;
    vector<pDigitalSignal*> OutputPtr;
    vector<int> OutputActive;
    vector<int> OutputMulti;

//PostProcessors
  int NPP;
  vector<pFPGAPostProcessor *> pprocs;

//Blocks
	int NBlocks;
	vector<BLOCK *> theFirmware;
  
//Debuggers//check and review
  int NDebuggers;
  vector<SIGNAL_DEBUGGER *> debuggers;
  vector<int> debugpoint;
  int *debugpointordered;
  int *debuggerorder;
  
  //execute pattern
  int Nexec;
  vector<string> type;
  vector<int> first;
  vector<int> last;
 
  //Methods
  void InitFromFile(char *fname);
  void ParseEmbeddedFile(ifstream& InStream);//,int isembedded,string emb_name);//embedding not treated in same way....
  int LoadBlock(ifstream& InStream);
  void LoadPostProcessor(ifstream& InStream,int j);
  void LoadDebugger(ifstream& InStream,int j);
  void UpdateCounters();
  void InitManagers();
  //void OrderDebuggers();//not needed!
  void EvalExecPattern();
  
  int GetSignalMulti(char* name);
  int GetParMulti(char* name);
  
  int SearchInputManagerByName(char* name);
  pDigitalSignal* SearchInputByName(char* name);
  pDigitalSignal* SearchIntermByName(char* name);
  pDigitalSignal* SearchOutputByName(char* name);
  int SearchOutputManagerByName(char* name);
  pDigitalSignal* SearchVisibleByName(char* name);
  pDigitalSignal* SearchSignalByName(char* name);
  
  pFPGAVariable * SearchInputParByName(char* name,int createifcostant=0);
  int SearchInputParManagerByName(char* name);
  pFPGAVariable * SearchOutputParByName(char* name);
  int SearchOutputParManagerByName(char* name);
  pFPGAVariable*  SearchParByName(char * name,int createifcostant=0);
  
 
 
 public:
 //debug
 void SetDebug(bool val);
 void EnableDebug();
 void DisablDebug();
 bool GetDebug();
 //Printers
 void PrintVisibles();
 void PrintSignals();
 void PrintParameters();
// void PrintVariables();
 void PrintBlocks();
 void PrintDebuggers();
 void Print();
 void PrintActiveInput();
// void DrawVisibles();
  void DrawSignal(char* name,Option_t *option="al");
  pFPGASimulatorBis(char* fname=(char*)"");//,int isembedded=0,string emb_name="");
  void SetInputSignal(pDigitalSignal *sin,char* name);
  void SetInputSignalValue(pDigitalSignal *sin,char* name);
  void SetOutputSignal(pDigitalSignal *sout,char* name);
  void UnSetOutputSignal(char* name);
  void SetParameter(Long64_t *value,char* name);
  void SetParameterValue(Long64_t *value,char* name);
  void SetParameterValue(Long64_t value,char* name);
  void SetVariableCopy(Double_t *value,char* name);
  void UnSetVariableCopy(char* name);
  Long64_t GetInputPar(char* name);
  pDigitalSignal* GetOutputSignal(char* name);
  pDigitalSignal* GetVisibleSignal(char* name);
  int GetNInputs();
  int GetNOutputs();
  int GetNParameters();
  int GetNVisibles();
  int* GetVisibleMulti();
  int GetNVar();
  int* GetVarMulti();
  Double_t GetVar(char *name);
  virtual ~pFPGASimulatorBis();
  int isFPGA();
  void Process();
  //ClassDef(pFPGASimulatorBis,7);
};

#endif
