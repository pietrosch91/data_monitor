#include "monitor_event.h"

monitor_event::monitor_event(){
    event_number=0;
    nchannels=0;
    chmap=std::map<int32_t,monitor_channel *>();
}

void monitor_event::prepare_event(){
    event_number++;
    chmap.clear();
    nchannels=0;
    for(int i=0;i<NCHANNEL_PER_EVENT;i++) channels[i].reset();
}

void monitor_event::map_event(){
    for(int i=0;i<nchannels;i++){
        chmap[channels[i].get_channel()]=channels+i;
    }
}


uint32_t monitor_event::get_event_number() const{
    return event_number;
}

size_t monitor_event::get_channel_count() const{
    return nchannels;
}

void monitor_event::set_channel_count(size_t cc){
    nchannels=cc;
}


bool monitor_event::test_channels(int32_t ch1) const{
    return chmap.count(ch1)==1;
}

bool monitor_event::test_channels(int32_t ch1,int32_t ch2) const{
    return (chmap.count(ch1)*chmap.count(ch2))==1;
}

bool monitor_event::test_channels(int32_t ch1,int32_t ch2,int32_t ch3) const{
    return (chmap.count(ch1)*chmap.count(ch2)*chmap.count(ch3))==1;
}

const monitor_channel* monitor_event::operator[](int32_t ch) const{
    if(ch<0) return nullptr;
    try{
        monitor_channel* res=chmap.at(ch);
        return res;
    }catch(std::out_of_range &ex){
        return nullptr;
    }
}

monitor_channel* monitor_event::get_next_empty(){
    if(nchannels<NCHANNEL_PER_EVENT) return channels+nchannels;
    return nullptr;
}

void monitor_event::increment_channel(){
    if(nchannels<NCHANNEL_PER_EVENT) nchannels++;
}

/*

void monitor_event::calibrate(std::map<int32_t,monitor_channel_calibrator*>* calimap){
    if(calimap==nullptr) return;
    for(int i=0;i<nchannels;i++){
        int32_t chnum=channels[i].get_channel();
        try{
            monitor_channel_calibrator* mcc=calimap->at(chnum);
            channels[i].calibrate(mcc);
        }catch(std::out_of_range &e){}
    }
}*/
