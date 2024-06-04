#ifndef p_FPGABLOCK
#define p_FPGABLOCK

#include "pDigitalSignal.h"
#include "pFPGAVariable.h"
#define SUBTRACT 0
#define SUMMATE 1
#define MULTIPLYER_DELAY 3
#define DEBUG_AT_END



class BLOCK{//done
protected:
  int ICLK;
public:
  BLOCK();
  virtual ~BLOCK();
  virtual void Process();
  virtual void Init();
  virtual void Reset();
  virtual void Debug();
  virtual int isFPGA();
  //ClassDef(BLOCK,7);
};

//Basic blocks(not defined) for Latch,Sum and Subtract;
class SIMPLE_DELAY : public BLOCK{//done
 public:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable *del;
  int delay;
 public:
  SIMPLE_DELAY(pFPGAVariable *Del=NULL);
  SIMPLE_DELAY(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *Del=NULL);
  ~SIMPLE_DELAY();
  void Process();
  void Init();
  void Debug();
  //ClassDef(SIMPLE_DELAY,7);
};

class SIMPLE_SUM : public BLOCK{//done
public:
  pDigitalSignal *in1;
  pDigitalSignal *in2;
  pDigitalSignal *out;
  Long64_t *Delay;
 public:
  SIMPLE_SUM(Long64_t *Del=NULL);  
  SIMPLE_SUM(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT,Long64_t *Del=NULL);
  ~SIMPLE_SUM();
  void Process();
  void Debug();
  //ClassDef(SIMPLE_SUM,7);
};

class SIMPLE_SUB : public BLOCK{//done
public:
  pDigitalSignal *in1;
  pDigitalSignal *in2;
  pDigitalSignal *out;
  Long64_t *Delay;
 public:
  SIMPLE_SUB(Long64_t *Del=NULL);  
  SIMPLE_SUB(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT,Long64_t *Del=NULL);
  ~SIMPLE_SUB();
  void Process();
 // ClassDef(SIMPLE_SUB,7);
};

class CONST_SUB : public BLOCK{//done
 public:
  pDigitalSignal *in1;
  pFPGAVariable *in2;
  Long64_t subval;
  pDigitalSignal *out;
  pFPGAVariable *Delay;
  int del;
 public:
  CONST_SUB(pFPGAVariable *IN2=NULL,pFPGAVariable *Del=NULL);  
  CONST_SUB(pDigitalSignal *IN1,pDigitalSignal *OUT,pFPGAVariable *IN2=NULL,pFPGAVariable *Del=NULL);
  ~CONST_SUB();
  void Process();
  void Init();
 // ClassDef(CONST_SUB,7);
};

//Blocks taken from firmware
//done
class RETARD_LINE : public BLOCK{//THis can be used for all retard_line type in firmware, just need to chenge length and nbits of output signal
public:
  //Pars
  int del;
  pFPGAVariable *Delay;
  pDigitalSignal *in;
  pDigitalSignal *out;
  //Internal Signal
  Long64_t wr_add;
  Long64_t wr_max;
  Long64_t *SigMem;
 public:
  RETARD_LINE(int length);
  RETARD_LINE(int length,pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *Del=NULL);
  ~RETARD_LINE();
  void Process();
  void Init();
  void Reset();
 // ClassDef(RETARD_LINE,7);
};

//done
class ACCUMULATOR : public BLOCK{//ACCUMULATOR BLOCK (Accumulator.vhd) used in both SLOW and FAST TRAPEZOIDAL
public:
  pDigitalSignal *in;
  pDigitalSignal *out;
  Long64_t accuValue;
public:
  ACCUMULATOR();  
  ACCUMULATOR(pDigitalSignal *IN,pDigitalSignal *OUT);
  ~ACCUMULATOR();  
  void Process();  
  void Reset();
  //ClassDef(ACCUMULATOR,7);
};

//done
class MULTIPLYER : public BLOCK{//DEFAULT MULTIPLYER, LPM generated, used in SLOW TRAPEZOIDAL for PZC
public:
  pDigitalSignal *in1;
  pDigitalSignal *in2;
  pDigitalSignal *out;
  pFPGAVariable *b1,*b2;
  Long64_t B1,B2;
  int optype;
 public:
  MULTIPLYER(int Optype=0);
  ~MULTIPLYER();
  MULTIPLYER(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT,pFPGAVariable *B1=NULL,pFPGAVariable *B2=NULL,int Optype=0);
  void Process();
  void Init();
 // ClassDef(MULTIPLYER,7);
};

//done
class SHIFTER : public BLOCK{//SHIFTER for SLOW TRAPEZOIDAL (Shifter.vhd)
public:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable *Shift;
  int shiftval;
 public:
  SHIFTER(pFPGAVariable *shift=NULL);
  SHIFTER(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *shift=NULL);
  ~SHIFTER();
  void Process();
  void Init();
  //ClassDef(SHIFTER,7);
};

//done
class CUTTER : public BLOCK{//CUTTER BLOCK for SLOW TRAPEZOIDAL (CUTTER.vhd),  ALSO INCLUDES ROUNDING
public:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable *Cut;
  int cutval;
 public: 
  CUTTER(pFPGAVariable *cut=NULL);
  CUTTER(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *cut=NULL);
  ~CUTTER();
  void Process();
  void Init();
  //ClassDef(CUTTER,7);
};

//done
class MOVING_AVERAGE_FIRST : public BLOCK{//Simulate moving_average component used in Trig_detect.vhd,first step
public:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable *bl_length;
  pFPGAVariable *bl_real;
  pDigitalSignal *datadel;
  Long64_t value;
  RETARD_LINE *delayer;
 public:
  MOVING_AVERAGE_FIRST(pFPGAVariable *BL_LENGTH=NULL);
  MOVING_AVERAGE_FIRST(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *BL_LENGTH=NULL);
  ~MOVING_AVERAGE_FIRST();    
  void Process();  
  void Init();
  void Reset();
  //ClassDef(MOVING_AVERAGE_FIRST,7);
};

//done
class MOVING_AVERAGE_SECOND : public BLOCK{//Simulate moving_average component used in Trig_detect.vhd,second part
public:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable* bl_length;
  int bl;
 public:
  MOVING_AVERAGE_SECOND(pFPGAVariable *BL_LENGTH=NULL);
  MOVING_AVERAGE_SECOND(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *BL_LENGTH=NULL);
  ~MOVING_AVERAGE_SECOND();    
  void Process();  
  void Init();
  //ClassDef(MOVING_AVERAGE_SECOND,7);
};

//done
class SIGNAL_HOLDER : public BLOCK{//simulate process at line 87 of Trig_detect.vhd
private:
  pDigitalSignal *in;
  pDigitalSignal *HoldSig;
  pDigitalSignal *out;
  
  int ENA_OUT;
  pFPGAVariable *OUT_Enabled;
 public:
  SIGNAL_HOLDER();
  SIGNAL_HOLDER(pDigitalSignal *IN,pDigitalSignal *Hold,pDigitalSignal *OUT,pFPGAVariable *ENABLE_OUT=NULL);
  ~SIGNAL_HOLDER();
  void Process();
  void Init();
  //ClassDef(SIGNAL_HOLDER,7);
};


class TRIG_MAIN : public BLOCK{//simulate process at line 105 of Trig_detect.vhd
public:
  Long64_t HOLDOFF_COUNTER;
  int HOLD_int;
  pFPGAVariable *HOLDOFF_TIME;
  Long64_t hf;
  
  Long64_t BASELINE_COUNTER;
  pFPGAVariable *BASELINE_HOLDOFF_TIME;
  int HOLD_BL_int;
  Long64_t bhf;
  int BLSTART;
  
  
  
  int Trigd;
 // int TRIG_OUT_SEL;
  pDigitalSignal *CompIn;
  pDigitalSignal *SubSig;
  pDigitalSignal *Hold_bl_OUT;
  pDigitalSignal *Trg_OUT;
  pDigitalSignal *Hold_OUT;
 public:
  TRIG_MAIN(pFPGAVariable* HOLDOFF=NULL);
  TRIG_MAIN(pDigitalSignal *COMP,pDigitalSignal *SUB,pDigitalSignal *TRIG,pDigitalSignal *HOLD,pDigitalSignal *BL_HOLD,pFPGAVariable *HOLDOFF=NULL,pFPGAVariable *BL_HOLDOFF=NULL);
  ~TRIG_MAIN();
  void Process();
  void Init();
  void Reset();
  //ClassDef(TRIG_MAIN,7);
};


class AVERAGE : public BLOCK{//AVERAGE USED FOR CUBIC SPLINE INTERPOLATION
private:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pDigitalSignal *interm;
  SIMPLE_DELAY *Del;
  Long64_t value;
  pFPGAVariable *AV_LENGTH;
  pFPGAVariable *LSEL;
  pFPGAVariable *noav;
  int lsel,noAv;
 public:
  AVERAGE(pFPGAVariable *AV_LSEL=NULL,pFPGAVariable *ByPass=NULL);
  AVERAGE(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *AV_LSEL=NULL,pFPGAVariable *ByPass=NULL);
  ~AVERAGE();
  void Process();
  void Init();
  void Reset();
  //ClassDef(AVERAGE,7);
};


class BSPLINE_SIGDELAYER : public BLOCK{//simulates BSPLINE_SIGDelayer MODIFIED VERSION(WITH 16 OuTPUTS)
private:
  pDigitalSignal *in;
  pDigitalSignal *FirstOut;
  pDigitalSignal **del;
  SIMPLE_DELAY **delays;
  SIMPLE_SUM **summers;
  SIMPLE_DELAY *central;
  pFPGAVariable* delay;
 public:
  BSPLINE_SIGDELAYER();
  BSPLINE_SIGDELAYER(pDigitalSignal *IN,pDigitalSignal *OUT);
  ~BSPLINE_SIGDELAYER();
  void Process();
  void Reset();
  //ClassDef(BSPLINE_SIGDELAYER,7);
};


class SPLINE_SHIFTER : public BLOCK{//FINAL SHIFT IN SPLINE FILTER
private:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable *Shift;
  int shiftval;
 public:
  SPLINE_SHIFTER(pFPGAVariable *shift=NULL);
  SPLINE_SHIFTER(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *shift=NULL);
  ~SPLINE_SHIFTER();
  void Process();
  void Init();
  //ClassDef(SPLINE_SHIFTER,7);
};  

///implement in pFPGASimulator

class MULTIPLYER_U16_S16_X4 : public BLOCK{//multiplyers for signal reconstruction
private:
  pDigitalSignal *in;
  pDigitalSignal *out;
  pFPGAVariable *coeff[4];
  Long64_t c[4];
 public:
  MULTIPLYER_U16_S16_X4(pFPGAVariable *c1=NULL,pFPGAVariable *c2=NULL,pFPGAVariable *c3=NULL,pFPGAVariable *c4=NULL);
  MULTIPLYER_U16_S16_X4(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *c1=NULL,pFPGAVariable *c2=NULL,pFPGAVariable *c3=NULL,pFPGAVariable *c4=NULL);
  ~MULTIPLYER_U16_S16_X4();
  void Process();
  void Init();
  //ClassDef(MULTIPLYER_U16_S16_X4,7);
};


class SIG_ZEROER : public BLOCK{//First Latch in PIPELINE COMPARER,also includes leftshift by two without rounding
private:
  pDigitalSignal *in;
  pDigitalSignal *out;
 public:
  SIG_ZEROER();
  SIG_ZEROER(pDigitalSignal *IN,pDigitalSignal *OUT);
  ~SIG_ZEROER();
  void Process();
  //ClassDef(SIG_ZEROER,7);
};


class SIMPLE_COMPARER : public BLOCK{//DUAL COMPARER fro PIPELINED COMPARATION
private:
  pDigitalSignal *in1;
  pDigitalSignal *in2;
  pDigitalSignal *out;
 public:
  SIMPLE_COMPARER();
  SIMPLE_COMPARER(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT);
  ~SIMPLE_COMPARER();
  void Process();
  //ClassDef(SIMPLE_COMPARER,7);
};

/*
class IMAX_MAIN : public BLOCK{//MAIN IMAX process
private:
  pDigitalSignal *in;
  Long64_t *WINDOW;
  pDigitalSignal *TRG;
  pDigitalSignal *TRG_DEL;
  pDigitalSignal *out;
  SIMPLE_DELAY *del;
  //variables
  Long64_t delay;
  Long64_t IMAX;
  Long64_t currint;
  Long64_t *CURRENT;
  int counter;
  int check_max;
 public: 
  IMAX_MAIN(Long64_t *CHECK_WINDOW=NULL,Long64_t *Imax=NULL);
  IMAX_MAIN(pDigitalSignal *IN,pDigitalSignal *TRIG, pDigitalSignal *OUT,Long64_t *CHECK_WINDOW=NULL,Long64_t *Imax=NULL);
  ~IMAX_MAIN();
  void Process();
  void Reset();
  ClassDef(IMAX_MAIN,7);
};
*/
/*
class PEAKING_TIME_UNIT : public BLOCK{//SIMULATES PEAKING_TIME_UNIT
private:
  pDigitalSignal *in;
  pDigitalSignal *trig_in;
  pDigitalSignal *trig_del;
  pDigitalSignal *out;
  SIMPLE_DELAY *del;
  int Peak_Time;
  Long64_t Energy_int;
  int PeakCounter;
 public:
  PEAKING_TIME_UNIT();
  PEAKING_TIME_UNIT(pDigitalSignal *IN,pDigitalSignal *TRIG_SIG,pDigitalSignal *OUT,int PEAKING_TIME);
  ~PEAKING_TIME_UNIT();
  void Process();
  void Reset();
  ClassDef(PEAKING_TIME_UNIT,7);
};
*/

class SIGNAL_DEBUGGER{
 public:
  char myname[300];
  pDigitalSignal *debugtarget;
  int npoints_debug;
  pFPGAVariable *firstPoint;
  pFPGAVariable *Pretrigger;
  pFPGAVariable *bypass;
 public:
  SIGNAL_DEBUGGER(pFPGAVariable *Pretrig=NULL);
  SIGNAL_DEBUGGER(pDigitalSignal *Target,pFPGAVariable *firstval,int npoints=2,pFPGAVariable *Pretrig=NULL,char * nm=(char*)"deb",pFPGAVariable *byp=NULL);
  virtual ~SIGNAL_DEBUGGER();
  void Apply_Correction();						   
  //ClassDef(SIGNAL_DEBUGGER,7);
};



#endif
