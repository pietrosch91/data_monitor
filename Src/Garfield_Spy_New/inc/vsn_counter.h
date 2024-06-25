#ifndef __VSN_COUNTER
#define __VSN_COUNTER


#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <condition_variable>
#include <chrono>
#include <functional>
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
#define NSLICES 11


struct slice{
    std::map<uint16_t,double> slice;
    std::mutex slice_mut;
};

class vsn_counter{
private:
    slice slices[NSLICES];
    /*std::map<uint16_t,double> slices[NSLICES];
    std::mutex slices_mut[NSLICES];
    */
    uint32_t refresh_ms;
    uint32_t last_refresh;
    uint32_t current_slice;
    void check_slice();
public:
    void set_refresh(uint32_t millis);
    vsn_counter(uint32_t refresh_time=100);
    void add_hits(std::vector<uint16_t> vsns);
    std::map<uint16_t,double> combine();
};
#endif
