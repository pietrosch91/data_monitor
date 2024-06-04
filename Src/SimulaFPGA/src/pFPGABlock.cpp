#include "pFPGABlock.h"

//class BLOCK
BLOCK::BLOCK(){ICLK=0;}
BLOCK::~BLOCK(){}
void BLOCK::Process(){ICLK++;}
void BLOCK::Init(){ICLK=0;}
void BLOCK::Reset(){ICLK=0;}
void BLOCK::Debug(){}
int BLOCK::isFPGA(){return -1;}
  


//class SIMPLE_DELAY
SIMPLE_DELAY::SIMPLE_DELAY(pFPGAVariable *Del){
  ICLK=0;
  del=Del;
  Init();
}

SIMPLE_DELAY::SIMPLE_DELAY(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *Del){
  ICLK=0;
  in=IN;
  out=OUT;
  del=Del;
  Init();
}

SIMPLE_DELAY::~SIMPLE_DELAY(){
}

void SIMPLE_DELAY::Process(){
  out->SETAT(out->Saturate(in->AT(ICLK-delay,1)),ICLK);
  ICLK++;
}

void SIMPLE_DELAY::Init(){
	ICLK=0;
	delay=1;
	if(del!=NULL) delay=(int)del->GetValueL();
}

void SIMPLE_DELAY::Debug(){
    printf("Input=%p\nLength=%d\nICLK=%d\n",in,in->GetN(),ICLK);
}

//class SIMPLE_SUM
SIMPLE_SUM::SIMPLE_SUM(Long64_t *Del){
  ICLK=0;
  Delay=Del;
  Init();
}
  
SIMPLE_SUM::SIMPLE_SUM(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT,Long64_t *Del){
  ICLK=0;
  in1=IN1;
  in2=IN2;
  out=OUT;
  Delay=Del;
  Init();
}

SIMPLE_SUM::~SIMPLE_SUM(){
}

void SIMPLE_SUM::Process(){
  int del=1;
  if(Delay!=NULL) del=(int)(*Delay);
  Long64_t sample=in1->AT(ICLK-del,1)+in2->AT(ICLK-del,1);
  //printf("sample=%ld\n",sample);
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void SIMPLE_SUM::Debug(){
    printf("%p\n%d\n%d\n",out,out->GetN(),out->GetNbits());
}

//class SIMPLE_SUB
SIMPLE_SUB::SIMPLE_SUB(Long64_t *Del){
  ICLK=0;
  Delay=Del;
  Init();
}
  
SIMPLE_SUB::SIMPLE_SUB(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT,Long64_t *Del){
  ICLK=0;
  in1=IN1;
  in2=IN2;
  out=OUT;
  Delay=Del;
  Init();
}

SIMPLE_SUB::~SIMPLE_SUB(){
}

void SIMPLE_SUB::Process(){
  int del=1;
  if(Delay!=NULL) del=(int)(*Delay);
  Long64_t sample=in1->AT(ICLK-del,1)-in2->AT(ICLK-del,1);
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

//class CONST_SUB
CONST_SUB::CONST_SUB(pFPGAVariable *IN2,pFPGAVariable *Del){
  ICLK=0;
  Delay=Del;
  in2=IN2;
  Init();
}
  
CONST_SUB::CONST_SUB(pDigitalSignal *IN1,pDigitalSignal *OUT,pFPGAVariable *IN2,pFPGAVariable *Del){
  ICLK=0;
  in1=IN1;
  in2=IN2;
  out=OUT;
  Delay=Del;
  Init();
}

CONST_SUB::~CONST_SUB(){
}

void CONST_SUB::Process(){
  Long64_t sample=in1->AT(ICLK-del,1)-subval;
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void CONST_SUB::Init(){
	del=1;
	if(Delay!=NULL) del=(int)Delay->GetValueL();
	subval=0;
	if(in2!=NULL) subval=in2->GetValueL();
	ICLK=0;
}

//class RETARD_LINE
RETARD_LINE::RETARD_LINE(int length){
  ICLK=0;
  wr_max=length;
  wr_add=0;
  SigMem=new Long64_t[wr_max];
  int i;
  for(i=0;i<wr_max;i++) SigMem[i]=0;
  Init();
}

RETARD_LINE::RETARD_LINE(int length, pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *Del){
  ICLK=0;
  Delay=Del;
  in=IN;
  out=OUT;
  wr_max=length;
  wr_add=0;
  int i;
  SigMem=new Long64_t[wr_max];
  for(i=0;i<wr_max;i++) SigMem[i]=0;
  Init();
}

RETARD_LINE::~RETARD_LINE(){
  delete[] SigMem;
}
  
void RETARD_LINE::Process(){
  //Memory initialization
 // cout<<"ICLK="<<ICLK<<endl;
  int i;
  if(ICLK==0) for(i=0;i<wr_max;i++) SigMem[i]=in->AT(0,0);
  int rd_add=wr_add-del+1;
  do{
    if(rd_add<0) rd_add+=wr_max;
  } while(rd_add<0);
  SigMem[wr_add]=in->AT(ICLK-1,1);
  out->SETAT(out->Saturate(SigMem[rd_add]),ICLK);
  wr_add++;
  if(wr_add>=wr_max) wr_add-=wr_max;
  ICLK++;
}

void RETARD_LINE::Init(){
	del=1;
	if(Delay!=NULL) del=(int)Delay->GetValueL();
	ICLK=0;
}

void RETARD_LINE::Reset(){
  int i;
  for(i=0;i<wr_max;i++) SigMem[i]=0;
  wr_add=0;
  ICLK=0;
}


//class ACCUMULATOR
ACCUMULATOR::ACCUMULATOR(){
  accuValue=0;
  ICLK=0;
}
  
ACCUMULATOR::ACCUMULATOR(pDigitalSignal *IN,pDigitalSignal *OUT){
  ICLK=0;
  accuValue=0;
  in=IN;
  out=OUT;
}

ACCUMULATOR::~ACCUMULATOR(){
}

void ACCUMULATOR::Process(){
  accuValue+=in->AT(ICLK-1,1);
  accuValue=out->Saturate(accuValue);
  out->SETAT(accuValue,ICLK);
  ICLK++;
}
  
void ACCUMULATOR::Reset(){
  accuValue=0;
  ICLK=0;
}


//class MULTIPLYER
MULTIPLYER::MULTIPLYER(int Optype){
  b1=NULL;
  b2=NULL;
  optype=Optype;
  ICLK=0;
  Init();
}

MULTIPLYER::~MULTIPLYER(){
}

MULTIPLYER::MULTIPLYER(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT,pFPGAVariable *B1,pFPGAVariable *B2,int Optype){
  ICLK=0;
  in1=IN1;
  in2=IN2;
  out=OUT;
  b2=B2;
  b1=B1;
  optype=Optype;
  Init();
}

void MULTIPLYER::Process(){
  Long64_t sample;
  if(optype==SUBTRACT) sample=in1->AT(ICLK-MULTIPLYER_DELAY,1)*B1-in2->AT(ICLK-MULTIPLYER_DELAY,1)*B2;
  else sample=in1->AT(ICLK-MULTIPLYER_DELAY,1)*B1+in2->AT(ICLK-MULTIPLYER_DELAY,1)*B2;
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void MULTIPLYER::Init(){
  B1=0;
  if(b1!=NULL) B1=b1->GetValueL();
  B2=0;
  if(b2!=NULL) B2=b2->GetValueL();
  ICLK=0;
}

//class SHIFTER
SHIFTER::SHIFTER(pFPGAVariable *shift){
  ICLK=0;
  Shift=shift;
  Init();
}

SHIFTER::SHIFTER(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *shift){
  ICLK=0;
  Shift=shift;
  in=IN;
  out=OUT;
  Init();
}

SHIFTER::~SHIFTER(){
}

void SHIFTER::Process(){
  Long64_t sample;
  sample=in->AT(ICLK,1);
  if(shiftval<16){
    sample=sample>>(15-shiftval);
    int round=sample & 1;
    sample=(sample>>1)+round;
  }
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void SHIFTER::Init(){
	shiftval=16;
	if(Shift!=NULL) shiftval=Shift->GetValueL();
	ICLK=0;
}

//class CUTTER
CUTTER::CUTTER(pFPGAVariable *cut){
  ICLK=0;
  Cut=cut;
  Init();
}

CUTTER::CUTTER(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *cut){
  ICLK=0;
  Cut=cut;
  in=IN;
  out=OUT;
  Init();
}

CUTTER::~CUTTER(){
}

void CUTTER::Process(){
  Long64_t sample;
  sample=in->AT(ICLK-1,1);
  if(cutval>0){
    sample=sample>>(cutval-1);
    int round=sample & 1;
    sample=(sample>>1)+round;
  }
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void CUTTER::Init(){
  cutval=0;
  if(Cut!=NULL) cutval=Cut->GetValueL();
  ICLK=0;
}

//class MOVING_AVERAGE_FIRST
MOVING_AVERAGE_FIRST::MOVING_AVERAGE_FIRST(pFPGAVariable *BL_LENGTH){
  ICLK=0;
  bl_length=BL_LENGTH;
  bl_real=new pFPGAVariable();
  Init();
}

MOVING_AVERAGE_FIRST::MOVING_AVERAGE_FIRST(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *BL_LENGTH){
  ICLK=0;
  bl_length=BL_LENGTH;
  // bl_real=(int)pow(2,bl_length);
  in=IN;
  out=OUT;
  //printf("here\n");
  datadel=new pDigitalSignal(in->GetN(),in->GetNbits(),in->GetSigned());
  //printf("here\n");
  bl_real=new pFPGAVariable((Long64_t) 0);
 // printf("here\n");
  delayer=new RETARD_LINE(512,in,datadel,bl_real);
  //printf("here\n");
  Init();
}

MOVING_AVERAGE_FIRST::~MOVING_AVERAGE_FIRST(){
  delete datadel;
  delete bl_real;
  delete delayer;
}
    
void MOVING_AVERAGE_FIRST::Process(){
  //bl_real=1;
  //if(bl_length!=NULL) bl_real=(Long64_t)pow(2,*bl_length);
  if(ICLK==0) value=bl_real->GetValueL()*in->AT(0,0);//eliminates Transient...
  delayer->Process();
  value+=in->AT(ICLK-1,1);
  value-=datadel->AT(ICLK-1,1);
  out->SETAT(out->Saturate(value),ICLK);
  ICLK++;
}

void MOVING_AVERAGE_FIRST::Init(){
	bl_real->SetValue((Long64_t)1);
	if(bl_length!=NULL) bl_real->SetValue((Long64_t)pow(2,bl_length->GetValueL()));
	if(bl_length!=NULL) printf("Base length %Ld %Ld\n",bl_length->GetValueL(),bl_real->GetValueL());
    //printf("here\n");
	delayer->Init();
    //printf("here\n");
	ICLK=0;	
}

void MOVING_AVERAGE_FIRST::Reset(){
  value=0;
  delayer->Reset();
  datadel->SetN(in->GetN());
  datadel->SetNbits(in->GetNbits());
  datadel->SetSigned(in->GetSigned());
  ICLK=0;
}


//class MOVING_AVERAGE_SECOND
MOVING_AVERAGE_SECOND::MOVING_AVERAGE_SECOND(pFPGAVariable *BL_LENGTH){
  ICLK=0;
  bl_length=BL_LENGTH;
  Init();
}

MOVING_AVERAGE_SECOND::MOVING_AVERAGE_SECOND(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *BL_LENGTH){
  ICLK=0;
  bl_length=BL_LENGTH;
  // bl_real=(int)pow(2,bl_length);
  in=IN;
  out=OUT;
  Init();
}

MOVING_AVERAGE_SECOND::~MOVING_AVERAGE_SECOND(){
}

void MOVING_AVERAGE_SECOND::Process(){
  Long64_t sample=in->AT(ICLK,1);
  if(bl==0){
    out->SETAT(out->Saturate(sample),ICLK);
  }
  else{
    int round=(sample>>(bl-1))&1;
    sample=(sample>>bl)+round;
    out->SETAT(out->Saturate(sample),ICLK);
  }
  ICLK++;
}

void MOVING_AVERAGE_SECOND::Init(){
  bl=0;
  if(bl_length!=NULL) bl=bl_length->GetValueL();
  ICLK=0;
}

//class SIGNAL_HOLDER
//done
SIGNAL_HOLDER::SIGNAL_HOLDER(){
  ICLK=0;
}

SIGNAL_HOLDER::SIGNAL_HOLDER(pDigitalSignal *IN,pDigitalSignal *Hold,pDigitalSignal *OUT,pFPGAVariable *ENABLE_OUT){
  ICLK=0;
  in=IN;
  HoldSig=Hold;
  out=OUT;
  OUT_Enabled=ENABLE_OUT;
  Init();
}

SIGNAL_HOLDER::~SIGNAL_HOLDER(){
}

void SIGNAL_HOLDER::Process(){
  int decide=HoldSig->AT(ICLK-1,1);
  Long64_t sample;
  if(ENA_OUT==1){
	if(decide==0) sample=in->AT(ICLK-1,1);
	else sample=out->AT(ICLK-1,1);
  }
  else sample=0;
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void SIGNAL_HOLDER::Init(){
	ENA_OUT=1;
	if(OUT_Enabled!=NULL) ENA_OUT=(int)OUT_Enabled->GetValueL();
	if(ENA_OUT!=0)ENA_OUT=1;	
}


//class TRIG_MAIN
TRIG_MAIN::TRIG_MAIN(pFPGAVariable *HOLDOFF){
  HOLDOFF_TIME=HOLDOFF;
  ICLK=0;
  Init();
}

TRIG_MAIN::TRIG_MAIN(pDigitalSignal *COMP,pDigitalSignal *SUB,pDigitalSignal *TRIG,pDigitalSignal *HOLD,pDigitalSignal *BL_HOLD,pFPGAVariable *HOLDOFF,pFPGAVariable *BL_HOLDOFF){
  ICLK=0;
  HOLDOFF_TIME=HOLDOFF;
  CompIn=COMP;
  SubSig=SUB;
  Trg_OUT=TRIG;
  Hold_OUT=HOLD;
  Hold_bl_OUT=BL_HOLD;
  BASELINE_HOLDOFF_TIME=BL_HOLDOFF;
  //Reset();
  Init();
}

TRIG_MAIN::~TRIG_MAIN(){
}

void TRIG_MAIN::Process(){
	if(BLSTART==1){
		HOLD_BL_int=1;
		BASELINE_COUNTER=bhf;
	}
	else if(BASELINE_COUNTER==0) HOLD_BL_int=0;
	else if(BASELINE_COUNTER==1){
		HOLD_BL_int=0;
		BASELINE_COUNTER=0;
	}
	else{
		BASELINE_COUNTER--;
		HOLD_BL_int=1;
	}
  //management of BLSTART
  if(HOLD_int==0 && SubSig->AT(ICLK-1,1)>=0) BLSTART=1;
  else BLSTART=0;
  //management of hold
  if(HOLD_int==0){
    Trg_OUT->SETAT(0,ICLK);
    if(SubSig->AT(ICLK-1,1)>=0){
      HOLDOFF_COUNTER=0;
      HOLD_int=1;
      Trigd=0;
    }
  }
  else{
    if(HOLDOFF_COUNTER==hf){
      HOLDOFF_COUNTER=0;
      HOLD_int=0;
      Trigd=0;
      Trg_OUT->SETAT(0,ICLK);
    }
    else{
      HOLDOFF_COUNTER++;
      int t=0;
      if(CompIn->AT(ICLK-1,1)<0) t=1;
      t*=(1-Trigd);
      Trg_OUT->SETAT(Trg_OUT->Saturate((Long64_t)t),ICLK);
      HOLD_int=1;
      if(Trg_OUT->AT(ICLK-1,1)==1) Trigd=1;
    }
  }
  Hold_OUT->SETAT(Hold_OUT->Saturate((Long64_t)HOLD_int),ICLK);
  Hold_bl_OUT->SETAT(Hold_bl_OUT->Saturate((Long64_t)HOLD_BL_int),ICLK);
  ICLK++;
}

void TRIG_MAIN::Init(){
  BLSTART=0;
  HOLDOFF_COUNTER=0;
  HOLD_int=0;
  BASELINE_COUNTER=0;
  HOLD_BL_int=0;
  Trigd=0;
  ICLK=0;
  hf=512;
  if(HOLDOFF_TIME!=NULL) hf=HOLDOFF_TIME->GetValueL();
  bhf=512;
  if(BASELINE_HOLDOFF_TIME!=NULL) bhf=BASELINE_HOLDOFF_TIME->GetValueL();
}

void TRIG_MAIN::Reset(){
  HOLDOFF_COUNTER=0;
  HOLD_int=0;
  Trigd=0;
  ICLK=0;
}


//class AVERAGE
AVERAGE::AVERAGE(pFPGAVariable *AV_LSEL,pFPGAVariable *ByPass){
  LSEL=AV_LSEL;
  noav=ByPass;
  ICLK=0;
  AV_LENGTH=new pFPGAVariable();
  Init();
}

AVERAGE::AVERAGE(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *AV_LSEL,pFPGAVariable *ByPass){
  ICLK=0;
  in=IN;
  out=OUT;
  interm=new pDigitalSignal(in->GetN(),18,0);
  noav=ByPass;
  LSEL=AV_LSEL;
  AV_LENGTH=new pFPGAVariable();
  Del=new SIMPLE_DELAY(in,interm,AV_LENGTH);
  value=0;
  Init();
}

AVERAGE::~AVERAGE(){
  delete interm;
  delete Del;
}

void AVERAGE::Process(){
  Long64_t sample;
  if(ICLK==0) value=AV_LENGTH->GetValueL()*in->AT(0,1);
  if(noAv==0){
    Del->Process();
    value+=in->AT(ICLK-1,1);
    value-=interm->AT(ICLK-1,1);
    value=interm->Saturate(value);
    sample=value>>(lsel);
    // value=interm->Saturate(value);
    out->SETAT(out->Saturate(sample),ICLK);
  }
  else{
    sample=in->AT(ICLK-1,1);
    sample=sample<<1;
    out->SETAT(out->Saturate(sample),ICLK);
  }
  ICLK++;
}

void AVERAGE::Init(){
  AV_LENGTH->SetValue((Long64_t)1);
  int temp=0;
  lsel=0;
  noAv=0;
  if(noav!=NULL) noAv=(int)noav->GetValueL();
  if(LSEL!=NULL) temp=LSEL->GetValueL();
  if(temp<1){
	   AV_LENGTH->SetValue((Long64_t)2);
	   lsel=0;
   }
  else if (temp==1){
	   AV_LENGTH->SetValue((Long64_t)4);
	   lsel=1;
   }
  else{
	   AV_LENGTH->SetValue((Long64_t)8);
	   lsel=2;
   }
  Del->Init();
  ICLK=0;
}

void AVERAGE::Reset(){
  interm->SetN(in->GetN());
  Del->Reset();
  value=0;
  ICLK=0;
}


//class BSPLINE_SIGDELAYER
BSPLINE_SIGDELAYER::BSPLINE_SIGDELAYER(){
  ICLK=0;
}

BSPLINE_SIGDELAYER::BSPLINE_SIGDELAYER(pDigitalSignal *IN,pDigitalSignal *OUT){
  ICLK=0;
  delay=new pFPGAVariable((Long64_t)1);
  in=IN;
  FirstOut=OUT;
  del=new pDigitalSignal*[31];
  int i;
  for(i=0;i<31;i++) del[i]=new pDigitalSignal(in->GetN(),in->GetNbits(),0);
  delays=new SIMPLE_DELAY*[31];
  delays[0]=new SIMPLE_DELAY(in,del[0],delay);
  for(i=1;i<31;i++) delays[i]=new SIMPLE_DELAY(del[i-1],del[i],delay);
  central=new SIMPLE_DELAY(del[15],&(FirstOut[0]),delay);
  summers=new SIMPLE_SUM*[15];
  for(i=1;i<16;i++) summers[i-1]=new SIMPLE_SUM(del[15+i],del[15-i],&(FirstOut[i]));
}

BSPLINE_SIGDELAYER::~BSPLINE_SIGDELAYER(){
  int i;
  for(i=0;i<31;i++) delete del[i];
  delete[] del;
  for(i=0;i<31;i++) delete delays[i];
  delete[] delays;
  delete central;
  for(i=0;i<15;i++) delete summers[i];
  delete[] summers;
}

void BSPLINE_SIGDELAYER::Process(){
  int i;
  for(i=0;i<31;i++) delays[i]->Process();
  central->Process();
  for(i=0;i<15;i++) summers[i]->Process();
  ICLK++;
}

void BSPLINE_SIGDELAYER::Reset(){
  int i;
  printf("%d\n",in->GetN());
  for(i=0;i<31;i++){
    del[i]->SetN(in->GetN());
    del[i]->SetNbits(in->GetNbits());
  }
  for(i=0;i<31;i++) delays[i]->Reset();
  central->Reset();
  for(i=0;i<15;i++) summers[i]->Reset();
}



//class SPLINE_SHIFTER
SPLINE_SHIFTER::SPLINE_SHIFTER(pFPGAVariable *shift){
  ICLK=0;
  Shift=shift;
  Init();
}

SPLINE_SHIFTER::SPLINE_SHIFTER(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *shift){
  ICLK=0;
  Shift=shift;
  in=IN;
  out=OUT;
  Init();
}

SPLINE_SHIFTER::~SPLINE_SHIFTER(){
}

void SPLINE_SHIFTER::Process(){
  Long64_t sample;
  sample=in->AT(ICLK-1,1);
  sample=sample>>(19-shiftval);
  int round=sample & 1;
  sample=(sample>>1)+round;
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void SPLINE_SHIFTER::Init(){
	shiftval=0;
	if(Shift!=NULL) shiftval=(int)Shift->GetValueL();
	ICLK=0;
}

//class MULTIPLYER_U16_S16_X4
MULTIPLYER_U16_S16_X4::MULTIPLYER_U16_S16_X4(pFPGAVariable *c1,pFPGAVariable *c2,pFPGAVariable *c3,pFPGAVariable *c4){
  ICLK=0;
  coeff[0]=c1;
  coeff[1]=c2;
  coeff[2]=c3;
  coeff[3]=c4;
  Init();
}

MULTIPLYER_U16_S16_X4::MULTIPLYER_U16_S16_X4(pDigitalSignal *IN,pDigitalSignal *OUT,pFPGAVariable *c1,pFPGAVariable *c2,pFPGAVariable *c3,pFPGAVariable *c4){
  ICLK=0;
  in=IN;
  out=OUT;
  coeff[0]=c1;
  coeff[1]=c2;
  coeff[2]=c3;
  coeff[3]=c4;
  Init();
}

MULTIPLYER_U16_S16_X4::~MULTIPLYER_U16_S16_X4(){
}

void MULTIPLYER_U16_S16_X4::Process(){
  Long64_t sample=0;
  int i;
  for(i=0;i<4;i++) sample+=c[i]*in->AT(ICLK-MULTIPLYER_DELAY-i,1);
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

void MULTIPLYER_U16_S16_X4::Init(){
  int i;
  for(i=0;i<4;i++){
    c[i]=0;
    if(coeff[i]!=NULL) c[i]=coeff[i]->GetValueL();
  }
  ICLK=0;
}

//class SIG_ZEROER
SIG_ZEROER::SIG_ZEROER(){
  ICLK=0;
}

SIG_ZEROER::SIG_ZEROER(pDigitalSignal *IN,pDigitalSignal *OUT){
  ICLK=0;
  in=IN;
  out=OUT;
}

SIG_ZEROER::~SIG_ZEROER(){
}

void SIG_ZEROER::Process(){
  Long64_t sample=in->AT(ICLK-1,1);
  if(sample<0) sample=0;
  sample=sample>>2;
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}


//class SIMPLE_COMPARER
SIMPLE_COMPARER::SIMPLE_COMPARER(){
  ICLK=0;
}

SIMPLE_COMPARER::SIMPLE_COMPARER(pDigitalSignal *IN1,pDigitalSignal *IN2,pDigitalSignal *OUT){
  ICLK=0;
  in1=IN1;
  in2=IN2;
  out=OUT;
}

SIMPLE_COMPARER::~SIMPLE_COMPARER(){
}

void SIMPLE_COMPARER::Process(){
  Long64_t sample1=in1->AT(ICLK-1,1);
  Long64_t sample2=in2->AT(ICLK-1,1);
  Long64_t sample=sample1;
  if(sample<sample2) sample=sample2;
  out->SETAT(out->Saturate(sample),ICLK);
  ICLK++;
}

/*
//class IMAX_MAIN
IMAX_MAIN::IMAX_MAIN(Long64_t *CHECK_WINDOW,Long64_t *Imax){
  ICLK=0;
  WINDOW=CHECK_WINDOW;
  CURRENT=Imax;
}

IMAX_MAIN::IMAX_MAIN(pDigitalSignal *IN,pDigitalSignal *TRIG, pDigitalSignal *OUT,Long64_t *CHECK_WINDOW,Long64_t *Imax){
  ICLK=0;
  in=IN;
  TRG=TRIG;
  TRG_DEL=new pDigitalSignal(*TRG);
  out=OUT;
  delay=1;
 // del=new SIMPLE_DELAY(TRG,TRG_DEL,&delay);
  WINDOW=CHECK_WINDOW;
  IMAX=0;
  CURRENT=Imax;
  counter=0;
  check_max=0;
}

IMAX_MAIN::~IMAX_MAIN(){
  delete del;
  delete TRG_DEL;
}

void IMAX_MAIN::Process(){
  Long64_t wind=100;
  if(WINDOW!=NULL) wind=*WINDOW;
  del->Process();
  if(check_max==0){
    counter=0;
    if((TRG->AT(ICLK-1,1)==1) && (TRG_DEL->AT(ICLK-1,1)==0)){
      check_max=1;
      IMAX=in->AT(ICLK-1,1);
      counter=1;
    }
  }
  else{
    if(counter==wind){
      counter=0;
      currint=IMAX;
      if(CURRENT!=NULL) *CURRENT=currint;
      check_max=0;
    }
    else{
      if(in->AT(ICLK-1,1)>IMAX) IMAX=in->AT(ICLK-1,1);
      counter++;
      check_max=1;
    }
  }
  out->SETAT(out->Saturate(currint),ICLK);
  ICLK++;
}

void IMAX_MAIN::Reset(){
  IMAX=0;
  CURRENT=0;
  TRG_DEL->SetN(TRG->GetN());
  TRG_DEL->SetTs(TRG->GetTs());
  TRG_DEL->SetNbits(TRG->GetNbits());
  TRG_DEL->SetSigned(TRG->GetSigned());
  counter=0;
  check_max=0;
  ICLK=0;
}*/

/*
//class PEAKING_TIME_UNIT
PEAKING_TIME_UNIT::PEAKING_TIME_UNIT(){
  ICLK=0;
}

PEAKING_TIME_UNIT::PEAKING_TIME_UNIT(pDigitalSignal *IN,pDigitalSignal *TRIG_SIG,pDigitalSignal *OUT,int PEAKING_TIME){
  ICLK=0;
  in=IN;
  out=OUT;
  trig_in=TRIG_SIG;
  trig_del=new pDigitalSignal(*trig_in);
  del=new SIMPLE_DELAY(trig_in,trig_del,1);
  Peak_Time=PEAKING_TIME;
  Energy_int=0;
  PeakCounter=0;
}


PEAKING_TIME_UNIT::~PEAKING_TIME_UNIT(){
  delete trig_del;
  delete del;
}

void PEAKING_TIME_UNIT::Process(){
  del->Process();
  out->SETAT(out->Saturate(Energy_int),ICLK);
  if((trig_in->AT(ICLK-1,1)==1) && (trig_del->AT(ICLK-1,1)==0)) PeakCounter=1;
  else if (PeakCounter==Peak_Time){
    PeakCounter=0;
    Energy_int=in->AT(ICLK-1,1);
  }
  else if (PeakCounter!=0) PeakCounter++;
  ICLK++;
}

void PEAKING_TIME_UNIT::Reset(){
  Energy_int=0;
  PeakCounter=0;
  ICLK=0;
}
*/
//class SIGNAL_DEBUGGER
SIGNAL_DEBUGGER::SIGNAL_DEBUGGER(pFPGAVariable *Pretrig){
  Pretrigger=Pretrig;
}

SIGNAL_DEBUGGER::SIGNAL_DEBUGGER(pDigitalSignal *Target,pFPGAVariable *firstval,int npoints,pFPGAVariable *Pretrig,char* nm,pFPGAVariable *byp){
  //printf("DebugPointer=%4.4x\n",firstval);
  debugtarget=Target;
  strcpy(myname,nm);
  firstPoint=firstval;
  Pretrigger=Pretrig;
  npoints_debug=npoints;
  bypass=byp;
}

SIGNAL_DEBUGGER::~SIGNAL_DEBUGGER(){
}

void SIGNAL_DEBUGGER::Apply_Correction(){
  //printf("/**************/\nDEBUGGER LOG\n");
  //printf("Debugged Signal: %s\n",myname);
  //printf("Debug points %d\n",npoints_debug);
  int Bypass=0;
  if(bypass!=NULL) Bypass=(int)bypass->GetValueL();
  if(Bypass!=0){
	//  printf("Debugger is bypassed\n/**************/\n");
	  return;
  }
  
 // for(int i=0;i<npoints_debug;i++) printf("Debug point %d (%4.4x)=%Ld\n",i,(firstPoint+i),(firstPoint+i)->GetValueL());
   	
  int pretrig=512;
  if(Pretrigger!=NULL) pretrig=(int)Pretrigger->GetValueL();
  //printf("Pretrigger %d\n",pretrig);
  int i,j,exit;
  Long64_t samples[npoints_debug];
  //Long64_t diffsig[npoints_debug-1];
  Long64_t diff_deb[npoints_debug-1];
  if(debugtarget==NULL){
	  // printf("Empty target ---- ABORTING\n");
	   return;
   }
  for(i=0;i<npoints_debug-1;i++) diff_deb[i]=(firstPoint+i+1)->GetValueL()-(firstPoint+i)->GetValueL();
#ifdef DEBUG_AT_END
  for(i=debugtarget->GetN()-npoints_debug;i>=0;i--){//debug samples are at end
#else
  for(i=pretrig+500;i>=0;i--){
#endif
    for(j=0;j<npoints_debug;j++) samples[j]=debugtarget->AT(i+j,1);
    exit=1;
    for(j=0;j<npoints_debug-1;j++) if(samples[j+1]-samples[j]!=diff_deb[j])exit=0;
    if(exit==1) break;
  }
  if(i==-1){
    printf("%s:ERROR! No Matching\n/**************/\n",myname);
    return;
  }
  else{
	//printf("Matching found at index %d\n/**************/\n",i);
    Long64_t offset=(firstPoint)->GetValueL()-samples[0];
    //printf("Offset= %Ld\n/**************/\n",offset);
    debugtarget->AddConstant(offset);
  }  
}


