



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


// #include "garf_lib.h"

#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

#include <condition_variable>
#include <vector>

#include "garf_parser.h"
#include "monitor_manager.h"
#include "monitor_gui.h"
#include "monitor_options.h"

zmq::context_t _ctx;

TMutex locmutex;

//parsed data
char disp_host[200];
uint16_t disp_port;

char daq_host[200];
uint16_t daq_port;

uint16_t rate;
uint32_t slp_us;

bool use_monitor_data=false;
bool use_live_data=false;

std::string cfg_dir;


void process_inbound(int port,char* _host){
    sleep(2);
    char cinfo[200];
    sprintf(cinfo,"tcp://%s:%d",_host,port);

    zmq::socket_t *_sock;
    zmq::message_t _msg;

     _sock=new zmq::socket_t(_ctx,zmq::socket_type::sub);
    _sock->connect(cinfo);
    _sock->setsockopt(ZMQ_SUBSCRIBE, "", 0);

    monitor_event ev;

    while(true){
        try{
            _sock->recv(&_msg);
        }catch(zmq::error_t &e){
           std::cout<<"ERRORRRRRRRR\n";
           continue;
        }
        std::string ms((char*)_msg.data(),_msg.size());
        if(ms.substr(0,10).compare("PARAMETERS")==0) continue;
//         garf_parse_fast(ms,&ev);
        monitor_manager::addEvent(ms);
     }
}

std::thread thread_dispatcher;
std::thread thread_live;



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
        printf("--disp/-disp HOST : host running the zmq_fair_dispatcher (default localhost)\n");
        printf("--disp_port/-disp_port PORT : port for the connection to the dispatcher (default : 7900)\n");
        printf("--daq/-daq HOST : host running the acqui_fair, for live data (default localhost)\n");
        printf("--daq_port/-daq_port PORT : port for connection to live data stream (default 7777)\n");
        printf("--config/-config : path to the config directory (default \"\")\n");
//         printf("--live/-live : enable collecting live_data\n");
        printf("--help : print this message and exit\n");
        exit(1);
    }

    if(test_option(opts,"config")){
        cfg_dir=opts["config"][0];
    }
    else{
        cfg_dir="";
    }

    if(test_option(opts,"disp")){
        sprintf(disp_host,"%s",opts["disp"][0].c_str());
        use_monitor_data=true;
    }
    else{
        sprintf(disp_host,"localhost");
        use_monitor_data=false;
    }

    if(test_option(opts,"disp_port")){
        disp_port=stoi(opts["disp_port"][0]);
    }
    else{
        disp_port=7900;
    }

    if(test_option(opts,"daq")){
        sprintf(daq_host,"%s",opts["daq"][0].c_str());
        use_live_data=true;
    }
    else{
        sprintf(daq_host,"localhost");
        use_live_data=false;
    }

    if(test_option(opts,"daq_port")){
        daq_port=stoi(opts["daq_port"][0]);
    }
    else{
        daq_port=7777;
    }

    if(!(use_live_data || use_monitor_data)){
        printf("Error, no data source selected! -disp and/or -daq option must be set!\n");
        exit(1);
    }


//     if(test_option(opts,"vsn")){
//         option_t opt=opts["vsn"];
//         vsnmin=stoi(opt[0]);
//         if(opt.size()>1){
//             vsnmax=stoi(opt[1]);
//         }
//         else{
//             vsnmax=vsnmin;
//         }
//      }
//      else{
//          vsnmax=vsnmin=0;
//      }
//
//      if(vsnmax<vsnmin){
//          uint16_t tmp=vsnmin;
//          vsnmin=vsnmax;
//          vsnmax=tmp;
//      }
    if(cfg_dir.empty()){
        monitor_manager::addVariables(garf_vmap);
        monitor_manager::loadChannels("testvsn.dat");
        monitor_manager::loadHisto("testhisto.dat");
        monitor_manager::loadPages("testpages.dat");
    }
    else{
        monitor_manager::initialize(garf_vmap,cfg_dir.c_str());
    }

//Test new dispatcher
    if(use_monitor_data){
        char cinfo[200];
        sprintf(cinfo,"tcp://%s:%d",disp_host,disp_port);

        zmq::socket_t *_sock;
        zmq::message_t _msg;

        _sock=new zmq::socket_t(_ctx,zmq::socket_type::req);
        _sock->connect(cinfo);

        char cdata[200];
        sprintf(cdata,"RUNS 200224193321");
        _msg=zmq::message_t(cdata);
        _sock->send(_msg);
        _sock->recv(&_msg);
        int actual_port;

        sscanf((char*)_msg.data(),"%d",&actual_port);

        printf("Connecting receiver to port %d\n",actual_port);

        thread_dispatcher=std::thread(process_inbound,actual_port,disp_host);
        _sock->close();
    }
    if(use_live_data) thread_live=std::thread(process_inbound,daq_port,daq_host);

//OLD
//     _sock=new zmq::socket_t(_ctx,zmq::socket_type::sub);
//     _sock->connect(cinfo);
//     _sock->setsockopt(ZMQ_SUBSCRIBE, "", 0);

//     zth=std::thread(process_inbound);
//     for(int i=0;i<NFIFOS;i++){
//         dth[i]=std::thread(process_worker,i);
//     }


//     _sock->recv(&FPGA_settings);

//     TApplication *rootapp=new TApplication("GARF SPY GUI", &argc, argv);

    //gg=TGraph();
//     c=new TCanvas("c","c",800,600);
//     c->Divide(2,2);


    monitor_gui *gui=new monitor_gui( &locmutex);
    gui->UpdateInfo();
    gui->MapWindow();
//     getchar();

//     drawpage();
//     signal(SIGINT,increment);


//     zmqthread=new TThread("zmt",process_inbound,nullptr);
//     zmqthread->Run();

//    drawthread=new TThread("ddt",process_draw,nullptr);
//     drawthread->Run();
//

/*
    printf("calling apprun\n");
    rootapp->Run();*/
//     });

//     while(1){
//         sleep(1);
//     }
    monitor_manager::Run(garf_parse_fast);
    printf("Eccolo\n");
}






