#ifndef __GARF_EVENT
#define __GARF_EVENT




#include <cstdio>
#include <iostream>
#include <cstdint>
#include <sstream>
#include <vector>
#include <string>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include "garf_algo.h"
#include "garf_vsn.h"
#include <map>



class garf_event {
private:
    uint32_t tot_event;
    uint8_t n_event;
    std::map<uint16_t,garf_vsn> vsns;

public:
    garf_event();


    garf_event(std::string ll);
    void refresh(std::string ll);

    void print() const;

    uint8_t get_event_number() const;
    uint32_t get_event_counter() const;
    size_t get_vsn_count() const;

    bool test_vsn(uint16_t vsn) const;
    garf_vsn operator[](uint16_t index) const;

    uint16_t get_next_unplotted();

    std::vector<uint16_t> get_signals_vsn(uint16_t vsnmin,uint16_t vsnmax,bool fpga_only=false);


};





#endif
