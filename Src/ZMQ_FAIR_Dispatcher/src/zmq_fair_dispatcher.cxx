#include "sys/types.h"
#include "sys/sysinfo.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h>
#include <linux/if_ether.h>
#include <net/if.h>
#include <netinet/in.h>
#include <errno.h>
#include <sys/file.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <assert.h>
#include <vector>

#include <iostream>
#include <fstream>

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h>
#include <linux/if_ether.h>
#include <net/if.h>
#include <netinet/in.h>
#include <errno.h>
#include <sys/file.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <assert.h>
#include "zmq.hpp"
#include <vector>
#include "garfield_file_sender.h"
#include <thread>
#include <mutex>


#define DISPATCHER_MAINPORT 7900
#define MAX_THREADS 99

bool port_used[MAX_THREADS];
std::mutex port_lock;

// #include "SimulaClasses.h"

// #define TITLE_SIZE 0x2000

//run management
std::vector<std::string> datadirs;
std::vector<int32_t> rundirs;
std::vector<int64_t> runs;

int64_t extract_run(std::string path){
    auto last=path.find_last_of('/');
    int64_t res= stoll(path.substr(last+1));
    return res;
}


void swap_runs(int i){
    int64_t t64=runs[i];
    int32_t t32=rundirs[i];
    runs[i]=runs[i+1];
    rundirs[i]=rundirs[i+1];
    runs[i+1]=t64;
    rundirs[i+1]=t32;
}

void sort_runs(){
    while(true){
        int nchanges=0;
        for(int i=0;i<runs.size()-1;i++){
            if(runs[i]>runs[i+1]){
                nchanges++;
                swap_runs(i);
            }
        }
        if(nchanges==0) break;
    }
}

void load_directory(std::string dir){
    datadirs.push_back(dir);
    int ndir=datadirs.size()-1;
    std::string command="find "+dir+" -maxdepth 1 -name \"[0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]\" 1>/tmp/zfd_rl.dat 2>/dev/null";
    system(command.c_str());
    std::ifstream iff("/tmp/zfd_rl.dat");
    if(!iff.is_open()) return;
    std::string nrun;
    while(getline(iff,nrun)){
        rundirs.push_back(ndir);
        runs.push_back(extract_run(nrun));
    }
    iff.close();
    system("rm /tmp/zfd_rl.dat");
}


void print_runs(){
    printf("Run\t Directory\n");
    for(int i=0;i<runs.size();i++){
        printf("%ld\t%s/%ld\n",runs[i],datadirs[rundirs[i]].c_str(),runs[i]);
    }
}

//function to send all the files in a run
void send_run(zmq::socket_t *_sock,int run_ind){
    garfield_file_sender gfp;
    char fname[100];
    sprintf(fname,"/tmp/%d_runfiles.list",getpid());
    char cmd[500];
    sprintf(cmd,"ls %s/%ld/*dat | grep %ld >%s",datadirs[rundirs[run_ind]].c_str(),runs[run_ind],runs[run_ind],fname);
    system(cmd);
    std::ifstream iff(fname);
    std::string ll;
    std::vector<std::string> runpaths;
    while(getline(iff,ll)){
        runpaths.push_back(ll);
    }
    iff.close();
    sprintf(cmd,"rm %s",fname);
    system(cmd);
    for(int i=0;i<runpaths.size();i++){
        gfp.process(runpaths[i].c_str(),_sock);
    }
}

//function to be incapsulated in a thread
void send_runs(int port,std::vector<int> indexes){
    zmq::context_t _ctx;
    zmq::socket_t *_sock;
    sleep(1);
    _ctx=zmq::context_t();
    _sock=new zmq::socket_t(_ctx,zmq::socket_type::pub);
    char cinfo[200];
    sprintf(cinfo,"tcp://*:%d",DISPATCHER_MAINPORT+1+port);
    _sock->bind(cinfo);
    for(int i=0;i<indexes.size();i++){
        send_run(_sock,indexes[i]);
    }
    _sock->close();
    //clear the variables
    std::lock_guard<std::mutex> lock(port_lock);
    port_used[port]=false;
    printf("Thread %d finished\n",DISPATCHER_MAINPORT+1+port);
}

int parserun(int64_t run){
    for(int i=0;i<runs.size();i++){
        if(runs[i]==run) return i;
    }
    return -1;
}

std::vector<int> parseruns(std::string list){
    std::vector<int> res;
    std::istringstream iss(list);
    while(!iss.eof()){
        int64_t temp;
        iss>>temp;
        if(temp==0) break;
        printf("read %ld\n",temp);
        int nr=parserun(temp);
        if(nr>=0) res.push_back(nr);
    }
    return res;
}


int main(int argc,char** argv){

    //test if already running
    char temp[2000];
    sprintf(temp,"ps axuw| grep zmq_fair_dispatcher | grep -v grep | grep -v %d | grep -v gdb >/dev/null", getpid());

    if(system(temp)==0){
      printf("\nERROR: zmq_fair_dispatcher is already running on this machine!\n\n");
    }

    if(argc<2){
      printf("USAGE: %s datadir1 datadir2 ...\n\n",argv[0]);
      exit(-1);
    }

    datadirs.clear();
    rundirs.clear();
    runs.clear();

    for(int i=1;i<argc;i++){
        std::string dd(argv[i]);
        load_directory(dd);
    }

    sort_runs();
    print_runs();

    zmq::context_t _ctx;
    zmq::socket_t *_sock;
    zmq::message_t _msg;

    _ctx=zmq::context_t();
    _sock=new zmq::socket_t(_ctx,zmq::socket_type::rep);
    char cinfo[200];
    sprintf(cinfo,"tcp://*:%d",DISPATCHER_MAINPORT);
    _sock->bind(cinfo);

    while(true){
        _sock->recv(&_msg);
        std::string ms((char*)_msg.data(),_msg.size());
        printf("Received %s\n",ms.c_str());
        if(ms.substr(0,4).compare("RUNS")==0){
            int i;
            {
                //find the first available port
                std::lock_guard<std::mutex> lock(port_lock);
                for(i=0;i<MAX_THREADS;i++){
                    if(!port_used[i]) break;
                }
                if(i>=MAX_THREADS){
                    char msgdata[10];
                    sprintf(msgdata,"%d",0);
                    zmq::message_t _rep(msgdata);
                    _sock->send(_rep);
                }
                port_used[i]=true;
            }
            int assigned_id=i;
            printf("Prima parser\n");
            std::vector<int>runlist=parseruns(ms.substr(4));
            printf("Dopo parser\n");
            std::thread sth(send_runs,i,runlist);
            sth.detach();
            char msgdata[10];
            sprintf(msgdata,"%d",i+1+DISPATCHER_MAINPORT);
            zmq::message_t _rep(msgdata);
            _sock->send(_rep);
        }
    }
/*

    //test
    std::vector<int>runlist;
    runlist.push_back(0);

//     std::thread sender(send_runs,7777,runlist);
//     sender.join();
    send_runs(7777,runlist);*/
}
