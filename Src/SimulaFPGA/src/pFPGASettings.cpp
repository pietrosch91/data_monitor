#include "pFPGASettings.h"

  void Settings::Init_Tau(){
	Long64_t v=Setting->ST_taupz;
    if(v>0){
		double nanotau=v;
		double A=exp(-8./nanotau);
		Trap_TauPZ=(unsigned int)(A*pow(2.,31));
		TRAP_TAU=(Long64_t)(A*pow(2.,31));
	}
    else{
		TRAP_TAU=((Long64_t)1)<<31;
		Trap_TauPZ=((unsigned int)1)<<31;
	}
	};
/*   void Settings::Init_Tau(){
    int v=Setting->ST_taupz;
    if(v){
      double nanotau=v;
      double A=exp(-8./nanotau);
      TRAP_TAU=(Long64_t)(A*pow(2.,31));
    }
    else TRAP_TAU=((Long64_t)1)<<31;
  };*/

  void Settings::Init_Av_Lsel(){
	Long64_t nval;
    nval=Setting->av_lsel;
    if(nval){
		SPL_AV_LSEL=nval-1;
		SPL_AV_BYPASS=0;
    }
    else{
		SPL_AV_LSEL=0;
		SPL_AV_BYPASS=1;
    }
};
  /*  void Settings::Init_Av_Lsel(){
	unsigned short nval;
    nval=Setting->av_lsel;
    if(nval){
      SPL_AV_LSEL=nval-1;
      SPL_AV_BYPASS=0;
    }
    else{
      SPL_AV_LSEL=0;
      SPL_AV_BYPASS=1;
    }
  };*/

   void Settings::Init_Interp_Coeff(){
	int i;
    FILE *fcoeff;
    fcoeff=fopen("interpcoeff.txt","r");//cambiare file if necessary
    short cf[4];
    int Cf[4];
    for(i=0;i<NWORD_INTERP;i++){
		fscanf(fcoeff,"%hx%hx%hx%hx",&cf[0],&cf[1],&cf[2],&cf[3]);
		Cf[Setting->interp_type]=(int)cf[Setting->interp_type];
		printf("%d %d %4.4x\n",i,Cf[Setting->interp_type],Cf[Setting->interp_type]);
		interp_coeff[i]=(Long64_t)Cf[Setting->interp_type];

    }
  };

    void Settings::Init_Rec_Coeff(){
    int i;
    int nbits_rec=16;
    double xi;
    double nanotau=Setting->ST_taupz;
    if(Setting->rec_type==0 || !nanotau){
      for(i=0;i<10;i++){
	xi=(double)i/10;
	rec_coeff[i]=(Long64_t)(floor(pow(xi,2)*pow(2,nbits_rec-1)/2.+0.5));
	rec_coeff[10+i]=(Long64_t)(floor((-3*pow(xi,2)/2.+xi+0.5)*pow(2,nbits_rec-1)+0.5));
	rec_coeff[20+i]=(Long64_t)(floor((3*pow(xi,2)/2.-2*xi)*pow(2,nbits_rec-1)+0.5));
	rec_coeff[30+i]=(Long64_t)(floor(-pow(1-xi,2)*pow(2,nbits_rec-1)/2.+0.5));
      }
    }
    else{
      double k=8./(double)nanotau;
      for(i=0;i<10;i++){
	xi=(double)i/10;
	rec_coeff[i]=(Long64_t)(floor((pow(xi,2)/2.+k*pow(xi,3)/6.)*pow(2,nbits_rec-1)+0.5));
	rec_coeff[10+i]=(Long64_t)(floor((-3*pow(xi,2)/2.+xi+0.5+k*(-pow(xi,3)/2.+pow(xi,2)/2.+xi/2.+1./6.))*pow(2,nbits_rec-1)+0.5));
	rec_coeff[20+i]=(Long64_t)(floor((3*pow(xi,2)/2.-2*xi+k*(pow(xi,3)/2.-pow(xi,2)+2./3.))*pow(2,nbits_rec-1)+0.5));
	rec_coeff[30+i]=(Long64_t)(floor((-pow(1-xi,2)/2.+k*pow(1-xi,3)/6.)*pow(2,nbits_rec-1)+0.5));
      }
    }
  };

      void Settings::Init(){
  Init_Tau();
  Init_Av_Lsel();
  Init_Interp_Coeff();
  Init_Rec_Coeff();
  PRET_LONG=(Long64_t)Setting->pretrig_bl;
  BL_HOLDTIME=50+Setting->FT_bldelay+(Long64_t)pow(2.,Setting->FT_bllength)+2*Setting->FT_rt_ft+Setting->FT_rt;
  }

   void Settings::Default(){
    Setting->ST_rt=256;
    Setting->ST_rt_ft=512;
    Setting->ST_cut=8;
    Setting->ST_shift=2;
    Setting->ST_taupz=(Long64_t)1<<31;
    Setting->FT_rt=10;
    Setting->FT_rt_ft=20;
    Setting->FT_bldelay=128;
    Setting->FT_bllength=7;
    Setting->FT_thresh=200;
    Setting->FT_holdoff=1000;
    Setting->av_lsel=1;
    Setting->bspline_shift=7;
    Setting->interp_type=0;
    Setting->rec_type=0;
    Setting->ST_peaktime=256;
    Setting->ena_bl_sub=1;
    Setting->ena_pt_veto=0;
  };
  Settings::Settings(){
    Setting=new dspbo_param();
    Default();
    Init();
  };
   Settings::Settings(dspbo_param *params){
    Setting=params;
    Init();
  }
    void Settings::SetDebugData(std::vector<unsigned short> Dati){
    //slow trap ACCU 1->Signed
    Long64_t temp;
    temp=(short)Dati[0];//adds sign....
    TRAP_ACCU1[0]=(temp<<16)|Dati[1];
    temp=(short)Dati[2];//adds sign....
    TRAP_ACCU1[1]=(temp<<16)|Dati[3];
    temp=(short)Dati[4];//adds sign....
    TRAP_ACCU1[2]=(temp<<16)|Dati[5];
    //Slow trap ACCU 2->signed
    temp=(short)Dati[6];
    TRAP_ACCU2[0]=(temp<<16)|Dati[7];
    temp=(short)Dati[8];
    TRAP_ACCU2[1]=(temp<<16)|Dati[9];
    //Trigger MA value->Signed
    TRIG_MA[0]=(short)Dati[10];
    TRIG_MA[1]=(short)Dati[11];
    TRIG_MA[2]=(short)Dati[12];
    TRIG_MA[3]=(short)Dati[13];
    //BSPLINE_AVERAGE value->Unsigned
    BS_MA[0]=Dati[14];
    BS_MA[1]=Dati[15];
  };

  void Settings::SetDebugData(){
    //slow trap ACCU 1->Signed
    Long64_t temp;
    TRAP_ACCU1[0]=0;
    TRAP_ACCU1[1]=0;
    TRAP_ACCU1[2]=0;
    TRAP_ACCU2[0]=0;
    TRAP_ACCU2[1]=0;
    //Trigger MA value->Signed
    TRIG_MA[0]=0;
    TRIG_MA[1]=0;
    TRIG_MA[2]=0;
    TRIG_MA[3]=0;
    //BSPLINE_AVERAGE value->Unsigned
    BS_MA[0]=0;
    BS_MA[1]=0;
  };

 dspbo_param*  Settings::GetParams(){
    return Setting;
  };
