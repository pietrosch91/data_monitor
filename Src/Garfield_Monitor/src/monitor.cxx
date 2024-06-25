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
#include "monitor_configuration.h"
#include "monitor_manager.h"
#include "monitor_gui.h"
#include "monitor_options.h"
#include "garfield_file_receiver.h"



#ifndef GMON_CONFIG_DIR
#warning GMON_CONFIG_DIR not set. Assuming ./
#define GMON_CONFIG_DIR "./"
#endif


// #include "monitor_fileparser.h"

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

#define RECEIVER_DISPATCH 0
#define RECEIVER_LIVE_SIM 1
#define RECEIVER_OLD_ACQ 2


monitor_manager<std::string> my_monitor;


void process_inbound(int recv_mode,int port,char* _host,std::string runlist){
    bool par_rec=false;
    my_monitor.wait_running();
    garfield_file_receiver my_receiver;

    switch(recv_mode){
        case RECEIVER_DISPATCH:
            my_receiver.set_new();
            my_receiver.init_dispatcherdata(_host,port,std::string(runlist));
            break;
        case RECEIVER_LIVE_SIM:
            my_receiver.set_new();
            my_receiver.init_livedata(_host,port);
            break;
        case RECEIVER_OLD_ACQ:
            my_receiver.set_old();
            my_receiver.init_livedata(_host,port);
            break;
        default:
            exit(1);
    }

    while(true){
        char tp=my_receiver.receive();
        if(tp==EVENT_TYPE){
            my_monitor.addEvent(my_receiver.last_data);
        }
        else if(tp==DISPATCHER_PARAM || tp==ACQ_PARAM || tp==HEADER_TYPE){
           std::vector<dspbo_data*>* db=my_receiver.parse_dspbodata();
           load_fpga_settings (db);
        }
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
        cfg_dir=std::string(GMON_CONFIG_DIR)+opts["config"][0];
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



//     monitor_manager::test_ch("chtest.xml");
    if(cfg_dir.empty()){
        exit(1);
//         monitor_manager::addVariables(garf_vmap);
//         monitor_manager::loadChannels("testvsn.dat");
//         monitor_manager::loadHisto("testhisto.dat");
//         monitor_manager::loadPages("testpages.dat");
    }
    else{
        monitor_configuration::load_config(garf_vmap,reset_calibrator,cfg_dir.c_str());
//         getchar();
        monitor_configuration::initialize_data_structure();
    }



//Test new dispatcher
    if(use_monitor_data){
    }/*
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
    }*/
    if(use_live_data) thread_live=std::thread(process_inbound,RECEIVER_LIVE_SIM,daq_port,daq_host,"");



    monitor_gui *gui=new monitor_gui( &locmutex);
    gui->UpdateInfo();
    gui->MapWindow();

//     std::vector<std::string> test;
//     parse_file("test1.dat",&test);
//     parse_file("test2.dat",&test);
//     for(int i=0;i<test.size();i++) printf("%d : %s\n",i,test[i].c_str());




    my_monitor.Run(garf_parse_fast);
    printf("Eccolo\n");
}






