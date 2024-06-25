#ifndef __MONITOR_EVENT
#define __MONITOR_EVENT



#include <cstdio>
#include <iostream>
#include <cstdint>
#include <sstream>
#include <vector>
#include <string>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <map>
#include "monitor_channel.h"


#define NCHANNEL_PER_EVENT 200



class monitor_event{
private:
    uint32_t event_number;
    size_t nchannels;
    monitor_channel channels[NCHANNEL_PER_EVENT];
    std::map<int32_t,monitor_channel*> chmap;

public:

    monitor_event();
    void prepare_event();
    void map_event();

    uint32_t get_event_number() const;

    size_t get_channel_count() const;
    void set_channel_count(size_t cc);

    bool test_channels(int32_t ch1) const;
    bool test_channels(int32_t ch1,int32_t ch2) const;
    bool test_channels(int32_t ch1,int32_t ch2,int32_t ch3) const;

    const monitor_channel* operator[](int32_t ch) const;
    monitor_channel* get_next_empty();
    void increment_channel();

//     void calibrate(std::map<int32_t,monitor_channel_calibrator*>* calimap);

};
#endif
