#ifndef __GARF_EVENT_PARSED
#define __GARF_EVENT_PARSED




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
#include "garf_parsed_vsn.h"
#include <map>



class garf_parsed_event {
private:
    uint32_t tot_event;
    uint8_t n_event;
    std::map<uint16_t,garf_parsed_vsn> vsns;

public:
    garf_parsed_event();


    garf_parsed_event(std::string ll);
    void refresh(std::string ll);

//     void print() const;

    uint8_t get_event_number() const;
    uint32_t get_event_counter() const;
    size_t get_vsn_count() const;

    bool test_vsn(uint16_t vsn1) const;
    bool test_vsn(uint16_t vsn1,uint16_t vsn2) const;
    garf_parsed_vsn operator[](uint16_t index) const;
};





#endif
