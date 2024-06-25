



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


#include"garf_lib.h"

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

TGraph gg;
TCanvas *c;

zmq::context_t _ctx;
zmq::socket_t *_sock;
zmq::message_t FPGA_settings;


//parsed data
char host[200];
uint16_t port;
uint16_t rate;
uint32_t slp_us;
uint16_t vsnmin,vsnmax;

// TApplication rootapp;

void* process_draw(void* var){
     while(true){
        //get next signal from  the queue
        vsn_signal s=sigmem.get();
        char title[200];
        sprintf(title,"VSN %d Event %d\n",s.vsn,s.event);
        gg.SetTitle(title);
        gg.Set(s.algo_signal.get_size());
        for(int i=0;i<s.algo_signal.get_size();i++){
            gg.SetPoint(i,i,s.algo_signal[i]);
        }
        c->cd();
        gg.Draw("ALP");
        c->Update();
        usleep(slp_us);
    }
}


void* process_inbound(void* var){
    garfield_file_receiver my_receiver;
    my_receiver.init_livedata(host,port);
    while(true){
        if(my_receiver.receive()!=EVENT_TYPE) continue;
        /*_sock->recv(&FPGA_settings);
        std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
        if(ms.substr(0,10).compare("PARAMETERS")==0) continue;
        */
        myev.refresh(my_receiver.last_data);
        std::vector<uint16_t> sig_vsns=myev.get_signals_vsn(vsnmin,vsnmax);
        for(int i=0;i<sig_vsns.size();i++){
            sigmem.set(myev[sig_vsns[i]].extract_signal(myev.get_event_counter()));
        }
     }
}




int main(int argc,char **argv){
//     printf("argc=%d\n",argc);
    options_t opts=parse_option(argc-1,argv+1);




/*

    for (auto it = opts.begin(); it != opts.end(); ++it){
        printf("%s : ",it->first.c_str());
        for(int i=0;i<it->second.size();i++){
            printf("%s ",it->second[i].c_str());
        }
        printf("\n");
    }*/


    if(test_option(opts,"help")){
        printf("Optional arguments : \n");
        printf("--host/-host HOST : host of the dispatcher (default localhost)\n");
        printf("--vsn/-vsn VSN1 [VSN2] : VSN (or range) to be viewed (default : all VSNs)\n");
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
        vsnmin=stoi(opt[0]);
        if(opt.size()>1){
            vsnmax=stoi(opt[1]);
        }
        else{
            vsnmax=vsnmin;
        }
     }
     else{
         vsnmax=vsnmin=0;
     }

     if(vsnmax<vsnmin){
         uint16_t tmp=vsnmin;
         vsnmin=vsnmax;
         vsnmax=tmp;
     }
/*

    char cinfo[200];
    sprintf(cinfo,"tcp://%s:%d",host,port);


     _sock=new zmq::socket_t(_ctx,zmq::socket_type::sub);
    _sock->connect(cinfo);
    _sock->setsockopt(ZMQ_SUBSCRIBE, "", 0);*/
//     _sock->recv(&FPGA_settings);

    TApplication *rootapp=new TApplication("GARF SPY GUI", &argc, argv);

    gg=TGraph();
    c=new TCanvas("c","c",800,600);
    zmqthread=new TThread("zmt",process_inbound,nullptr);
    zmqthread->Run();

    drawthread=new TThread("ddt",process_draw,nullptr);
    drawthread->Run();



    printf("calling apprun\n");
    rootapp->Run();
//     });

}






