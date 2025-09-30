#include "gcu_file_sender.h"


bool gcu_file_sender::read_event(int ftab,zmq::socket_t* _sock){
//     printf("Reading event\n");
    raw_event ev;
    ev.event_size=0; //in parole da 32
    ev.ev_buffer=(uint32_t*)(ev.databuf+1); //buffer di comodo per leggere al volo i dati come uint32_t
    bool overload=false;
    

    //assume data is aligned to start of event
    while(true){
        //try to read four bytes
        size_t nread=read(ftab,ev.databuf+1+4*ev.event_size,4*sizeof(uint8_t));
        bytesread+=nread;
        if(nread<4) return false; //EOF reached
        if(ev.ev_buffer[ev.event_size]==0xFFFFFFFF) break; //End of event
        //if(!overload) ev.ev_buffer[ev.event_size]=val;
        ev.event_size++;
        if(ev.event_size==MAX_EVSIZE){
            overload=true;
            break;
        }
    }
    ev_count++;
#ifdef EV_DEBUG
    printf("ev: %d, size is %ld bytes\n",ev_count,4*ev.event_size);
    printf("Total read = %ld bytes\n",bytesread);
#endif
    if(overload){
#ifdef EV_DEBUG
        printf("Event is too big, skipping\n");
#endif
    }
    else{
        send_event(ev,_sock);
    //         bank_mem.push_back(ev);
    }
    return true;
}

void gcu_file_sender::send_event(raw_event &ev,zmq::socket_t* _sock){
//     printf("Sending event\n");
    if(ev.event_size==0) return;
#ifdef EV_DEBUG
    printf("Dumping event start\n");
    for(int i=0;i<100 && i<ev.event_size;i++){
        printf("%8.8x\n",ev.ev_buffer[i]);
    }
    if(ev.event_size>100){
        printf("Dumping event end\n");
        for(int i=0;i<100;i++){
            printf("%8.8x\n",ev.ev_buffer[ev.event_size-100+i]);
        }
    }
#endif
    ev.databuf[0]=EVENT_TYPE;
    zmq::message_t msg(ev.databuf,ev.event_size*sizeof(uint32_t)+1);
    _sock->send(msg,0);
    usleep (EVENT_SLEEP);
}

bool gcu_file_sender::process_file(int n,zmq::socket_t* _sock){
    if(n<1) return false;    
    char filename[1200];
    sprintf(filename,"%s/%s_%02d.dat",workingdir,runname,n);
    int fd=open(filename,O_RDONLY);
    if(fd<0) return false;
    while(read_event(fd,_sock));
    close(fd);
    return true;
}

void gcu_file_sender::read_header(){
    char dbfile[1200];
    sprintf(dbfile,"%s/run_header.xml",workingdir);
    runDB.LoadFromFolder(dbfile);    
}

void gcu_file_sender::send_header(zmq::socket_t* _sock){
//Send header initialization message
    msg_buffer[0]=HEADER_TYPE;
    size_t msg_len=1;
    zmq::message_t msg(msg_buffer,msg_len);
    _sock->send(msg,0);
//send board lines
    for(int i=0;i<runDB.GetEntries();i++){
        msg_buffer[0]=BOARD_TYPE;
        char* endline=runDB.Entries[i].DispatchBoardInfo(msg_buffer+1);
        size_t msg_len=endline-msg_buffer+1;
#ifdef EV_DEBUG
        printf("Sending : %s\n",msg_buffer);
#endif
        zmq::message_t msg(msg_buffer,msg_len);
        _sock->send(msg,0);
    }
}




void gcu_file_sender::process(const char* dir,const char* run,zmq::socket_t* _sock){
    sprintf(workingdir,"%s/%s",dir,run);
    strcpy(runname,run);
    read_header();
    send_header(_sock);
    int nsubrun=1;
    while(process_file(nsubrun,_sock)){
        nsubrun++;
    }
}












