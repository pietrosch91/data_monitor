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
#include "dspbo_board_parameters.h"
#include "garfield_file_sender.h"


class garfield_file_receiver{
private:
    std::vector<dspbo_data*> dspbo_db;
    bool verify_db(std::string dbstr);
    std::vector<dspbo_data*>* parse_dspbodata_dispatcher();
    std::vector<dspbo_data*>* parse_dspbodata_acq();
    std::vector<dspbo_data*>* parse_dspbodata_header();

    bool is_old_daq;
    void resetdb();

    std::string last_db="";
    bool db_changed=false;
    zmq::message_t _msg;

public:
    std::string last_data="";
    char datatype=0;
    zmq::context_t ctx;
    zmq::socket_t *rsock;

    void set_old();
    void set_new();
    void init_livedata(char* host,uint16_t port);
    void init_dispatcherdata(char* host,uint16_t port,std::string runlist);
    void close();

    std::vector<dspbo_data*>* parse_dspbodata();

    bool hasDB();
    bool DBChanged();

    char receive();
};


#endif





















