#ifndef __FILE_PARSER
#define __FILE_PARSER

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
//#include "dspbo_board_parameters.h"

#include "dbase.h"

//MSG OPCODES
#define RCV_ERROR 0
#define IGNORE 'I'
#define DISPATCHER_PARAM 'D'
#define ACQ_PARAM 'A'
#define HEADER_TYPE 'H'
#define BOARD_TYPE 'B'
#define EVENT_TYPE 'E'
#define EOF_TYPE 'X'

#define MAX_EVSIZE_BYTES 2000001
#define MAX_EVSIZE 500000

#define EVENT_SLEEP 1000
//#define EV_DEBUG
struct raw_event{
    uint64_t event_size;
    char databuf[MAX_EVSIZE_BYTES];
    uint32_t *ev_buffer;
};

class gcu_file_sender{
    char workingdir[1000]="."; 
    char runname[50];    
    int nrunfiles;
    
    //Header: it is the DATABASE for now
    DataBase runDB;

    size_t bytesread;
    char msg_buffer[100000];
    int ev_count=0;

    //opzione da dare in pasto al main
    int vsn_to_display=0;

    #define MAX_ALGS 18

    
    
    bool read_event(int ftab,zmq::socket_t* _sock);
    void send_event(raw_event &ev,zmq::socket_t* _sock);

    void read_header();
    void send_header(zmq::socket_t* _sock);

    bool process_file(int n,zmq::socket_t* _sock);

public:
    void process(const char* dir,const char* run,zmq::socket_t* _sock);
};















#endif
