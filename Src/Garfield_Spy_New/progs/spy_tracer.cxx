/* SPY TRACER program
 * Maps the VSN contribution to plot the channel average counting rates.
 */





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

#include "detector.h"
#include "detector_set.h"
#include "vsn_counter.h"
#include "garfield_file_receiver.h"

#ifndef SPY_CONFIG_DIR
#warning SPY_CONFIG_DIR not set. Assuming ./
#define SPY_CONFIG_DIR "./"
#endif


vsn_counter rc;


detector_set dets;

/*

void add_vsn_count(uint16_t vsn){
    try{
        vsncounts.at(vsn)++;
    }catch(std::out_of_range &e){
        vsncounts[vsn]=1;
    }
}*/

//garf_event myev;
// std::condition_variable cv_;
// std::mutex ev_mutex;
// std::thread drawthread;
// std::thread zmqthread;

TThread *drawthread;
TThread *zmqthread;

zmq::context_t _ctx;
zmq::socket_t *_sock;
zmq::message_t FPGA_settings;

char host[200];
uint16_t port;

// TApplication rootapp;

void* process_vsns(void* var){
     while(true){
        std::map<uint16_t,double> hitmap=rc.combine();
        for (auto it = hitmap.begin(); it != hitmap.end(); ++it){
            dets.setValue(it->first,it->second);
        }
        dets.update();
        printf("Updating\n");

        usleep(500000);
    }
}


void* process_inbound(void* var){
     garfield_file_receiver my_receiver;
     my_receiver.init_livedata(host,port);
     while(true){
        if(my_receiver.receive()!=EVENT_TYPE) continue;
//         _sock->recv(&FPGA_settings);
        //Acquire lock
//         std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
        std::vector<uint16_t> ev_vsns=get_vsns(my_receiver.last_data);
        rc.add_hits(ev_vsns);
    }
}




int main(int argc,char **argv){
    sprintf(host,"localhost");
    port=7777;
    rc.set_refresh(100);

    TApplication *rootapp=new TApplication("GARF SPY GUI", &argc, argv);

    dets.loadDetector(std::string(SPY_CONFIG_DIR)+"/rco_si.dat");
    dets.loadDetector(std::string(SPY_CONFIG_DIR)+"/rco_csi.dat");
    dets.loadDetector(std::string(SPY_CONFIG_DIR)+"/rco_ic.dat");
    dets.loadDetector(std::string(SPY_CONFIG_DIR)+"/garf_csi.dat");
    dets.loadDetector(std::string(SPY_CONFIG_DIR)+"/oscar1.dat");
    dets.loadDetector(std::string(SPY_CONFIG_DIR)+"/oscar2.dat");



    zmqthread=new TThread("zmt",process_inbound,nullptr);
    zmqthread->Run();

    drawthread=new TThread("ddt",process_vsns,nullptr);
    drawthread->Run();



/*

    while(true){
        _sock->recv(&FPGA_settings);
        //Acquire lock
        std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
        std::vector<uint16_t> ev_vsns=get_vsns(std::move(ms));

        for(int i=0;i<ev_vsns.size();i++){
            add_vsn_count(ev_vsns[i]);
        }
        printf("dopo add_vsn_count\n");
        for (auto it = vsncounts.begin(); it != vsncounts.end(); ++it){
//             dets.setValue(it->first,it->second);
        }
        printf("dopo set_values\n");
//         dets.update();
    }*/

/*

    zmqthread=std::thread([] {
        while(true){
            _sock->recv(&FPGA_settings);
            //Acquire lock
            std::string ms((char*)FPGA_settings.data(),FPGA_settings.size());
            std::vector<uint16_t> ev_vsns=get_vsns(std::move(ms));
            {
                std::lock_guard<std::mutex> lock(vsnmutex);
                for(int i=0;i<ev_vsns.size();i++){
                    add_vsn_count(ev_vsns[i]);
                }
            }
        }
    });


//             rootapp->Run();
//     });

    while(true){
        {
            std::lock_guard<std::mutex> lock(vsnmutex);
            for (auto it = vsncounts.begin(); it != vsncounts.end(); ++it){
                dets.setValue(it->first,it->second);
            }
        }
        dets.update();
        printf("Updating\n");

        usleep(500000);
    }*/
    printf("calling apprun\n");
    rootapp->Run();
//     });

}











