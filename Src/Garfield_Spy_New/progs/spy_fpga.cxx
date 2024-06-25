
//Modalità simulazione FPGA
//Deve lavorare solo con VSN singola!!!!


#include <iostream>
#include <vector>
#include <string>
#include <stdio.h>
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
#include <TSystem.h>

#include "garf_lib.h"
#include "FPGASim.h"
#include "dspbo_board_parameters.h"

#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

#include <condition_variable>
#include <vector>

#include "fixed_lifo.h"
#include "garfield_file_receiver.h"

garf_event myev;

fixed_lifo<vsn_signal> sigmem(100);

//garf_event myev;
// std::condition_variable cv_;
// std::mutex ev_mutex;
// std::thread drawthread;
// std::thread zmqthread;

TThread *drawthread;
TThread *zmqthread;

//VARIABILI per la grafica
TCanvas *GenCanvas;
TCanvas *TrapCanvas;
TCanvas *TrigCanvas;
TCanvas *IntCanvas;
TH1F    HistoGen[4];
TH1F    HistoTrap[6];
TH1F    HistoTrig[4];
TH1F    HistoInterp[4];
TLine   LThresh;
#define _SIGNAL 0
#define _FPGA_E   1
#define _TRAP     1
#define _BIPOLAR  2
#define _CURRENT  3
#define _FPGA_I   2
#define _DSP_E    3
#define _FPGA_EVI 4
#define _E_DSPVFPGA 5


pDigitalSignal *sig_fpga;
pFPGASimulatorBis *fpgaSim;
Settings *TheSettings;
dspbo_param *fpga_settings;
dspbo_data bd_settings;
double efpga_gain;


// TGraph gg;
// TCanvas *c;


zmq::context_t _ctx;
zmq::socket_t *_sock;
zmq::message_t FPGA_settings;




//parsed data
char host[200];
uint16_t port;
uint16_t rate;
uint32_t slp_us;
uint16_t vsn_sel;

// TApplication rootapp;


//FPGA SIMULATION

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
     sym->SetParameterValue((Long64_t)(0),(char*)"BL_ENA");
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

void InitSimulation(){
    sig_fpga=new pDigitalSignal(2048,14,0);
    fpgaSim=new pFPGASimulatorBis((char*)"MAINSCHEMA.txt");
    TheSettings=new Settings(fpga_settings);
    LinkSimulation(fpgaSim,sig_fpga,TheSettings);
}

void CreateCanvasAndHistos(){
    std::string Scanvas[4]={"General","Trap","Trig","Interp"};
    LThresh=TLine(0,0,2048,0);

    for(int i=0; i<4 ; i++){
//         Double_t w=768;
// 		Double_t h=500;
//         ManyCanvas[i]=new TCanvas(Scanvas[i].c_str(),Scanvas[i].c_str(),w,h);
// 		ManyCanvas[i]->SetWindowSize(w +(w-ManyCanvas[i]->GetWw()),h+(h-ManyCanvas[i]->GetWh()));
        switch(i){
			case 0:
                GenCanvas= new TCanvas("General","General",800,600);
				GenCanvas->Divide(2,2);
				HistoGen[0]=TH1F("Signal0","Signal0",2048,0,2048);
				HistoGen[1]=TH1F("Trap0","Trap0",2048,0,2048);
				HistoGen[2]=TH1F("Curr0","Curr0",2048,0,2048);
				HistoGen[3]=TH1F("Bipolar","Bipolar",2048,0,2048);
				for(int j=0; j<4 ; j++){
                    GenCanvas->cd(j+1);
                    HistoGen[j].Draw();
                }
				LThresh.Draw();
				break;
			case 1:
                TrapCanvas=new TCanvas("Trap","Trap",800,600);
				TrapCanvas->Divide(3,2);
				HistoTrap[0]=TH1F("Signal1","Signal1",2048,0,2048);
				HistoTrap[1]=TH1F("PZC","PZC",2048,0,2048);
				HistoTrap[2]=TH1F("Fdiff","Fdiff",2048,0,2048);
				HistoTrap[3]=TH1F("Facc","Facc",2048,0,2048);
				HistoTrap[4]=TH1F("Sdiff","Sdiff",2048,0,2048);
				HistoTrap[5]=TH1F("OutSig","OutSig",2048,0,2048);
				for(int j=0; j<6 ; j++){
				   TrapCanvas->cd(j+1);
				   HistoTrap[j].Draw();
				 }
				break;
			case 2:
                TrigCanvas=new TCanvas("Trigger","Trigger",800,600);
				TrigCanvas->Divide(2,2);
				HistoTrig[0]=TH1F("Signal0","Signal0",2048,0,2048);
				HistoTrig[1]=TH1F("BipOut","BipOut",2048,0,2048);
				HistoTrig[2]=TH1F("BlHolded","BlHolded",2048,0,2048);
				HistoTrig[3]=TH1F("BlSub","BlSub",2048,0,2048);
				for(int j=0; j<4 ; j++){
				   TrigCanvas->cd(j+1);
				   HistoTrig[j].Draw();
				   if(j==1) LThresh.Draw();
				 }
				break;
			case 3:
                IntCanvas=new TCanvas("Interpolation","Interpolation",800,600);
                IntCanvas->Divide(2,2);
				HistoInterp[0]=TH1F("Signal0","Signal0",2048,0,2048);
				HistoInterp[1]=TH1F("Coeffs","Coeffs",2048,0,2048);
				HistoInterp[2]=TH1F("Curr0","Curr0",2048,0,2048);
				HistoInterp[3]=TH1F("Energy","Energy",2048,0,16000);
				for(int j=0; j<4 ; j++){
				   IntCanvas->cd(j+1);
				   HistoInterp[j].Draw();
                }
				break;
        }
    }
}
/*
bool load_fpga_settings_from_binary(std::string bdata,uint16_t vsn){

    size_t offset=10+sizeof(unsigned short);
    std::istringstream iss(bdata.substr(offset));


    uint16_t channel=vsn%10;
    uint16_t netid_to_search=(vsn-channel)/10;
    while(true){
        iss.read((char*)(&bd_settings),sizeof(dspbo_data));
        if(iss.eof()) return false;
        if(bd_settings.netid==netid_to_search){
            printf("FOUND PARAMETERS OMG\n");
            fpga_settings=bd_settings.GetChannelParam(channel);
            double strt= (double)fpga_settings->ST_rt;
            double exponent=15.+fpga_settings->ST_shift-fpga_settings->ST_cut;
            efpga_gain=pow(2.,exponent)*strt;
            return true;
        }
        else{
            printf("Found NETID %d\n",bd_settings.netid);
        }
    }
}*/
/*
bool load_fpga_settings_from_daq_binary(std::string bdata,uint16_t vsn){
//     size_t offset=10+sizeof(unsigned short);
//     std::istringstream iss(bdata.substr(offset));
//     std::string bdata_real=bdata.substr(offset);
    unsigned short *dati=(unsigned short*)bdata.c_str();
    int ndati=bdata.size()/2-6;
    dati+=6;
    FILE *ff=fopen("PARAMETERS.dump","w");
    for(int i=0;ndati;i++){
        fprintf(ff,"%2.2x ",dati[i]);
        if((i%20)==19) fprintf(ff,"\n");
    }
    fprintf(ff,"\n");
    size_t nvsn=2*ndati/STRUCT_DATA;
    uint16_t channel=vsn%10;
    uint16_t netid_to_search=(vsn-channel)/10;
    for(int i=0;i<nvsn;i++){
        fprintf(ff,"VSN_START : %2.2x %2.2x %2.2x\n",dati[0],dati[1],dati[2]);
        dati=bd_settings.ParseData(dati);
        printf("Received NETID %d\n",bd_settings.netid);
        fprintf(ff,"Received NETID %d\n",bd_settings.netid);
        if(bd_settings.netid==netid_to_search){
            printf("FOUND PARAMETERS OMG\n");
            fprintf(ff,"FOUND PARAMETERS OMG\n");
            fpga_settings=bd_settings.GetChannelParam(channel);
            double strt= (double)fpga_settings->ST_rt;
            double exponent=15.+fpga_settings->ST_shift-fpga_settings->ST_cut;
            efpga_gain=pow(2.,exponent)*strt;
            fclose(ff);
            return true;
        }
    }
    fclose(ff);
    return false;
}*/

void ProcessFPGASignals(vsn_signal input){
//     Settings *TheSettings=new Settings(fpga_settings);
//     pDigitalSignal *sig_fpga=new pDigitalSignal(2048,14,0);
//     pFPGASimulatorBis *fpgaSim=new pFPGASimulatorBis((char*)"MAINSCHEMA.txt");
    pDigitalSignal *fpga;
    char title[200];
    sprintf(title,"VSN %d Event %d\n",input.vsn,input.event);
    HistoGen[0].SetTitle(title);
	HistoTrap[0].SetTitle(title);
	HistoTrig[0].SetTitle(title);
	HistoInterp[0].SetTitle(title);
    for(int i=0;i<6;i++){
        if(i<4)HistoGen[i].Reset();
        HistoTrap[i].Reset();
        if(i<4)HistoTrig[i].Reset();
        if(i<3)HistoInterp[i].Reset();
    }
//     HistoTrap[4]->Reset();
//     HistoTrap[5]->Reset();
    //Riempio i Settings
    if(input.has_debug){
        printf("OMG! Found signal and DEBUG DATA\n");
        printf("Debug count= %d (expected 16)\n",input.algo_debug.get_size());
        for(int i=0;i<16;i++){
            printf("%4.4x ",input.algo_debug[i]);
        }
        printf("\n");
        TheSettings->SetDebugData(input.algo_debug.get_data());
    }
    else{
        TheSettings->SetDebugData();
    }
    uint16_t signal_offset=(uint16_t)input.algo_signal.get_offset();

    //preparo il segnale
    int nS=input.algo_signal.get_size();
    sig_fpga->SetN(nS);
    printf("Riempio i segnali\n");
    for(int i=0;i<nS;i++){
        uint16_t sample=input.algo_signal[i];
        HistoGen[0].SetBinContent(i+signal_offset,sample);
        HistoTrap[0].SetBinContent(i+signal_offset,sample);
        HistoTrig[0].SetBinContent(i+signal_offset,sample);
        HistoInterp[0].SetBinContent(i+signal_offset,sample);
        sig_fpga->SetAt(sample,i);
    }
    printf("Riempiti i segnali\n");
    sig_fpga->SaturateSignal();
    printf("Giro la simulazione\n");
    Long64_t pretrig_temp=TheSettings->PRET_LONG;
    TheSettings->PRET_LONG-=(Long64_t)signal_offset;
    fpgaSim->Process();
    TheSettings->PRET_LONG=pretrig_temp;
    double FT_thresh=(double)fpgaSim->GetInputPar((char*)"T_THS");
    LThresh.SetY1(FT_thresh);
    LThresh.SetY2(FT_thresh);
    LThresh.SetLineColor(kRed);

    //Preparo i plot
    fpga=fpgaSim->GetVisibleSignal((char*)"TRAP_OUT");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoGen[1].SetBinContent(j,(double)fpga->At(j));
 		HistoTrap[5].SetBinContent(j,(double)fpga->At(j));
    }
 	fpga=fpgaSim->GetVisibleSignal((char*)"trap:PZ_SIG_SHIFT");
	for(int j=0; j<fpga->GetN() ; j++){
        HistoTrap[1].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"trap:FIRST_DIFF");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoTrap[2].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"trap:INTERM_SIG");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoTrap[3].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"trap:SECOND_DIFF");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoTrap[4].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"trig:FS_OUT");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoTrig[1].SetBinContent(j,(double)fpga->At(j));
        HistoGen[3].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"trig:BL_OUT1");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoTrig[2].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"trig:COMP_SIG");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoTrig[3].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"BS_OUT");
    for(int j=0; j<fpga->GetN() ; j++){
        HistoGen[2].SetBinContent(j,(double)fpga->At(j));
        HistoInterp[2].SetBinContent(j,(double)fpga->At(j));
    }
    fpga=fpgaSim->GetVisibleSignal((char*)"spline:CSIG") ;
	for(int j=0; j<fpga->GetN() ; j++){
        HistoInterp[1].SetBinContent(j,(double)fpga->At(j));
    }
}

#define UPDATE_PAD(canv,id) canv->cd(id);gPad->Modified();gPad->Update();

void* process_draw(void* var){
    //creating the variables
    InitSimulation();
    while(true){
        //get next signal from  the queue
        vsn_signal s;// = sigmem.get();
        if(sigmem.get(slp_us,&s)){
            ProcessFPGASignals(s);

            //Non capisco ma funziona solo se aggiorno i singoli pad!!!
            for(int i=0;i<6;i++){
                if(i<4){
                    UPDATE_PAD(GenCanvas,i+1);
                    UPDATE_PAD(TrigCanvas,i+1);
                    UPDATE_PAD(IntCanvas,i+1);
                }
                UPDATE_PAD(TrapCanvas,i+1);
            }
            gSystem->ProcessEvents();

            usleep(slp_us);
        }
        else{ //If no signal is received, at least update the other histogram
            UPDATE_PAD(IntCanvas,4);
            gSystem->ProcessEvents();
        }
    }
}

bool process_params(){
    garfield_file_receiver my_receiver;
    my_receiver.init_livedata(host,port);
    uint16_t channel=vsn_sel%10;
    uint16_t netid_to_search=(vsn_sel-channel)/10;
    fpga_settings=nullptr;
    while(true){
        char tp=my_receiver.receive();
        if(tp==DISPATCHER_PARAM || tp==ACQ_PARAM || tp==HEADER_TYPE){
           std::vector<dspbo_data*>* db=my_receiver.parse_dspbodata();
           if(db==nullptr){
               my_receiver.close();
               return false;
           }
           for(int i=0;i<db->size();i++){
               dspbo_data* bd_settings=(*db)[i];
               if(bd_settings->netid==netid_to_search){
                    printf("FOUND PARAMETERS OMG\n");
                    fpga_settings=bd_settings->GetChannelParam(channel);
                    double strt= (double)fpga_settings->ST_rt;
                    double exponent=15.+fpga_settings->ST_shift-fpga_settings->ST_cut;
                    efpga_gain=pow(2.,exponent)*strt;
                    my_receiver.close();
                    return true;
                }
           }
           if(fpga_settings==nullptr){
               my_receiver.close();
               return false;
           }
        }
    }
}


void* process_inbound(void* var){
    garfield_file_receiver my_receiver;
    my_receiver.init_livedata(host,port);
    while(true){
         if(my_receiver.receive()!=EVENT_TYPE) continue;
         myev.refresh(my_receiver.last_data);
         if(!myev.test_vsn(vsn_sel)) continue;
         vsn_signal myvsn=myev[vsn_sel].extract_signal(myev.get_event_counter());
         //Se ci sono i dati aggiorno l'istogramma:)
         if(myvsn.has_e_i){
            uint32_t fpga_e_max=(uint32_t)(myvsn.algo_e_i[1])<<16 | (uint32_t)(myvsn.algo_e_i[0]);
			//HistoGen[3]->Fill(fpga_e_max,1.);
			HistoInterp[3].Fill(fpga_e_max/efpga_gain,1.);
         }
         if(myvsn.has_signal) sigmem.set(myvsn);
    }
}

// /*_sock->recv(&FPGA_settings);
//         std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
//         if(ms.substr(0,10).compare("PARAMETERS")==0) continue;
//         */
//         myev.refresh(my_receiver.last_data);
//         std::vector<uint16_t> sig_vsns=myev.get_signals_vsn(vsnmin,vsnmax);
//         for(int i=0;i<sig_vsns.size();i++){
//             sigmem.set(myev[sig_vsns[i]].extract_signal(myev.get_event_counter()));
//         }
//      }
//
//
//
//
//
//      while(true){
//         _sock->recv(&FPGA_settings);
//         std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
//         if(ms.substr(0,10).compare("PARAMETERS")==0) continue;
//         if(ms.substr(0,10).compare("SIMPARAMET")==0) continue;
//         myev.refresh(ms);
//         //testo se c'è la vsn richiesta
//         if(!myev.test_vsn(vsn_sel)) continue;
//         vsn_signal myvsn=myev[vsn_sel].extract_signal(myev.get_event_counter());
//         //Se ci sono i dati aggiorno l'istogramma:)
//         if(myvsn.has_e_i){
//             uint32_t fpga_e_max=(uint32_t)(myvsn.algo_e_i[1])<<16 | (uint32_t)(myvsn.algo_e_i[0]);
// 			//HistoGen[3]->Fill(fpga_e_max,1.);
// 			HistoInterp[3].Fill(fpga_e_max/efpga_gain,1.);
//         }
//         if(myvsn.has_signal) sigmem.set(myvsn);
//      }
// }




int main(int argc,char **argv){
    options_t opts=parse_option(argc-1,argv+1);

    if(test_option(opts,"help")){
        printf("Required arguments : \n");
        printf("--vsn/-vsn VSN1 : VSN to be viewed\n");
        printf("Optional arguments : \n");
        printf("--host/-host HOST : host of the dispatcher (default localhost)\n");
        printf("--rate/-rate RHZ : plot update rate in Hz (default : 10Hz)\n");
        printf("--port/-port PORT : port for the connection to the dispatcher (default : 7777)\n");
        printf("--help : print this message and exit\n");
        exit(1);
    }

    if(test_option(opts,"host")){
        sprintf(host,"%s",opts["host"][0].c_str());
    }
    else{
        sprintf(host,"localhost");
    }

    if(test_option(opts,"rate")){
        rate=stoi(opts["rate"][0]);
    }
    else{
        rate=10;
    }
    if(rate<=0) rate=1;
    slp_us=(uint32_t)(1.0e6/rate);
    printf("SLP %d\n",slp_us);

    if(test_option(opts,"port")){
        port=stoi(opts["port"][0]);
    }
    else{
        port=7777;
    }

    if(test_option(opts,"vsn")){
        option_t opt=opts["vsn"];
        vsn_sel=stoi(opt[0]);
        if(opt.size()>1){
            printf("Error! Single VSN ALlowed\n");
            exit(1);
        }
     }
     else{
         printf("Error! No VSN selected\n");
         exit(1);
     }
/*





    for (auto it = opts.begin(); it != opts.end(); ++it){
        printf("%s : ",it->first.c_str());
        for(int i=0;i<it->second.size();i++){
            printf("%s ",it->second[i].c_str());
        }
        printf("\n");
    }*/


    //recover parameters



    if(!process_params()) exit(1);
/*

    char cinfo[200];
    sprintf(cinfo,"tcp://%s:%d",host,port);


     _sock=new zmq::socket_t(_ctx,zmq::socket_type::sub);
    _sock->connect(cinfo);
    _sock->setsockopt(ZMQ_SUBSCRIBE, "", 0);
     _sock->recv(&FPGA_settings); //FONDAMENTALE
     std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
     char strt[11];
     strncpy(strt,ms.c_str(),10);

     printf("First Dispatch Received is %s\n",strt);
     //Vanno caricati i settings dal file :)
     if(ms.substr(0,10).compare("PARAMETERS")==0){
         if(!load_fpga_settings_from_daq_binary(ms,vsn_sel)){
            printf("Coudn't load FPGA parameters from ZMQ! Aborting\n");
            exit(1);
        }
     }
     else if(ms.substr(0,10).compare("SIMPARAMET")==0){
         if(!load_fpga_settings_from_binary(ms,vsn_sel)){
            printf("Coudn't load FPGA parameters from ZMQ! Aborting\n");
            exit(1);
        }
     }
     else{
        printf("Coudn't load FPGA parameters from ZMQ! Aborting\n");
        exit(1);
     }*/

    TApplication *rootapp=new TApplication("GARF SPY GUI", &argc, argv);

    CreateCanvasAndHistos();

    zmqthread=new TThread("zmt",process_inbound,nullptr);
    zmqthread->Run();

    drawthread=new TThread("ddt",process_draw,nullptr);
    drawthread->Run();

    printf("calling apprun\n");
    rootapp->Run();
//     });

}






