#include "garfield_file_receiver.h"
#include "garfield_file_sender.h"

void garfield_file_receiver::set_old(){
    is_old_daq=true;
}

void garfield_file_receiver::set_new(){
    is_old_daq=false;
}

void garfield_file_receiver::resetdb(){
    for(int i=0;i<dspbo_db.size();i++){
        if(dspbo_db[i]!=nullptr) delete dspbo_db[i];
    }
    dspbo_db.clear();
}

bool garfield_file_receiver::verify_db(std::string dbstr){
    if(!dbstr.compare(last_db)) db_changed=true;
    else db_changed=true;
    last_db=dbstr;
    return db_changed;
}

std::vector<dspbo_data*>* garfield_file_receiver::parse_dspbodata_dispatcher(){
    if(!verify_db(last_data)) return &dspbo_db;
    resetdb();
    size_t nbd=last_data.size()/sizeof(dspbo_data);
    for(int i=0;i<nbd;i++){
        dspbo_data* nd=new dspbo_data();;
        memcpy((void*)(nd),(const void*)(last_data.c_str()+i*sizeof(dspbo_data)),sizeof(dspbo_data));
        dspbo_db.push_back(nd);
    }
    return &dspbo_db;
}

std::vector<dspbo_data*>* garfield_file_receiver::parse_dspbodata_acq(){
    if(!verify_db(last_data)) return &dspbo_db;
    resetdb();
    unsigned short *dati=(unsigned short*)last_data.c_str();
    int ndati=last_data.size()/2;
    size_t nvsn=2*ndati/STRUCT_DATA;
    for(int i=0;i<nvsn;i++){
        dspbo_data *bd_settings=new dspbo_data();
        dati=bd_settings->ParseData(dati);
        dspbo_db.push_back(bd_settings);
    }
    return &dspbo_db;
}

std::vector<dspbo_data*>* garfield_file_receiver::parse_dspbodata_header(){
    if(!verify_db(last_data)) return &dspbo_db;
    resetdb();
    char* header_d=(char*)last_data.c_str();
    char* dbline;
    int nbytes_db;
    int nlines_db;
    //Leggo il numero di entry
    dbline=header_d;
    header_d+=DB_SIZE;
    sscanf(dbline,"%d",&nbytes_db);
    nlines_db=nbytes_db/DB_SIZE -1;

//     read(ftab,dbline,DB_SIZE);
//     bytesread+=DB_SIZE;
//     sscanf(dbline,"%d",&nbytes_db);
//     nlines_db=nbytes_db/DB_SIZE -1;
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
        dbline=header_d;
        header_d+=DB_SIZE;
//          read(ftab,dbline,DB_SIZE);
//          bytesread+=DB_SIZE;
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
             dbline=header_d;
             header_d+=DB_SIZE;
//              read(ftab,dbline,DB_SIZE);
//              bytesread+=DB_SIZE;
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
         dspbo_db.push_back(dsp);
//          getchar();
    }
//     sprintf(settings_name,"%d_FPGA_settings.bb",getpid());
//
//     FILE *datiFPGA=fopen(settings_name,"w");
//     for(int i=0;i<dspbo_db.size();i++){
//         fwrite(dspbo_db[i],sizeof(struct dspbo_data),1,datiFPGA);
//     }
// 	fclose(datiFPGA);
    return &dspbo_db;
}


void garfield_file_receiver::init_livedata(char* host,uint16_t port){
    char cinfo[200];
    sprintf(cinfo,"tcp://%s:%d",host,port);

    rsock=new zmq::socket_t(ctx,zmq::socket_type::sub);
    rsock->connect(cinfo);
    rsock->setsockopt(ZMQ_SUBSCRIBE, "", 0);
}

void garfield_file_receiver::init_dispatcherdata(char* host,uint16_t port,std::string runlist){
    char cinfo[200];
    sprintf(cinfo,"tcp://%s:%d",host,port);

    rsock=new zmq::socket_t(ctx,zmq::socket_type::req);
    rsock->connect(cinfo);

    std::string query="RUNS "+runlist;
//     sprintf(cdata,"RUNS 200224193321");
    _msg=zmq::message_t(query.c_str(),query.length());
    rsock->send(_msg);
    rsock->recv(&_msg);
    int actual_port;
    sscanf((char*)_msg.data(),"%d",&actual_port);

    printf("Connecting receiver to port %d\n",actual_port);

    rsock->close();
    delete rsock;
    init_livedata(host,(uint16_t)actual_port);
}

void garfield_file_receiver::close(){
    rsock->close();
    delete rsock;
}

std::vector<dspbo_data*>* garfield_file_receiver::parse_dspbodata(){
    switch(datatype){
        case DISPATCHER_PARAM:
            return parse_dspbodata_dispatcher();
        case ACQ_PARAM:
            return parse_dspbodata_acq();
        case HEADER_TYPE:
            return parse_dspbodata_header();
        default:
            return nullptr;
    }
}

bool garfield_file_receiver::hasDB(){
    return last_db.size()!=0;
}

bool garfield_file_receiver::DBChanged(){
    return db_changed;
}

char garfield_file_receiver::receive(){
    try{
        rsock->recv(&_msg);
    }catch(zmq::error_t &e){
        std::cout<<"ERRORRRRRRRR\n";
        return RCV_ERROR;
    }
    if(!is_old_daq){
        datatype=((char*)(_msg.data()))[0];
        last_data=std::string((char*)(_msg.data())+1,_msg.size()-1);
//         printf("Received message type %c\n",datatype);
    }
    else{
        char* data=(char*)_msg.data();
        if(!strncmp(data,"PARAMETERS",10)){
            last_data=std::string((char*)(_msg.data())+10+sizeof(uint16_t),_msg.size()-10-sizeof(uint16_t));
            datatype=ACQ_PARAM;
        }
        else{
            datatype=EVENT_TYPE;
            last_data=std::string((char*)(_msg.data()),_msg.size());
        }
    }
    printf("Received message type %c\n",datatype);
    return datatype;
}
