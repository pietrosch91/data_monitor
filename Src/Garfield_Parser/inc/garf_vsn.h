#ifndef __GARF_VSN
#define __GARF_VSN



#include <cstdio>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdint>
#include <string>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include "garf_algo.h"
#include <map>

class vsn_signal{
public:
    uint16_t vsn;
    uint32_t event;
    bool has_signal;
    garf_algo algo_signal;
    bool has_debug;
    garf_algo algo_debug;
    bool has_e_i;
    garf_algo algo_e_i;
};



class garf_vsn {
private:
    uint16_t vsn;
    uint16_t vsn_ev;
    bool plotted;
    std::map<uint8_t,garf_algo> algos;

public:
    garf_vsn();
    garf_vsn(std::istringstream &iss);
    uint16_t get_vsn() const;
    uint16_t get_vsn_ev() const;
    size_t get_nalgos() const;
    garf_algo operator[](uint8_t index) const;
    void print() const;
    bool is_plotted() const;
    void set_plotted();
    bool has_algo(uint8_t id);
    bool has_signal() const;
    bool has_fpga_debug() const;
    vsn_signal extract_signal(uint32_t evn) const;
};
#endif
