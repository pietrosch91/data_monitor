#include "monitor_channel.h"

monitor_channel::monitor_channel(){
    channel_id=-1;
    ndata=0;
}

void monitor_channel::reset(){
    channel_id=-1;
    ndata=0;
}

void monitor_channel::set_channel(int32_t _id){
    channel_id=_id;
}

int32_t monitor_channel::get_channel() const{
    return channel_id;
}

bool monitor_channel::push_data(double v){
    if(ndata==NDATA_PER_CHANNEL) return false;
    parsed_data[ndata++]=v;
    return true;
}

double monitor_channel::operator[](uint16_t ind) const{
    if(channel_id<0) return 0;
    if(ind>=ndata) return 0;
    return parsed_data[ind];
}

double monitor_channel::get(uint16_t ind) const{
    if(channel_id<0) return 0;
    if(ind>=ndata) return 0;
    return parsed_data[ind];
}
/*
void monitor_channel::calibrate(monitor_channel_calibrator* mycal){
    for(int i=0;i<ndata;i++){
        mycal->calibs[i].calibrate(parsed_data[i]);
    }
}*/
