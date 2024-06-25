#include <iostream>
#include <vector>
#include <string>
#include <stdio.h>
#include "boost/program_options.hpp"
#include <boost/program_options/options_description.hpp>
#include <boost/program_options/option.hpp>
#include "zmq.hpp"


#include <TApplication.h>
#include <TCanvas.h>
#include <TAxis.h>
#include <TF1.h>
#include <TGraph.h>
#include <TGClient.h>
#include <TMath.h>
#include <TROOT.h>
#include <TH1F.h>
#include <TH2F.h>
#include <TStyle.h>
#include <TThread.h>
#include <TLine.h>


//Set define to 0 to disable BL subtracion in fast shaper
#define BL_SUB 0


#define TEL_HIST_NUM	 6
#define TOT_HIST_NUM	96

namespace po = boost::program_options;

// GLOBAL vars  Now  Only one vsn 


#define ALG_DSP_MAX_LB     0  
#define ALG_DSP_SCALING    1
#define ALG_DSP_SLOW_SHAPE 2   // no data
#define ALG_DSP_FAST_SHAPE 3   // no data
#define ALG_DSP_SLOW_MAX   4
#define ALG_DSP_FAST_MAX   5
#define ALG_DSP_LIN_CFD    6
#define ALG_DSP_INTA       7
#define ALG_DSP_INTB       8
#define ALG_DSP_TZERO_CUB  9
#define ALG_DSP_SYNC      10
#define ALG_ALL_SAMPLES   11
#define ALG_DSP_RISETIME  12
#define ALG_DSP_BIT_PAT   13
#define ALG_DSP_MICRO     14
#define ALG_DSP_SMOOTH_RT 15
#define ALG_DSP_TRAP_FILT 16
#define ALG_FPGA_E_I      17
#define ALG_FPGA_DEBUG    18

#define BPVSN 7170
unsigned int BPDATA[6];
int LastBitPattern;

#include "SimulaClasses.h"
#include "FPGASim.h"
// #include "pFPGAVariable.h"
// #include "pFPGANetlistParser.h"
// #include "pFPGABlock.h"
// #include "pFPGAPostProcessor.h"
// #include "pFPGASimulatorBis.h"
// #include "pSignal.h"
// #include "pDigitalSignal.h"

#include "sys/types.h"
#include "sys/sysinfo.h"

void PrintMemUsage(){
  struct sysinfo memInfo;
  sysinfo (&memInfo);
  long long totalVirtualMem = memInfo.totalram;
  //Add other values in next statement to avoid int overflow on right hand side...
  totalVirtualMem += memInfo.totalswap;
  totalVirtualMem *= memInfo.mem_unit;
  long long virtualMemUsed = memInfo.totalram - memInfo.freeram;
  //Add other values in next statement to avoid int overflow on right hand side...
  virtualMemUsed += memInfo.totalswap - memInfo.freeswap;
  virtualMemUsed *= memInfo.mem_unit;
  printf("MemUsed = %Ld\n",virtualMemUsed);
}

//extern pDigitalSignal *SimulaFiltroRicostruzione(pDigitalSignal *, Settings *,int,int);
//extern pDigitalSignal *SimulaFiltroInterpolazione(pDigitalSignal *, Settings *,int,int);
//extern pDigitalSignal *SimulaTriggerLogic(pDigitalSignal *,Settings *,int);

TCanvas *ManyCanvas[4];
TH1F    *HistoGen[4];
TH1F    *HistoTrap[6];
TH1F    *HistoTrig[4];
TH1F    *HistoInterp[4];

static bool isRosetta,isRosetta_RT,isTraceVSN,isSigOnly,noSignal;

#define TRACEVSN
//HISTOGRAM FOR VSN MONITORING
#ifdef TRACEVSN
#define NSEG 8
int VSNCC[1000*(NSEG+2)];
TH2F *VSN_HISTO[NSEG];
TCanvas *VSNCanvas[NSEG];
#endif


#define ROSETTA
#ifdef ROSETTA
#include "Det_Pad.h"
  static Detector *ddd;
#endif

#define ROSETTA_REALTIME
#ifdef ROSETTA_REALTIME
#define SCALER_TIME 5.
#include "Det_Pad.h"
  static Detector *ddd_rt;
#endif	

TCanvas *theCanvas;
//TH1F *telHistograms[TEL_HIST_NUM];
//TH1F *totHistograms[TOT_HIST_NUM];
#define ONE_DIM   4
#define TWO_DIM   2
TH1F *oneHistograms[ONE_DIM];
TH2F *twoHistograms[TWO_DIM];
TObject  *Histograms[ONE_DIM+TWO_DIM];
TThread *displayupdatethread=NULL;
TThread *histogramfillthread=NULL;
TLine *LThresh;
#define _SIGNAL 0
#define _FPGA_E   1
#define _TRAP     1
#define _BIPOLAR  2
#define _CURRENT  3
#define _FPGA_I   2
#define _DSP_E    3
#define _FPGA_EVI 4
#define _E_DSPVFPGA 5
//#define EVENT
#define MANY_SIG
//#define SIG_ONLY
/*
static char const* const FzFec_str[] = { "FEC#0", "FEC#1", "FEC#2", "FEC#3", "FEC#4", "FEC#5", "FEC#6", "FEC#7", "", "", "", "", "", "", "", "ADC"  };
static char const* const FzDataType_str[] = { "QH1", "I1", "QL1", "Q2", "I2", "Q3", "ADC", "UNK" };
static char const* const FzTelescope_str[] = { "A", "B" };
static char const* const FzDetector_str[] = { "Si1", "Si2", "CsI" };*/

bool total;	// total view of BLOCK

int sel_vsn;
int nvsn;

struct var_par { void *par1; void * par2;};

static int nalgo_c=0;
static int nvsn_c=0;
static int nevents_c=0;

class Algorithm {
	
private:
	int n_algo;
	int size;
	int starting_channel;
	std::vector<unsigned short> dati;
public:
    Algorithm(int n_al,int nw,unsigned int *dato,int start)
    {	
	 nalgo_c++;
	 n_algo=n_al;
	 size=nw;
	 starting_channel=start;
	 dati.resize(size);
	 printf("Creating algo %d with data:\n",n_al);
	 for(int j=0;j<nw;j++){
	  dati[j]=dato[j]&(0xFFFF);
	  printf("%4.4x\n",dati[j]);
	 }
	}
	int GetNAlgo(){return n_algo;};
	int GetFirstNSample() {return starting_channel;};
	std::vector<unsigned short> &GetData(){return dati;};
   ~Algorithm(){
      dati.clear();
      nalgo_c--;
   }
};




class GarfVsn {
private:	
 int vsn;
 int nword;
 int vsn_ev;
 bool there_is_a_signal;
 std::vector<Algorithm *> algo;
public:
	GarfVsn(int v,int n, int vsnev,bool vf){
	  nvsn_c++;
       vsn=v;
	   nword=n;
	   vsn_ev=vsnev;
	   there_is_a_signal=vf;
	}

	int AddAlgorithm(int n, int ndati,unsigned int *dato,int starting_chan){
		Algorithm *alg=new Algorithm(n,ndati,dato,starting_chan);
		algo.push_back(alg);
	}
	std::vector<Algorithm *> &GetAlg() {return algo;};
	int GetNVsn(){return vsn;};
	int GetNEvVsn(){return vsn_ev;};
	bool ThereIsSignal() {return there_is_a_signal;}
	~GarfVsn(){
		nvsn_c--;
		for (std::vector<Algorithm *>::iterator it = algo.begin() ; it != algo.end(); ++it)
			delete(*it);
		algo.clear();
	}
};

class GarfEvent {
	
private:
	std::vector<GarfVsn *> vsn;
    int n_event;
public:	
	GarfEvent(){
	  nevents_c++;
	};
	
	void StoreNEvent(unsigned int LastData)
	{
	  n_event=	((LastData)&0x3C000000)>>18;
#ifdef EVENT
	 std::cout << "n_event=" << n_event << std::endl;
#endif		
	}
	int AddVsn(unsigned int *LastData,int nword)
	{
		bool there_is_a_signal=false;
		int starting_channel=0;
	   int nword_here=(((*LastData)&0x03FF0000)>>16);
	   unsigned int *FirstData=LastData-nword;
	   printf("Now Adding VSN From Data :\n");
	   for(int i=0;i<nword;i++) printf("%8.8x\n",FirstData[i]);
if(nword!=nword_here)
		  there_is_a_signal=true;
#ifdef DEBUG
    //   std::cout << "nword=" << nword << "  nword_here=" << nword_here << std::endl;
#endif
	   GarfVsn *v=new GarfVsn((*(LastData)&0xFFFF),nword,((*FirstData)&0xFFFF),there_is_a_signal);
	   vsn.push_back(v);
	   int j=1;
	   while(j<nword)
	    {

	     int n_dati;
		 int n_algo=(FirstData[j]&0xFF00)>>8;
		 if(n_algo != ALG_ALL_SAMPLES)
		     n_dati=FirstData[j]&0xFF;
		 else       /* for n_algo==ALG_ALL_SAMPLES  n_dati=(FirstData[j]&0xFF)*16   check!!!!! */
		   {  
			 n_dati=nword-j;
			starting_channel=j;
		   }
         j++;
		 v->AddAlgorithm(n_algo,n_dati,&FirstData[j],starting_channel);
		 j+=n_dati;
	    }
      }
    std::vector<GarfVsn *> &GetVsn(){return vsn;};
	int GetNEvent(){return n_event;};
    unsigned int BigtoLittle(unsigned int *value)
	{
		unsigned char *byte=(unsigned char *)value;
		unsigned char b0=byte[3];
		unsigned char b3=byte[0];
		unsigned char b1=byte[2];
		unsigned char b2=byte[1];
		byte[0]=b0;
		byte[3]=b3;
		byte[1]=b1;
		byte[2]=b2;
		return *value;
	}
	void ParseEvent(unsigned int *dati, int size)
     {  
      printf("Parsing Event\n");
	  int j=0;
	  for(int k=0;k<size;BigtoLittle(&dati[k]),k++);
	  while(j<size)
	  {
#ifdef DEBUG
		//std::cout << "j=" << j << std::endl;
#endif
        int jstart=j;
	    while(!((dati[j])&0x80000000)) j++;
#ifdef DEBUG		
		std::cout << "vsn =" << (dati[j]&0xFFFF) << std::endl;
#endif
	    this->AddVsn(&dati[j],j-jstart);
		getchar();
	    j++;
	  }
	  this->StoreNEvent(dati[j-1]);
     }
	
	~GarfEvent(){
		nevents_c--;
		for (std::vector<GarfVsn *>::iterator it = vsn.begin() ; it != vsn.end(); ++it)
			delete(*it);
		vsn.clear();
	}
};














void dumpOnScreen(GarfEvent *ev) {
	
        std::cout.setf(std::ios::hex,std::ios::basefield); 
        std::cout.setf(std::ios::showbase); 
    int nvsn=ev->GetVsn().size();
	std::cout << "Event " << ev->GetNEvent() << std::endl; 
	for(int i=0; i<nvsn ; i++)
	{
		std::cout << "VSN  " << ev->GetVsn()[i]->GetNVsn() << "  Ev: " <<  ev->GetVsn()[i]->GetNEvVsn() << "  " << ev->GetVsn()[i]->ThereIsSignal() << std::endl;  
		int nalg=ev->GetVsn()[i]->GetAlg().size();
		for(int j=0 ; j<nalg ; j++)
		{
			std::cout << "ALG: " << ev->GetVsn()[i]->GetAlg()[j]->GetNAlgo() <<  "   ";
			int ndati=ev->GetVsn()[i]->GetAlg()[j]->GetData().size();
			if(ev->GetVsn()[i]->GetAlg()[j]->GetNAlgo() == ALG_ALL_SAMPLES)
			  {
				 std::cout << "ndati=" << ndati << std::endl;
				 for(int k=0 ; k<ndati ; k++)
				    { 
				      std::cout << ev->GetVsn()[i]->GetAlg()[j]->GetData()[k] << "  ";
                      if(k%10==9)  std::cout << std::endl;
					}
			  }
			else
			{
			 for(int k=0 ; k<ndati ; k++)
				std::cout << ev->GetVsn()[i]->GetAlg()[j]->GetData()[k] << "  ";
			}
			std::cout << std::endl;
		}
	}


   std::cout << "### END of event ###" << std::endl;
}

// ### DISPLAY UPDATE THREAD ###

void *displayupdate(void *var) { 

   while (1) { 
//       printf("USLEEPING\n");
      usleep(100000); // delay 1/10 second
//       PrintMemUsage();
#ifdef MANY_SIG
      if(total) {

         for(int i=0; i<TOT_HIST_NUM; i++) {

            theCanvas->cd(i + 1);
            gPad->Modified();
            //gPad->Update();
         }

      } else {
      if(noSignal){}
      else if(!isSigOnly){
         int j_max[4]={4,6,4,4};
		 for(int i=0; i<4 ; i++)
	       for(int j=0; j<j_max[i] ; j++)
		     (ManyCanvas[i]->cd(j+1))->Modified();
		 for(int i=0;i<4 ;i++)
			 ManyCanvas[i]->Update();
      }else{
	 ManyCanvas[0]->Modified();
	 ManyCanvas[0]->Update();
      }
/*		 
         for(int i=0; i<TEL_HIST_NUM; i++) { 

            theCanvas->cd(i + 1);
            gPad->Modified();
            //gPad->Update();
         }*/
      }

#else
      theCanvas->cd(0);
	  theCanvas->cd();
      gPad->Modified();
	   theCanvas->Update();
#endif

#ifdef TRACEVSN
	   if(isTraceVSN){
    for(int i=0;i<=(NSEG-1-((NSEG-1)%4))/4;i++){
     // printf("In update VSN CANVAS %d\n",i);
      for(int j=0;j<4;j++){
	 VSNCanvas[i]->cd(j+1);
	// printf("In update VSN CANVAS %d, gpad=%p\n",i,gPad);
	 gPad->Modified();
      }
      VSNCanvas[i]->Update();
    }
	  }
#endif      

#ifdef ROSETTA
    if(isRosetta) ddd->UpdateCanvases();
#endif
#ifdef ROSETTA_REALTIME
    if(isRosetta_RT) ddd_rt->UpdateCanvases();
#endif
//     PrintMemUsage();
    }
}

int connectdisplayupdate(void *var) { 

  displayupdatethread = new TThread("displayupdatethread",displayupdate,var);

  if  (displayupdatethread==NULL) { 

      printf("the displayupdate thread did not start\n");
      return(-1);

  } else {
 
    displayupdatethread->Run();
    return(0);
  }
}

void LinkSimulation(pFPGASimulatorBis *sym,pDigitalSignal *in,Settings* TheSettings){
	 sym->EnableDebug();
     sym->SetInputSignal(in,(char*)"INPUT");//input mapped
     sym->PrintActiveInput();
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->ST_rt),(char*)"RT");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->ST_rt_ft),(char*)"RTFT");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->ST_cut),(char*)"CUT");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->ST_shift),(char*)"SHIFT");
     sym->SetParameterValue((Long64_t)(TheSettings->TRAP_TAU),(char*)"TAU");
     sym->SetParameter(TheSettings->TRAP_ACCU1,(char*)"ACCU1");//variable
     sym->SetParameter(TheSettings->TRAP_ACCU2,(char*)"ACCU2");//variable
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->FT_rt),(char*)"T_RT");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->FT_rt_ft),(char*)"T_RTFT");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->FT_bldelay),(char*)"T_BL_DEL");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->FT_bllength),(char*)"T_BL_LEN");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->FT_holdoff),(char*)"T_HOLDOFF");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->FT_thresh),(char*)"T_THS");
     sym->SetParameterValue((Long64_t)(TheSettings->BL_HOLDTIME),(char*)"BL_HOLDOFF");
     sym->SetParameterValue((Long64_t)(BL_SUB),(char*)"BL_ENA");
     sym->SetParameter(TheSettings->TRIG_MA,(char*)"T_MA");//variable
     sym->SetParameterValue((Long64_t)(TheSettings->SPL_AV_LSEL),(char*)"BS_AV_LSEL");
     sym->SetParameterValue((Long64_t)(TheSettings->SPL_AV_BYPASS),(char*)"BS_AV_BYP");
     sym->SetParameterValue(TheSettings->interp_coeff,(char*)"BS_COEFF");
     sym->SetParameterValue((Long64_t)(TheSettings->GetParams()->bspline_shift),(char*)"BS_SHIFT");
     sym->SetParameterValue(TheSettings->rec_coeff,(char*)"BS_REC");
     sym->SetParameter(TheSettings->BS_MA,(char*)"BS_MA");//variable
     sym->SetParameter(&(TheSettings->PRET_LONG),(char*)"PRET");
     sym->PrintActiveInput();
}

   
   // ### HISTOGRAM FILL THREAD ###

void *histogramfill(void *var) {

  var_par *varp=(struct var_par *)var;
  zmq::socket_t *zmq_sub = (zmq::socket_t *) varp->par1;
  zmq::message_t event;  
  std::string name="PARAMETERS";
  
  std::string first_string;
     dspbo_data *dati_mobo=new dspbo_data();
     int jlui;
     double FT_thresh;
     Long64_t pretrig_temp;
     dspbo_param *fpga_settings=(dspbo_param *)varp->par2;
     Settings *TheSettings=new Settings(fpga_settings);
     pDigitalSignal *sig_fpga=new pDigitalSignal(2048,14,0);
     //init simulation here!!!!!!!!!!!!!
     //creation
     pFPGASimulatorBis *fpgaSim=new pFPGASimulatorBis((char*)"MAINSCHEMA.txt");
     //Linking to input/parameters values
     LinkSimulation(fpgaSim,sig_fpga,TheSettings);
     
     while (1) {
       GarfVsn *SelVsn=NULL;
       zmq_sub->recv(&event);
       LastBitPattern=0;
#ifdef ROSETTA
       if(isRosetta) ddd->NewEvent();
#endif
       first_string.assign((char *)event.data(),name.size());
       if(name==first_string)
        { 
		 unsigned char vsn0=*((char *)event.data()+name.size());
         unsigned char vsn1=*((char *)event.data()+name.size()+1);
         sel_vsn=((unsigned short)(vsn0<<8)|vsn1);
	if(nvsn!=0 && sel_vsn!=nvsn) continue;
         std::cout << "---" << first_string << "   "  << name << "  vsn to be displayed " << sel_vsn << std::endl;
	     unsigned short *settings=(unsigned short *)event.data();
         FILE *fpga=fopen("FPGA_settings","w");
	     settings+=(name.size()/2+1);
         for(int nb=name.size() ; nb < event.size() ; nb+=STRUCT_DATA)
         {
	      settings=dati_mobo->ParseData(settings);
          fwrite(dati_mobo,sizeof(dspbo_data),1,fpga);
         }
         std::cout << "   written on file " << std::endl;
         fclose(fpga);
		
//	  FILE *fpga=fopen("FPGA_settings_da_non_toccare.bb","r");
	     fpga=fopen("FPGA_settings","r");

	     while(fread(dati_mobo,sizeof(dspbo_data),1,fpga))
	        if(dati_mobo->GetVsn() == (sel_vsn/10)*10)
		     {
			  fpga_settings=dati_mobo->GetChannelParam(sel_vsn%10);
			  TheSettings->Init();
			  FT_thresh=fpga_settings->FT_thresh;
                          LThresh->SetY1(FT_thresh);
                          LThresh->SetY2(FT_thresh);
                          LThresh->SetLineColor(kRed);
                          LinkSimulation(fpgaSim,sig_fpga,TheSettings);
			  std::cout << "****************************   " << FT_thresh << std::endl; 
			 break;
		     }
	    }	
	   else
	   {
	    GarfEvent *ev=new GarfEvent();
            ev->ParseEvent((unsigned int *)event.data(),event.size()/4);
// 			dumpOnScreen(ev);
// 			getchar();
	 //look if in ev there is selected vsn
	    int totvsn=ev->GetVsn().size();
#ifdef EVENT
	    std::cout << "nVsn=" << ev->GetVsn().size() << std::endl;
#endif
//	    std::vector<GarfVsn *> vit=ev->GetVsn();
#ifdef TRACEVSN
	    if(isTraceVSN) for(int i=0;i<1000*(NSEG+2);i++) VSNCC[i]=0;
#endif
	    for (int i=0 ; i<ev->GetVsn().size(); i++)
	     {
		if(ev->GetVsn()[i]->GetNVsn() == BPVSN){
	      std::vector<Algorithm *> alg=ev->GetVsn()[i]->GetAlg();
	      for (int it=0; it<alg.size() ; it++){
		  switch (alg[it]->GetNAlgo() & 0x7F){
		    case ALG_DSP_BIT_PAT:
		      for(int j=0;j<6;j++) BPDATA[j]=alg[it]->GetData()[j];
		      LastBitPattern=alg[it]->GetData()[5];
		      break;
		    default:
		      break;
		  }
	      }
	  }
	     }
	     
#ifdef ROSETTA_REALTIME
	   if(isRosetta_RT){	     
	    //loop over VSN  to find FPGA DATA (algo 17)
	     for (int i=0 ; i<ev->GetVsn().size(); i++)
	     {
	     	std::vector<Algorithm *> alg=ev->GetVsn()[i]->GetAlg();
                for (int it=0; it<alg.size() ; it++){
			if((alg[it]->GetNAlgo() & 0x7F)==ALG_FPGA_E_I){
				printf("Vsn%d-> Algo 17 has %d data\n",ev->GetVsn()[i]->GetNVsn(),alg[it]->GetData().size());
				if(alg[it]->GetData().size()>=6){
				        printf("Data are %4.4x %4.4x\n",alg[it]->GetData()[5],alg[it]->GetData()[4]);
					unsigned int vv=(alg[it]->GetData()[5]<<12 | alg[it]->GetData()[4]);
					double rate=(double)vv/SCALER_TIME;
					ddd_rt->UpdateCount(ev->GetVsn()[i]->GetNVsn(),rate);
				}
				break;
			}		
		}	     
	     }	     
	    }
#endif
	     
	    
	    for (int i=0 ; i<ev->GetVsn().size(); i++)
	     {
	      std::string VsnName="VSN  ";	
	      
#ifdef TRACEVSN
	      if(isTraceVSN){
	      int IVSN=(ev->GetVsn()[i]->GetNVsn()-(ev->GetVsn()[i]->GetNVsn()%1000))/1000-1;
	      VSNCC[ev->GetVsn()[i]->GetNVsn()]++;
	      if(IVSN>=0 && IVSN<NSEG){
		int BVSN,subVSN;
		subVSN=ev->GetVsn()[i]->GetNVsn()%10;
		BVSN=((ev->GetVsn()[i]->GetNVsn()%1000)-subVSN)/10;
		VSN_HISTO[IVSN]->Fill(BVSN,7-subVSN,1);
		
	      }
	      }
#endif
#ifdef ROSETTA
	    if(isRosetta) ddd->AddHit(ev->GetVsn()[i]->GetNVsn());
#endif
#ifdef EVENT
          std::cout << "i=" << i << "  vsn=" << ev->GetVsn()[i]->GetNVsn() << "  n_alg=" << ev->GetVsn()[i]->GetAlg().size() << std::endl; 
#endif
	  
	 if(sel_vsn)
	      {
	       if(ev->GetVsn()[i]->GetNVsn() == sel_vsn) 
		          {
				SelVsn=ev->GetVsn()[i];
					VsnName+=std::to_string(sel_vsn);
					HistoGen[0]->SetTitle(VsnName.c_str());
					HistoTrap[0]->SetTitle(VsnName.c_str());
					HistoTrig[0]->SetTitle(VsnName.c_str());
					HistoInterp[0]->SetTitle(VsnName.c_str());					
//					TH1F *this_histo=(TH1F*)Histograms[_SIGNAL];
//				    this_histo->SetTitle(VsnName.c_str());
					break;					  
				  }
	      }
	     else
		  {
		    
		   if(ev->GetVsn()[i]->ThereIsSignal())
		   {
		     		    printf("Sono entrato qui 2 vsn=%d\n",ev->GetVsn()[i]->GetNVsn());
	
			   
			   
			   SelVsn=ev->GetVsn()[i];
			   VsnName+=std::to_string(ev->GetVsn()[i]->GetNVsn());
			   if(i!=jlui)
			    {
//				   TH1F *this_histo=(TH1F*)Histograms[_SIGNAL];
//				   this_histo->SetTitle(VsnName.c_str());
			      //  printf("Sono arrivato qui 0 vsn=%d\n",ev->GetVsn()[i]->GetNVsn());
					HistoGen[0]->SetTitle(VsnName.c_str());
					HistoTrap[0]->SetTitle(VsnName.c_str());
					HistoTrig[0]->SetTitle(VsnName.c_str());
					HistoInterp[0]->SetTitle(VsnName.c_str());
					//	printf("Sono arrivato qui 1 vsn=%d\n",ev->GetVsn()[i]->GetNVsn());
				   jlui=i;
				}
			   break;
		   }
			   
		  }
	     }

	    // printf("Sono arrivato qui 2 vsn=%d\n",ev->GetVsn()[jlui]->GetNVsn());
        if(SelVsn)
	    {
	     short bitshift=0;
	     double baseline;
	     double rawmax,maxpos;
	     double n528slowmax,n528fastmax;
	     double fpga_e_max,fpga_i_max;
	     TH1F *hs,*h;
	     TH2F *h2,*h3;
	     TH1D *htrap,*hbip,*hcurr;
	     Algorithm *ThisAlgo;
	     std::vector<Algorithm *> alg=SelVsn->GetAlg();
	     for (int it=0; it<alg.size() ; it++)
	      {
#ifdef EVENT
		   std::cout << "nalg=" << alg.size() << "  it=" << it <<" n=" << alg[it]->GetNAlgo() << std::endl; 
#endif

		   pDigitalSignal *fpga;
		   switch (alg[it]->GetNAlgo() & 0x7F) // algorithms are in raising order
	    	{
			case ALG_ALL_SAMPLES :
	//			hs=(TH1F *)Histograms[_SIGNAL];
#ifdef EVENT				
				std::cout << "n=" << alg[it]->GetData().size() << "   start=" << alg[it]->GetFirstNSample() << std::endl;
#endif
				sig_fpga->SetN(alg[it]->GetData().size());
				printf("Riempio i segnali\n");
				for(int i=0;i<alg[it]->GetData().size();i++)
				{
					// hs->SetBinContent(i+alg[it]->GetFirstNSample(),alg[it]->GetData()[i]);
                    HistoGen[0]->SetBinContent(i+alg[it]->GetFirstNSample(),alg[it]->GetData()[i]);
                    HistoTrap[0]->SetBinContent(i+alg[it]->GetFirstNSample(),alg[it]->GetData()[i]);
                    HistoTrig[0]->SetBinContent(i+alg[it]->GetFirstNSample(),alg[it]->GetData()[i]);
                    HistoInterp[0]->SetBinContent(i+alg[it]->GetFirstNSample(),alg[it]->GetData()[i]);                   
					sig_fpga->SetAt(alg[it]->GetData()[i],i);	
				}
				printf("Riempiti i segnali\n");
				sig_fpga->SaturateSignal();
				/* get settings for this vsn 
				 dspbo_param vsn_param; defined elsewhere
				 */

				
#define SLOW_AFTER_PZC 0
#define SLOW_AFTER_SHIFTING 1
#define SLOW_AFTER_DIFF1 2
#define SLOW_AFTER_ACCU1 3
#define SLOW_AFTER_CUTTING 4
#define SLOW_AFTER_DIFF2 5
#define SLOW_AFTER_ACCU2 6
#define SLOW_FINAL 7
#define SLOW_FIRST_OUT 8
#define SLOW_SECOND_OUT 9
#define FAST_AFTER_DIFF1 0
#define FAST_AFTER_DIFF2 1
#define FAST_AFTER_ACCU 2
#define FAST_AFTER_DIFF3 3
#define FAST_FINAL 4
#define TRG_AFTER_DELAY 0
#define TRG_AFTER_AVERAGE_FIRST 6
#define TRG_AFTER_AVERAGE 1
#define TRG_BL_HOLDED 2
#define TRG_AFTER_BLSUB 3
#define TRG_AFTER_THSUB 4
#define TRG_HOLD 5
#define TRG_SIG 7
#define SPLINE_AFTER_AVERAGE 0
#define SPLINE_AFTER_DELAYSUM 1
#define SPLINE_AFTER_MULTI 2
#define SPLINE_ADDER_1 3
#define SPLINE_ADDER_2 4
#define SPLINE_ADDER_3 5
#define SPLINE_FINAL 6
#define REC_KERNEL_GRAPH 0
#define REC_AFTER_MULTI 1
#define REC_COMPARER_1 2
#define REC_COMPARER_2 3
#define REC_COMPARER_3 4
#define REC_COMPARER_4 5
#define REC_FULL 6

if(!isSigOnly){		      
                    fpga_settings->print();
                    pretrig_temp=TheSettings->PRET_LONG;
                    TheSettings->PRET_LONG-=(Long64_t)alg[it]->GetFirstNSample();
                    fpgaSim->Process();
                    TheSettings->PRET_LONG=pretrig_temp;
                    FT_thresh=(double)fpgaSim->GetInputPar((char*)"T_THS");
                    LThresh->SetY1(FT_thresh);
                    LThresh->SetY2(FT_thresh);
                    LThresh->SetLineColor(kRed);
                    
                    
                    
 	            //fpga=SimulaSlowTrap(sig_fpga,TheSettings,SLOW_FINAL);
                    fpga=fpgaSim->GetVisibleSignal((char*)"TRAP_OUT");
 				for(int j=0; j<fpga->GetN() ; j++)
 				{
 			      HistoGen[1]->SetBinContent(j,(double)fpga->At(j));
 			      HistoTrap[5]->SetBinContent(j,(double)fpga->At(j));
 				}
 				//delete(fpga);
	            //fpga=SimulaSlowTrap(sig_fpga,TheSettings,SLOW_AFTER_SHIFTING);
	            fpga=fpgaSim->GetVisibleSignal((char*)"trap:PZ_SIG_SHIFT");
				for(int j=0; j<fpga->GetN() ; j++)
			      HistoTrap[1]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
			    //fpga=SimulaSlowTrap(sig_fpga,TheSettings,SLOW_AFTER_DIFF1);
                    fpga=fpgaSim->GetVisibleSignal((char*)"trap:FIRST_DIFF");
				for(int j=0; j<fpga->GetN() ; j++)
			      HistoTrap[2]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
                        //fpga=SimulaSlowTrap(sig_fpga,TheSettings,SLOW_AFTER_ACCU1);				
                    fpga=fpgaSim->GetVisibleSignal((char*)"trap:INTERM_SIG");
				for(int j=0; j<fpga->GetN() ; j++)
			      HistoTrap[3]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
			 //   fpga=SimulaSlowTrap(sig_fpga,TheSettings,SLOW_AFTER_DIFF2);		
                    fpga=fpgaSim->GetVisibleSignal((char*)"trap:SECOND_DIFF");
				for(int j=0; j<fpga->GetN() ; j++)
			      HistoTrap[4]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
//                hbip=(TH1D *)Histograms[_BIPOLAR];
	            //fpga=SimulaFastTrap(sig_fpga,TheSettings,FAST_FINAL);
                     fpga=fpgaSim->GetVisibleSignal((char*)"trig:FS_OUT");         
				for(int j=0; j<fpga->GetN() ; j++)
//					hbip->SetBinContent(j,(double)fpga->At(j));
				 {
					HistoTrig[1]->SetBinContent(j,(double)fpga->At(j));
                	HistoGen[3]->SetBinContent(j,(double)fpga->At(j));
				 }
				//delete(fpga);
			    //fpga=SimulaTriggerLogic(sig_fpga,TheSettings,TRG_BL_HOLDED);
			fpga=fpgaSim->GetVisibleSignal((char*)"trig:BL_OUT1");
				for(int j=0; j<fpga->GetN() ; j++)
					HistoTrig[2]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
				//fpga=SimulaTriggerLogic(sig_fpga,TheSettings,TRG_AFTER_BLSUB);
                        fpga=fpgaSim->GetVisibleSignal((char*)"trig:COMP_SIG");
				for(int j=0; j<fpga->GetN() ; j++)
					HistoTrig[3]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
//                hcurr=(TH1D *)Histograms[_CURRENT];
	            //fpga=SimulaFiltroRicostruzione(sig_fpga,TheSettings,REC_COMPARER_4,0);
	            fpga=fpgaSim->GetVisibleSignal((char*)"BS_OUT");   
				for(int j=0; j<fpga->GetN() ; j++)
//					hcurr->SetBinContent(j,(double)fpga->At(j));
				 {
					HistoGen[2]->SetBinContent(j,(double)fpga->At(j));
					HistoInterp[2]->SetBinContent(j,(double)fpga->At(j));
				 }	
				//delete(fpga);
			    //fpga=SimulaFiltroInterpolazione(sig_fpga,TheSettings,SPLINE_FINAL,0);
			    fpga=fpgaSim->GetVisibleSignal((char*)"spline:CSIG") ; 
				for(int j=0; j<fpga->GetN() ; j++)
					HistoInterp[1]->SetBinContent(j,(double)fpga->At(j));
				//delete(fpga);
			}	     
				break;
			case ALG_FPGA_E_I :
				fpga_e_max=(unsigned int)(alg[it]->GetData()[1]<<16 | alg[it]->GetData()[0]);
				fpga_i_max=(unsigned int)(alg[it]->GetData()[3]<16 | alg[it]->GetData()[2]);
				//HistoGen[3]->Fill(fpga_e_max,1.);
				HistoInterp[3]->Fill(fpga_e_max,1.);
// 				h=(TH1F *)Histograms[_FPGA_E];
//                 h->Fill(fpga_e_max,1.);
// 				h=(TH1F *)Histograms[_FPGA_I];
// 				h->Fill(fpga_i_max,1.);
// 				h2=(TH2F *)Histograms[_FPGA_EVI];
// 				h2->Fill(fpga_e_max,fpga_i_max);
// 				h3=(TH2F *)Histograms[_E_DSPVFPGA];
// 				h3->Fill(n528slowmax,fpga_e_max,1.);
#ifdef EVENT
				printf(" --- %4.4x   %4.4x  ---    ",(unsigned int)(alg[it]->GetData()[0]),(unsigned int)(alg[it]->GetData()[1]));
				std::cout << "fpga_e_max=" << fpga_e_max << std::endl;
#endif
				break;
			case ALG_DSP_MAX_LB :
				baseline=(unsigned int)(alg[it]->GetData()[0]<<16 | alg[it]->GetData()[1]);
				rawmax=(unsigned int)alg[it]->GetData()[2];
				maxpos=(unsigned int)alg[it]->GetData()[3];
				break;
			case ALG_DSP_SLOW_MAX :
				n528slowmax=(unsigned int)(alg[it]->GetData()[1]<<16 | alg[it]->GetData()[0]);
#ifdef EVENT
				printf(" --- %4.4x   %4.4x  ---",(unsigned int)(alg[it]->GetData()[0]),(unsigned int)(alg[it]->GetData()[1]));

#endif				
				if(bitshift >= 0)
				  n528slowmax/=(double)(1<<bitshift);
				else
				  n528slowmax*=(double)(1<<(-bitshift));
#ifdef EVENT
				std::cout << "bitshift=" << bitshift << "   n528slowmax=" << n528slowmax << std::endl;
#endif
				break;
			case ALG_DSP_FAST_MAX :
				n528fastmax=(unsigned int)(alg[it]->GetData()[1]<<16 | alg[it]->GetData()[0]);
			    if(bitshift >= 0)
				  n528fastmax/=(double)(1<<bitshift);
				else
				  n528fastmax*=(double)(1<<(-bitshift));
				break;	
			case ALG_DSP_SCALING :
#ifdef EVENT
				std::cout << "ndati=" << alg[it]->GetData().size() << "   value=" << alg[it]->GetData()[0] << std::endl; 
#endif
				bitshift=alg[it]->GetData()[0];
				break;
			case ALG_FPGA_DEBUG :
				for(int i=0; i < alg[it]->GetData().size() ; i++)
					printf("%4.4x%c",alg[it]->GetData()[i] ,i%4 == 3 ? '\n' : ' ');
				TheSettings->SetDebugData(alg[it]->GetData());
				break;
		}  
	   }
		
	 }
	 /* riempi gli istogrammi */
	delete (ev);  
	 
  }
#ifdef TRACEVSN
  if(isTraceVSN){
  for(int i=0;i<1000*(NSEG+2);i++){
      if(VSNCC[i]>1){
	 printf("Found Event with Repeated VSN. Aborting\n");
	  pthread_exit(NULL);// (code execution never gets here)
      }
  }
  }
#endif
    printf("****************************************\n");
    printf("***************%2.2x*********************\n",LastBitPattern);
    for(int k=0;k<6;k++) printf("%2.2x\n",BPDATA[k]);
    printf("****************************************\n");
    //   if(LastBitPattern==0) getchar();
    
    //print allocated vars
    printf("Status: %d Algo, %d Vsn, %d Events\n",nalgo_c,nvsn_c,nevents_c);
    }
  pthread_exit(NULL);// (code execution never gets here)
}

int connecthistogramfill(void *var) { 
	
  printf("SelVsn=%d\n",sel_vsn);
  histogramfillthread = new TThread("histogramupdatethread",histogramfill, (struct var_param *) var);

  if (histogramfillthread==NULL) { 

     printf("the histogramfill thread did not start\n");
     return(-1);

  } else {

     histogramfillthread->Run();
     return(0);
  }
}

int main(int argc, char *argv[]) {


   zmq::context_t zmq_ctx(1);
   zmq::socket_t zmq_sub(zmq_ctx, ZMQ_SUB);
   zmq::message_t event;
   dspbo_param *fpga_settings=new dspbo_param();
   var_par varp;
   GarfEvent *ev=new GarfEvent();
   std::string hostname, port,mod;
   std::string url;
   //int nvsn;

   // handling of command line parameters
   po::options_description desc("\nGarf Spy - allowed options");

   desc.add_options()
    ("help", "produce help message")
    ("host", po::value<std::string>(), "Acq hostname (publisher)")
    ("port", po::value<std::string>(), "[optional] publisher port (default: 7777)")
    ("single","[optional] single shot, dump first acquired event to screen")
    ("vsn", po::value<unsigned int>(), "VSN card number to spy")
    ("mode",po::value<std::string>(), "[optional] Mode for Garfield Spy (defaule: oscillo")
   ;

   po::variables_map vm;
   po::store(po::parse_command_line(argc, argv, desc), vm);
   po::notify(vm);

   if (vm.count("help")) {
      std::cout << desc << "\n";
      return 0;
   }
   // =====================
   if (vm.count("host")) {
      hostname = vm["host"].as<std::string>();
   } else {
      std::cout << "ERROR: host missing" << std::endl;
      return -1;
   }

   if (vm.count("port")) {
      port = vm["port"].as<std::string>(); 
   } else {
      port = "7777";
   }

    if (vm.count("mode")) {
      mod = vm["mode"].as<std::string>(); 
   } else {
      mod = "oscillo";
   }
   
   if(!strcmp(mod.c_str(),"rosetta")){
     isSigOnly=true;
     noSignal=false;
     isRosetta=true;
     isRosetta_RT=false;
     isTraceVSN=false;
   }
   else if(!strcmp(mod.c_str(),"scaler")){
     isSigOnly=true;
     noSignal=false;
     isRosetta=false;
     isRosetta_RT=true;
     isTraceVSN=false;
   }
   else if(!strcmp(mod.c_str(),"tracer")){
     isSigOnly=true;
     noSignal=false;
     isRosetta=false;
     isRosetta_RT=false;
     isTraceVSN=true;
   }
   else if(!strcmp(mod.c_str(),"oscillo")){
     isSigOnly=true;
     noSignal=false;
     isRosetta=false;
     isRosetta_RT=false;
     isTraceVSN=false;
   }
   else if(!strcmp(mod.c_str(),"fpga")){
     isSigOnly=false;
     noSignal=false;
     isRosetta=false;
     isRosetta_RT=false;
     isTraceVSN=false;
   }
   else{
     isSigOnly=true;
     noSignal=false;
     isRosetta=false;
     isRosetta_RT=false;
     isTraceVSN=false;
   }
   
   std::cout<< "Running in "<<mod<<" mode\n";
   url = "tcp://" + hostname + ":" + port;

   //zmq_sub.connect("tcp://10.253.1.248:5563");
   //zmq_sub.connect("tcp://fzdaq01:5563");

   std::cout << "connect to: " << url << std::endl;

   try { 

      zmq_sub.connect(url.c_str()); 

   } catch(zmq::error_t zmq_err) {

      std::cout << "ERROR: connection failed - " << zmq_err.what() << std::endl;
      return -1;
   }

   zmq_sub.setsockopt(ZMQ_SUBSCRIBE, "", 0);
   std::cout << " dopo ZMQ_SUBSCRIBE " << std::endl;
   zmq::message_t FPGA_settings;
   zmq_sub.recv(&FPGA_settings);
   std::cout << "received  " << FPGA_settings.size() << std::endl;
   dspbo_data *dati_mobo=new dspbo_data();
//    {
//     FILE *fpga=fopen("ARRIVO.bb","w");
//     fwrite(FPGA_settings.data(),sizeof(char),FPGA_settings.size(),fpga);
//     fclose(fpga);
//    }
   std::string name="PARAMETERS"; /*it has to be 5 short */
   
   unsigned short *settings=(unsigned short *)FPGA_settings.data();
   for(int j=0;j<name.size()+2;j++)
     printf("%2.2x(%d) ",((char*)FPGA_settings.data())[j],((char*)FPGA_settings.data())[j]);
   printf("\n");
   std::string first_string;
   first_string.assign((char *)FPGA_settings.data(),name.size());
   std::cout << "---" << first_string << "   "  << name << std::endl;
   if(name==first_string)
    {
     unsigned char vsn0=*((char *)FPGA_settings.data()+name.size());
     unsigned char vsn1=*((char *)FPGA_settings.data()+name.size()+1);
     sel_vsn=((unsigned short)(vsn0<<8)|vsn1);
     std::cout << "---" << first_string << "   "  << name << "  vsn to be displayed " << sel_vsn << std::endl;
     FILE *fpga=fopen("FPGA_settings","w");
	 settings+=(name.size()/2+1);
     for(int nb=name.size(); nb < FPGA_settings.size() ; nb+=STRUCT_DATA)
      {
	   settings=dati_mobo->ParseData(settings);
       fwrite(dati_mobo,sizeof(dspbo_data),1,fpga);
      }
     std::cout << "   written on file " << std::endl;
     fclose(fpga);
	}
   if (vm.count("single")) {
	   
      std::cout << "single event " << std::endl;
	  while(1)
	  {
        zmq_sub.recv(&event);
	    std::cout << " received event size=" << event.size() << std::endl;
		if (event.size() > 4000) break;
	  }
	  unsigned int *dat=(unsigned int *)event.data();
      for(int j=0; j< event.size()/4 ; j++)
		  printf("%8.8x%c",dat[j],j%10==9 ? '\n' : ' ');
      ev->ParseEvent((unsigned int *)event.data(), event.size()/4) ;

      std::cout << "parsing succedeed ! - event size = " << event.size() << std::endl;
      dumpOnScreen(ev);
     

      return 0;
   }

   if(vm.count("vsn")) 
     {
       printf("Sono in VSN\n");
      nvsn = vm["vsn"].as<unsigned int>();
	  dspbo_data *board_settings=new dspbo_data();
//	  FILE *fpga=fopen("FPGA_settings_da_non_toccare.bb","r");
	  FILE *fpga=fopen("FPGA_settings","r");

	  printf("Reading from file fpga=%d\n",fpga);
	  if(fpga!=0){
	  while(fread(board_settings,sizeof(dspbo_data),1,fpga))
	     if(board_settings->GetVsn() == (nvsn/10)*10)
		 {
			 fpga_settings=board_settings->GetChannelParam(nvsn%10);
			 break;
		 }
	    printf("Finita la lettura\n");
	    }
	   }
 
   else 
   {
      nvsn = 0;
   }

   //total=true;
   total = false;

   LThresh=new TLine(0,0,2048,0);

   std::cout << "starting GARF SPY GUI interface for: " << "B" << nvsn << "-" <<  std::endl;

   TApplication* rootapp = new TApplication("GARF SPY GUI", &argc, argv);

#ifdef ROSETTA
   if(isRosetta){
    genera_VSNMAP_RCOSI();
    genera_VSNMAP_RCOCSI();
    genera_VSNMAP_RCOIC();
    genera_VSNMAP_GARFCSIFW();
    genera_VSNMAP_GARFCSIBW();
    genera_VSNMAP_GARFUSFW();
    ddd=new Detector();
    ddd->AddGroup("RCo_Silicon Detectors","VSNMAP_SI.dat",25);
    ddd->AddGroup("RCo_CsI Detectors","VSNMAP_CSI.dat",25);
    ddd->AddGroup("RCo_IC Detectors","VSNMAP_IC.dat",25);
    ddd->AddGroup("GARF_FW_CSI Detectors","VSNMAP_GCSIF.dat",100);
    ddd->AddGroup("GARF_BW_CSI Detectors","VSNMAP_GCSIB.dat",100);
    ddd->AddGroup("GARF_FW_uStrip Detectors","VSNMAP_GUSF.dat",90);
    ddd->Clear();
    ddd->UpdateCanvases();
   }
#endif

#ifdef ROSETTA_REALTIME
   if(isRosetta_RT){
    genera_VSNMAP_RCOSI();
    genera_VSNMAP_RCOCSI();
    //genera_VSNMAP_RCOIC();
    genera_VSNMAP_GARFCSIFW();
    //genera_VSNMAP_GARFCSIBW();
//    genera_VSNMAP_GARFUSFW();
    ddd_rt=new Detector(false);
    ddd_rt->AddGroup("RCo_Silicon Detectors SCALER","VSNMAP_SI.dat",25);
    ddd_rt->AddGroup("RCo_CsI Detectors SCALER","VSNMAP_CSI.dat",25);
    //ddd->AddGroup("RCo_IC Detectors","VSNMAP_IC.dat",25);
    ddd_rt->AddGroup("GARF_FW_CSI Detectors SCALER","VSNMAP_GCSIF.dat",100);
    //ddd->AddGroup("GARF_BW_CSI Detectors","VSNMAP_GCSIB.dat",100);
    //ddd->AddGroup("GARF_FW_uStrip Detectors","VSNMAP_GUSF.dat",90);
    ddd_rt->Clear();
    ddd_rt->UpdateCanvases();
   }
#endif
   
   
   //theCanvas is allocated for the life of the program:

   // sel_vsn=nvsn;
   if(total) {
          // for each VSN
	      Double_t w = 1024;
          Double_t h = 768;
          theCanvas = new TCanvas("theCanvas", "the Canvas", w, h);
          theCanvas->SetWindowSize(w + (w - theCanvas->GetWw()), h + (h - theCanvas->GetWh()));
          {	

           Histograms[_SIGNAL] = new TH1F("Signal", "Signal", 2048, 0, 2048);
		   
		   Histograms[_TRAP] = new TH1D("Trapezio", "Trapezio", 2048, 0, 2048);
		   Histograms[_BIPOLAR] = new TH1D("Bipolar", "Bipolar", 2048, 0, 2048);
		   Histograms[_CURRENT] = new TH1D("Current", "Current", 2048, 0, 2048);
		   
		//   Histograms[_FPGA_E] = new TH1F("FPGA_E", "FPGA_E", 2000, 0, 40000);
        //   Histograms[_FPGA_I] = new TH1F("FPGA_I", "FPGA_I", 2000, 0, 40000);
        //   Histograms[_DSP_E] = new TH1F("DSP_E", "DSP_E", 2048, 0, 2048);
           Histograms[_E_DSPVFPGA] = new TH2F("E_DSPvFPGA", "E_DSPvFPGA", 400, 0, 4000,400.0,4000);
           Histograms[_FPGA_EVI] = new TH2F("FPGA_EvI", "FPGA_EvI", 400, 0, 40000,400,0,40000);
		   
          }
      
#ifdef MANY_SIG
      // create the sub pads:
      theCanvas->Divide(3, 2);

      // draw the histograms once
      for(int i=0 ; i<ONE_DIM+TWO_DIM; i++)
	  {     
          theCanvas->cd(i+1);
// 	       totHistograms[(i*12)+k+(j*6)]->SetMaximum(8500);
// 	       totHistograms[(i*12)+k+(j*6)]->SetMinimum(-8500);
           Histograms[i]->Draw();
      }
      theCanvas->cd(0);
#else
	 theCanvas->cd();
        Histograms[_SIGNAL]->Draw();
#endif
      theCanvas->Update(); 
   }
  else
  {
    if(noSignal){}
    else if(!isSigOnly){
	  std::string Scanvas[4]={"General","Trap","Trig","Interp"};
	  for(int i=0; i<4 ; i++)
	  {
		 Double_t w=768;
		 Double_t h=500;
		ManyCanvas[i]=new TCanvas(Scanvas[i].c_str(),Scanvas[i].c_str(),w,h);
		ManyCanvas[i]->SetWindowSize(w +(w-ManyCanvas[i]->GetWw()),h+(h-ManyCanvas[i]->GetWh()));
        switch(i)
		{
			case 0:
				ManyCanvas[0]->Divide(2,2);
				HistoGen[0]=new TH1F("Signal0","Signal0",2048,0,2048);
				HistoGen[1]=new TH1F("Trap0","Trap0",2048,0,2048);
				HistoGen[2]=new TH1F("Curr0","Curr0",2048,0,2048);
				HistoGen[3]=new TH1F("Bipolar","Bipolar",2048,0,2048);
				for(int j=0; j<4 ; j++)
				 {
				   ManyCanvas[0]->cd(j+1);
				   HistoGen[j]->Draw();
				 }
				LThresh->Draw();
				break;
			case 1:
				ManyCanvas[1]->Divide(3,2);
				HistoTrap[0]=new TH1F("Signal1","Signal1",2048,0,2048);
				HistoTrap[1]=new TH1F("PZC","PZC",2048,0,2048);
				HistoTrap[2]=new TH1F("Fdiff","Fdiff",2048,0,2048);
				HistoTrap[3]=new TH1F("Facc","Facc",2048,0,2048);
				HistoTrap[4]=new TH1F("Sdiff","Sdiff",2048,0,2048);
				HistoTrap[5]=new TH1F("OutSig","OutSig",2048,0,2048);
				for(int j=0; j<6 ; j++)
				 {
				   ManyCanvas[1]->cd(j+1);
				   HistoTrap[j]->Draw();
				 }
				break;
			case 2:
				ManyCanvas[2]->Divide(2,2);
				HistoTrig[0]=new TH1F("Signal0","Signal0",2048,0,2048);
				HistoTrig[1]=new TH1F("BipOut","BipOut",2048,0,2048);
				HistoTrig[2]=new TH1F("BlHolded","BlHolded",2048,0,2048);
				HistoTrig[3]=new TH1F("BlSub","BlSub",2048,0,2048);
				for(int j=0; j<4 ; j++)
				 {
				   ManyCanvas[2]->cd(j+1);
				   HistoTrig[j]->Draw();
				   if(j==1) LThresh->Draw();
				 }
				break;
			case 3:
				ManyCanvas[3]->Divide(2,2);
				HistoInterp[0]=new TH1F("Signal0","Signal0",2048,0,2048);
				HistoInterp[1]=new TH1F("Coeffs","Coeffs",2048,0,2048);
				HistoInterp[2]=new TH1F("Curr0","Curr0",2048,0,2048);
				HistoInterp[3]=new TH1F("Energy","Energy",2048,0,2048);
				for(int j=0; j<4 ; j++)
				 {
				   ManyCanvas[3]->cd(j+1);
				   HistoInterp[j]->Draw();
				 }
				break;
			
		}	
	  }
	 for(int j=0;j<4;j++)
		 ManyCanvas[j]->Update();
    }else{
	 std::string Scanvas[4]={"General","Trap","Trig","Interp"};
	 Double_t w=768;
	 Double_t h=500;
	 ManyCanvas[0]=new TCanvas(Scanvas[0].c_str(),Scanvas[0].c_str(),w,h);
 	 ManyCanvas[0]->SetWindowSize(w +(w-ManyCanvas[0]->GetWw()),h+(h-ManyCanvas[0]->GetWh()));
	 for(int i=0;i<4;i++){
	 switch(i)
		{
			case 0:
				HistoGen[0]=new TH1F("Signal0","Signal0",2048,0,2048);
				HistoGen[0]->GetXaxis()->SetRangeUser(100,2000);
				HistoGen[1]=new TH1F("Trap0","Trap0",2048,0,2048);
				HistoGen[2]=new TH1F("Curr0","Curr0",2048,0,2048);
				HistoGen[3]=new TH1F("Bipolar","Bipolar",2048,0,2048);
			        HistoGen[0]->Draw();
				break;
			case 1:
				HistoTrap[0]=new TH1F("Signal1","Signal1",2048,0,2048);
				HistoTrap[1]=new TH1F("PZC","PZC",2048,0,2048);
				HistoTrap[2]=new TH1F("Fdiff","Fdiff",2048,0,2048);
				HistoTrap[3]=new TH1F("Facc","Facc",2048,0,2048);
				HistoTrap[4]=new TH1F("Sdiff","Sdiff",2048,0,2048);
				HistoTrap[5]=new TH1F("OutSig","OutSig",2048,0,2048);
				break;
			case 2:
				HistoTrig[0]=new TH1F("Signal0","Signal0",2048,0,2048);
				HistoTrig[1]=new TH1F("BipOut","BipOut",2048,0,2048);
				HistoTrig[2]=new TH1F("BlHolded","BlHolded",2048,0,2048);
				HistoTrig[3]=new TH1F("BlSub","BlSub",2048,0,2048);
				break;
			case 3:
				HistoInterp[0]=new TH1F("Signal0","Signal0",2048,0,2048);
				HistoInterp[1]=new TH1F("Coeffs","Coeffs",2048,0,2048);
				HistoInterp[2]=new TH1F("Curr0","Curr0",2048,0,2048);
				HistoInterp[3]=new TH1F("Energy","Energy",2048,0,2048);
				break;			
		}	
	  }
	 ManyCanvas[0]->Update();
    }
  }
  
#ifdef TRACEVSN
    if(isTraceVSN){
    Double_t w=768;
    Double_t h=500;
    for(int i=0;i<NSEG;i++){
      if(i%4==0){
	TString tit=TString::Format("VSNHIT_SEGS%d-%d",i,i+3);
	VSNCanvas[i/4]=new TCanvas(tit,tit,w,h);
	VSNCanvas[i/4]->SetWindowSize(w +(w-VSNCanvas[i/4]->GetWw()),h+(h-VSNCanvas[i/4]->GetWh()));
	VSNCanvas[i/4]->Divide(2,2);
      }
      int ic=(i-(i%4))/4;
      int ip=i%4;
      VSNCanvas[ic]->cd(ip+1);
      TString tit=TString::Format("VSNHIST_SEG%d",i);
      VSN_HISTO[i]=new TH2F(tit,tit,20,0.5,20.5,8,-0.5,7.5);
      VSN_HISTO[i]->SetStats(kFALSE);
      VSN_HISTO[i]->Draw("zcol");
    }
    }
#endif
   varp.par1=&zmq_sub ; varp.par2=fpga_settings;
   // create two threads for filling and displsaying telHistograms[i].
   if ((connecthistogramfill(&varp)) == 0)
      printf("successfully started thread to fill histogram..\n");  
   if ((connectdisplayupdate(NULL)) == 0)
      printf("successfully started thread to update the display..\n");
   rootapp->Run();

   return 0; 	// never reached
}

