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
#include "gcu_file_sender.h"
#include <thread>
#include <mutex>


#define LIVEDATA_PORT 7777

//function to send all the files in a run
void send_run(zmq::socket_t *_sock,std::string data_folder,std::string run_name){
    gcu_file_sender gfp;
    gfp.process(data_folder.c_str(),run_name.c_str(),_sock);
}

int main(int argc,char** argv){

    if(argc<2){
      printf("USAGE: %s folder run\n\n",argv[0]);
      exit(-1);
    }

    std::string folder(argv[1]);
    std::string run(argv[2]);
    zmq::context_t _ctx;
    zmq::socket_t *_sock;

    _ctx=zmq::context_t();
    _sock=new zmq::socket_t(_ctx,zmq::socket_type::pub);
    char cinfo[200];
    sprintf(cinfo,"tcp://*:%d",LIVEDATA_PORT);
    _sock->bind(cinfo);
    sleep(1);

    while(true){
        send_run(_sock,folder,run);
        sleep(2);
    }
}
