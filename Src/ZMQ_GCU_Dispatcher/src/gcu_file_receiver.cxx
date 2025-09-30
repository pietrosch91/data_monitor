#include "gcu_file_receiver.h"
#include "gcu_file_sender.h"

void gcu_file_receiver::resetdb(){
    runDB.Reset();
}

void gcu_file_receiver::init_livedata(char* host,uint16_t port){
    char cinfo[200];
    sprintf(cinfo,"tcp://%s:%d",host,port);

    rsock=new zmq::socket_t(ctx,zmq::socket_type::sub);
    rsock->connect(cinfo);
    rsock->setsockopt(ZMQ_SUBSCRIBE, "", 0);
}

void gcu_file_receiver::init_dispatcherdata(char* host,uint16_t port,std::string runlist){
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

void gcu_file_receiver::close(){
    rsock->close();
    delete rsock;
}


char gcu_file_receiver::receive(){
    try{
        rsock->recv(&_msg);
    }catch(zmq::error_t &e){
        std::cout<<"ERRORRRRRRRR\n";
        return RCV_ERROR;
    }
    datatype=(char)(((char*)_msg.data())[0]);
    char* data=(char*)_msg.data()+1;
    switch (datatype) {
        case BOARD_TYPE:
            {
                DB_Entry tempb;
                tempb.SetFromDispatchString(data);
                //Find matching VSN in receiver DB
                int moboindex=-1;
                for(int i=0;i<runDB.GetEntries();i++){
                    if(runDB.Entries[i].VSN==tempb.VSN){
                        moboindex=i;
                        break;
                    }
                }
                //Update or add
                if(moboindex>=0){
                    runDB.Entries[moboindex].SetFromDispatchString(data);
                    last_received_entry=&(runDB.Entries[moboindex]);
                }
                else{
                    runDB.AddFromDispatchString(data);
                    last_received_entry=&(runDB.Entries[runDB.GetEntries()-1]);
                }                
            }
            break;
        case EVENT_TYPE:            
            last_data=std::string(data,_msg.size()-1);
            break;
        default :
            datatype=IGNORE;
            break;
    }
    //printf("Received message :\n");
    //for(int i=0;i<_msg.size()-1;i++) printf("%2.2x ",(uint8_t)data[i]);
    //printf("\n");
    return datatype;
}
