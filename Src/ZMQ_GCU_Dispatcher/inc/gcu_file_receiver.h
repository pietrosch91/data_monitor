#ifndef __FILE_RECEIVER
#define __FILE_RECEIVER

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
#include "zmq.hpp"
#include <vector>
#include "gcu_file_sender.h"
#include "dbase.h"


class gcu_file_receiver{
private:
    DataBase runDB;
    void resetdb(); //OK
  
    zmq::message_t _msg;

public:
    DB_Entry* last_received_entry;
    std::string last_data="";
    char datatype=0;
    zmq::context_t ctx;
    zmq::socket_t *rsock;
    void init_livedata(char* host,uint16_t port); //OK
    void init_dispatcherdata(char* host,uint16_t port,std::string runlist); //OK
    void close();//OK

    char receive();
};


#endif





















