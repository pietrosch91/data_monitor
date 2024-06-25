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
#include "dspbo_board_parameters.h"

//MSG OPCODES
#define RCV_ERROR 0
#define IGNORE 'I'
#define DISPATCHER_PARAM 'D'
#define ACQ_PARAM 'A'
#define HEADER_TYPE 'H'
#define EVENT_TYPE 'E'
#define EOF_TYPE 'X'

#define MAX_EVSIZE_BYTES 2000001
#define MAX_EVSIZE 500000

struct raw_event{
    uint64_t event_size;
    char databuf[MAX_EVSIZE_BYTES];
    uint32_t *ev_buffer;
};

class garfield_file_sender{
    size_t hsize;
    char *runheader;
    char header_mode=DISPATCHER_PARAM;

    char settings_name[200];

    #define TITLE_SIZE 0x2000

    char title[TITLE_SIZE];

    #define DB_SIZE 200
    char dbline[DB_SIZE];
    int nbytes_db;
    int nlines_db;

    size_t bytesread;
    char msg_buffer[100000];
    int ev_count=0;

    // #define EV_DEBUG
    #define BANK_MEMORY_SIZE (uint64_t)(1024*1024) //10MB
    #define EVENT_SLEEP 1
    #define BANK_SLEEP 1

    uint64_t bank_size;
    uint64_t bank_nev;
    std::vector<raw_event> bank_mem;

    //opzione da dare in pasto al main
    int vsn_to_display=0;

    #define MAX_ALGS 18
//     const unsigned short algori[MAX_ALGS]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17};
    std::vector<dspbo_data*> fpga_data;

    void send_header(zmq::socket_t* _sock);
    void send_modules(zmq::socket_t* _sock);
    bool read_event(int ftab,zmq::socket_t* _sock);
//     bool read_bank(int ftab);
    void send_event(raw_event &ev,zmq::socket_t* _sock);

//     void send_bank(zmq::socket_t* _sock);
    int init_modules(int ftab);
    void read_header(int ftab);

public:
    void set_header_mode(char hm);
    void process(const char* fpath,zmq::socket_t* _sock);
};















#endif
