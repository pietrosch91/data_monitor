#ifndef __MONITOR_MANAGER
#define __MONITOR_MANAGER



#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
// #include "monitor_utils.h"
#include "monitor_event.h"
#include "monitor_channel.h"
#include "monitor_page.h"
#include "monitor_hfiller.h"
#include "monitor_fifo.h"
#include "monitor_configuration.h"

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
#include "monitor_config.h"
#include "monitor_xml_utils.h"
#include "monitor_manager.h"
#include "monitor_catselect.h"
// #include "monitor_fileparser.h"
#include <chrono>


#include "pugixml.hpp"

#define N_PARALLEL 10
#define NSOGLIA_FULL 20
#define NSOGLIA_SPAWN 50



using namespace pugi;

template <typename T>
using parser_t = bool (*)(T* ,monitor_event* );

struct thread_arg{
    int ID;
    void* manager;
};

template <typename T> class monitor_manager{
private:
    //Statistics

    std::mutex evcount_mut;

    //Status variables
    bool running=false;
    bool stopped=false;

    //Thread syncronization
    std::condition_variable cv_running;

    //root classes
    TApplication* monitor_app=new TApplication("monitor",0,nullptr);
    //Workers management
    thread_arg id[N_PARALLEL];
    int last_forced=0;
    monitor_fifo<T> fifos[N_PARALLEL];
    TThread *workers[N_PARALLEL];

    int spawn_thread(){
        int id_nth=-1;
        for(int i=0;i<N_PARALLEL;i++){
            printThreadState(i);
            if(workers[i]==nullptr){
                id_nth=i;
                fifos[i].clear();
                break;
            }
            if(workers[i]->GetState()==TThread::kCanceledState){
                id_nth=i;
                workers[i]->Join();
                delete workers[i];
                fifos[i].clear();
                break;
            }
        }
        if(id_nth<0) return -1;
        char thn[50];
        sprintf(thn,"worker_%d",id_nth+1);
        workers[id_nth]=new TThread(thn,process_worker,(void*)(&id[id_nth]));
        workers[id_nth]->Run();
        usleep(5000);
        return id_nth;
    }

    void printThreadState(int id){
        if(workers[id]==nullptr){
            printf("Worker %d : NULL\n",id);
            return;
        }
        auto var=workers[id]->GetState();
        printf("Worker %d : ",id);
        switch(var){
            case TThread::kInvalidState:
                printf("kInvalid\n");
                break;
            case TThread::kNewState:
                printf("kNew\n");
                break;
            case TThread::kRunningState:
                printf("kRunning\n");
                break;
            case TThread::kTerminatedState:
                printf("kTerminated\n");
                break;
            case TThread::kFinishedState:
                printf("kFinished\n");
                break;
            case TThread::kCancelingState:
                printf("kCanceling\n");
                break;
            case TThread::kCanceledState:
                printf("kCanceled\n");
                break;
            case TThread::kDeletingState:
                printf("kDeleting\n");
                break;
            default:
                printf("ERROR!!!!!\n");
        }
    }


    //Parts used at runtime
    parser_t<T> parser; //Pointer to the function used to parse the events

    static void* process_worker(void* arg){ //function executed by worker threads
        thread_arg *my_arg=(thread_arg*)arg;
        int Thread_ID=my_arg->ID;
        monitor_manager<T>* mngr=(monitor_manager<T>*)my_arg->manager;
        monitor_fifo<T> *my_fifo=&(mngr->fifos[Thread_ID]);
        int nEvent=0;
        printf("Launched worker %d\n",Thread_ID);
        monitor_event my_event;
        T ms;
        while(!mngr->stopped){
            if(!my_fifo->get(10,&ms)){
                printf("Worker %d timeout\n",Thread_ID);
                if(Thread_ID==0) continue; //thread 0 must be indestructible
                printf("Worker %d exiting due to inactivity\n",Thread_ID);
                return nullptr;
            }
            double tparse=mngr->parse(&ms,&my_event);
            if(tparse>=0){
                monitor_configuration::stat_histos[HMULTI]->Fill(my_event.get_channel_count());
                nEvent++;
                int nFill=0;
                const auto t0=std::chrono::steady_clock::now();
                for(int i=0;i<monitor_configuration::loaded_histos.size();i++){
                    nFill+=monitor_configuration::loaded_histos[i]->Fill(my_event);
                }
                const auto t1=std::chrono::steady_clock::now();
                const std::chrono::duration<double> diff = t1 - t0;
                double tfill=diff.count();
                //             printf("Worker %d Event %d : Parsing(%lfs) Filling(%lfs)\n",Thread_ID,nEvent,tparse,tfill);
                {
                    std::lock_guard<std::mutex> lock(mngr->evcount_mut);
                    monitor_configuration::events.processed_ok++;
                }
                monitor_configuration::stat_histos[HPARSE]->Fill(tparse*1e6);
                monitor_configuration::stat_histos[HPARSE_CHANNEL]->Fill(tparse*1e6/(double)my_event.get_channel_count());
                monitor_configuration::stat_histos[HFILL]->Fill(tfill*1e6);
                monitor_configuration::stat_histos[HFILL_SINGLE]->Fill(tfill*1e6/(double)nFill);
            }
            else{
                std::lock_guard<std::mutex> lock(mngr->evcount_mut);
                monitor_configuration::events.processed_bad++;
            }
        }
        printf("Worker %d exited correctly\n",Thread_ID);
        return nullptr;
    }

    double parse(T *data,monitor_event* ev){
        if(!data) return -1;
        const auto t0=std::chrono::steady_clock::now();
        if(!parser(data,ev)){
            return -1;
        }
        const auto t1=std::chrono::steady_clock::now();
        const std::chrono::duration<double> diff = t1 - t0;
        return diff.count();
    }

    std::mutex event_mut;

public:

    //runtime requirement
    void Run(parser_t<T> _pp){
        for(int i=0;i<N_PARALLEL;i++){
            id[i].ID=i;
            id[i].manager=(void*)this;
        }
        parser=_pp;
        stopped=false;
        spawn_thread(); //Thread 0
        spawn_thread(); //Thread 0
        spawn_thread(); //Thread 0
        cv_running.notify_all();
        monitor_app->Run();
    }

    void Stop(){
        stopped=true;
        for(int i=0;i<N_PARALLEL;i++){
            if(workers[i]){
                workers[i]->Join();
                delete workers[i];
            }
        }
        monitor_app->Terminate();
    }

    void addEvent(T event){
        std::lock_guard<std::mutex> lock(event_mut); //Avoids criticalities in dual acq mode
        //first attempt: try loading in any of the alive Threads
        for(int i=0;i<N_PARALLEL;i++){
            //test if thread is existing
            if(workers[i]==nullptr) continue;
            if(fifos[i].set(&event,NSOGLIA_FULL)){
                {
                    std::lock_guard<std::mutex> lock(evcount_mut);
                    monitor_configuration::events.received++;
                }
                return;
            }
        }
        //second attempt :: try overloading the first thread
        if(workers[0]!=nullptr){
            if(fifos[0].set(&event,NSOGLIA_SPAWN)){
                {
                    std::lock_guard<std::mutex> lock(evcount_mut);
                    monitor_configuration::events.received++;
                }
                return;
            }
        }
        int nth=spawn_thread();
        if(nth>=0) fifos[nth].set(&event);
        else{ //tutti i thread sono pieni
            last_forced++;
            fifos[last_forced].set(&event);
            {
                std::lock_guard<std::mutex> lock(evcount_mut);
                monitor_configuration::events.received++;
            }
        }
    }

   void wait_running(){
        printf("Waiting for monitor to start\n");
        std::mutex _m;
        std::unique_lock<std::mutex> lock(_m);
        cv_running.wait(lock);
        printf("Monitor has started\n");
    }


};



#endif











