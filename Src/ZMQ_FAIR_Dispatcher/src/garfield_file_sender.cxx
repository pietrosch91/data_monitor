#include "garfield_file_sender.h"

void garfield_file_sender::send_modules(zmq::socket_t* _sock){
    FILE *datiFPGA=fopen(settings_name,"r");
    struct stat buf;
    stat(settings_name,&buf);
    char name[]="SIMPARAMET";
    size_t nlen=strlen(name);

    msg_buffer[0]=DISPATCHER_PARAM;
//     strcpy(msg_buffer,name);
//     *((unsigned short *)(msg_buffer+nlen))=vsn_to_display;
    fread(msg_buffer+1,sizeof(char),buf.st_size,datiFPGA);
    size_t msg_len=1+buf.st_size*sizeof(char);
    zmq::message_t msg(msg_buffer,msg_len);
    _sock->send(msg,0);
    fclose(datiFPGA);
}


void garfield_file_sender::send_header(zmq::socket_t* _sock){
    msg_buffer[0]=HEADER_TYPE;
//     strcpy(msg_buffer,name);
//     *((unsigned short *)(msg_buffer+nlen))=vsn_to_display;
    memcpy(msg_buffer+1,runheader,hsize);
//     fread(msg_buffer+1,sizeof(char),buf.st_size,datiFPGA);
    size_t msg_len=1+hsize;
    zmq::message_t msg(msg_buffer,msg_len);
    _sock->send(msg,0);
}

bool garfield_file_sender::read_event(int ftab,zmq::socket_t* _sock){
//     printf("Reading event\n");
    raw_event ev;
    ev.event_size=0;
    ev.ev_buffer=(uint32_t*)(ev.databuf+1);
    bool overload=false;
    unsigned int val;
    //move on until start of event is found
    while(true){
        size_t nread=read(ftab,&val,sizeof(uint32_t));
        if(val==0x31000000) break;
        else if(nread==0) return false; //EOF reached
    }
    ev.ev_buffer[ev.event_size]=val;
    ev.event_size++;
    //         printf("Entro nel loop\n");
    while(true){
        size_t nread=read(ftab,&val,sizeof(uint32_t));
        bytesread+=nread;
        if(nread==0) return false; //EOF reached
        if(val==0xFFFFFFFF) break; //End of event
        if(!overload) ev.ev_buffer[ev.event_size]=val;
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
    bank_size+=(ev.event_size<<2);
    bank_nev++;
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
/*
bool garfield_file_sender::read_bank(int ftab){
    printf("Reading Bank\n");
    bank_size=0;
    bank_mem.clear();
    while(true){
        if(!read_event(ftab)){
            printf("Reached_eof\n");
            return false;
        }
        if(bank_size >= BANK_MEMORY_SIZE){
            printf("Preparing bank send\n");
            return true;
        }
    }
}*/

void garfield_file_sender::send_event(raw_event &ev,zmq::socket_t* _sock){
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

/*
void garfield_file_sender::send_bank(zmq::socket_t* _sock){
    printf("Sending memory bank with %d events\n",bank_mem.size());
    for(int i=0;i<bank_mem.size();i++){
        send_event(bank_mem[i],_sock);
    }
    usleep(BANK_SLEEP);
}*/

void garfield_file_sender::read_header(int ftab){
    if(runheader!=nullptr) delete[] runheader;
    read(ftab,dbline,DB_SIZE);
    bytesread+=DB_SIZE;
    sscanf(dbline,"%d",&nbytes_db);
    nlines_db=nbytes_db/DB_SIZE -1;
    runheader=new char[nbytes_db];
    memcpy(runheader,dbline,DB_SIZE);
    read(ftab,runheader+DB_SIZE,DB_SIZE*(nlines_db-1));
    hsize=nbytes_db;
}


int garfield_file_sender::init_modules(int ftab){
    for(int i=0;i<fpga_data.size();i++) delete fpga_data[i];
    fpga_data.clear();
    //Leggo il numero di entry
    read(ftab,dbline,DB_SIZE);
    bytesread+=DB_SIZE;
    sscanf(dbline,"%d",&nbytes_db);
    nlines_db=nbytes_db/DB_SIZE -1;
    char modname[8];
    char dtxt[100];
    char following_card[4];
    int n_algs;
    char *stringp[1],*this_str;
    const char delim[]=" \n";
    unsigned int p[32];
    int np;
    char  zero=0;
    char str_algs[200];
    //Leggo riga per riga
    for(int i=0;i<nlines_db;i++){
         read(ftab,dbline,DB_SIZE);
         bytesread+=DB_SIZE;
//          printf("LINE %d : %s\n",i,dbline);
         strncpy(modname,dbline,6);
//          printf("Found Module %s\n",modname);
         if(strcmp(modname,"F_DSPB")){
             continue;
         }
         dspbo_data *dsp=new dspbo_data();
         sscanf(dbline,"%s %hd %hd",dtxt,&dsp->netid,&dsp->vsn);
//          printf("VSN =%hd\n",dsp->vsn);
         dsp->group=170;
         //read cards
         for(int jcard=0;jcard<8;jcard++){
             read(ftab,dbline,DB_SIZE);
             bytesread+=DB_SIZE;
//              printf("JCARD %d : %s\n",jcard,dbline);
             i++;
             sscanf(dbline,"%s%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%x%d%d%d%d%d%[^\n]",following_card,&p[0],&p[1],&p[2],&p[3],&p[4],&p[5],&p[6],&p[7],&p[8],&p[9],&p[10],&p[11],&p[12],&p[13],&p[14],&p[15],&p[16],&p[17],&p[18],&p[19],&p[20],&p[21],&n_algs,str_algs);
             if(strcmp(following_card,"X")) break;

             dsp->dsp_par[jcard].range=p[0];
             dsp->dsp_par[jcard].gain=p[1];
             dsp->dsp_par[jcard].offset=p[2];
             dsp->dsp_par[jcard].pretrig_bl=p[3];
             dsp->dsp_par[jcard].FT_rt=p[4];
             dsp->dsp_par[jcard].FT_rt_ft=p[5];
             dsp->dsp_par[jcard].FT_thresh=p[6];
             dsp->dsp_par[jcard].FT_holdoff=p[7];
             dsp->dsp_par[jcard].FT_bldelay=p[8];
             dsp->dsp_par[jcard].FT_bllength=p[9];
             dsp->dsp_par[jcard].ST_rt=p[10];
             dsp->dsp_par[jcard].ST_rt_ft=p[11];
             dsp->dsp_par[jcard].ST_cut=p[12];
             dsp->dsp_par[jcard].ST_shift=p[13];
             dsp->dsp_par[jcard].ST_peaktime=p[14];
             dsp->dsp_par[jcard].ST_taupz=p[15];
             dsp->dsp_par[jcard].trig_selection=p[16];
             {
                dsp->dsp_par[jcard].slow_sh_thr_msw=((p[17]>>16)&0xFFFF);
                dsp->dsp_par[jcard].slow_sh_thr_lsw=(p[17]&0xFFFF);
             }
             dsp->dsp_par[jcard].bspline_shift=p[18];
             dsp->dsp_par[jcard].av_lsel=p[19];
             dsp->dsp_par[jcard].rec_type=p[20];
             dsp->dsp_par[jcard].interp_type=p[21];


             stringp[0]=str_algs;
             dsp->dsp_par[jcard].n_algs=n_algs;
             dsp->dsp_par[jcard].algs=new unsigned short[n_algs];
             np=0;
             while(stringp[0]){
                unsigned short na;
                int k,kok;
                this_str=&zero;
                while(!(*this_str)){
                    this_str=strsep(stringp,delim);
                    if (!stringp[0])break;
                }
                na=atoi(this_str);
//                 printf("algoritm=%d\n",na);
                for(k=0,kok=0;k<MAX_ALGS;k++){
                    if(na==k) kok=1;
                }
                if (kok){
                    dsp->dsp_par[jcard].algs[np++]=na;
                }
                else{
                    exit(-1);
                }
                if(!stringp[0]) break;
            }
            if(np != n_algs){
                exit(-1);
            }

#define SIGNAL_ALGORITHM 11
//              printf("old algoritm sequence:  ");
//              for (int kj=0;kj<n_algs;kj++){
//                 printf("%d ",dsp->dsp_par[jcard].algs[kj]);
//              }
//              printf("\n");



            //move signal algo to end
            for(int i=1;i<n_algs;i++){
                if(dsp->dsp_par[jcard].algs[i-1]==SIGNAL_ALGORITHM){
                    dsp->dsp_par[jcard].algs[i-1]=dsp->dsp_par[jcard].algs[i];
                    dsp->dsp_par[jcard].algs[1]=SIGNAL_ALGORITHM;
                }
            }
//             printf("new algoritm sequence:  ");
//              for (int kj=0;kj<n_algs;kj++){
//                 printf("%d ",dsp->dsp_par[jcard].algs[kj]);
//              }
//              printf("\n");
         }
         fpga_data.push_back(dsp);
//          getchar();
    }
    sprintf(settings_name,"%d_FPGA_settings.bb",getpid());

    FILE *datiFPGA=fopen(settings_name,"w");
    for(int i=0;i<fpga_data.size();i++){
        fwrite(fpga_data[i],sizeof(struct dspbo_data),1,datiFPGA);
    }
	fclose(datiFPGA);
    return 0;
}

void garfield_file_sender::set_header_mode(char hm){
    header_mode=hm;
    if(header_mode!=DISPATCHER_PARAM) header_mode=HEADER_TYPE;
}

void garfield_file_sender::process(const char* fpath,zmq::socket_t* _sock){
    int frun=open(fpath,O_RDONLY,0777);
    if(frun<0){
       printf("Run File not found\n");
       return;
    }
    read(frun,title,TITLE_SIZE);
    bytesread=TITLE_SIZE;
    printf("Run Title :\n%s\n",title);

    if(header_mode==DISPATCHER_PARAM){
        init_modules(frun);
        printf("Modules initialized\n");
        send_modules(_sock);
    }
    else{
        read_header(frun);
        printf("Header initialized\n");
        send_header(_sock);
    }
    printf("Sent header\n");
    bank_size=0;
    bank_nev=0;
    usleep(BANK_SLEEP);
//    printf("entring main loop\n");
    while(read_event(frun,_sock)){
        if(bank_size>=BANK_MEMORY_SIZE){
            printf("Sent Bank with %ld events\n",bank_nev);
            bank_size=0;
            bank_nev=0;
            usleep(BANK_SLEEP);
        }
    }
    printf("Reached EOF\n");
    close(frun);
}












