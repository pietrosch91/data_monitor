#ifndef __GARF_ALGO
#define __GARF_ALGO


#include <cstdio>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

#define ALG_DSP_MAX_LB     0
#define ALG_DSP_SCALING    1
#define ALG_DSP_SLOW_SHAPE 2   // no data
#define ALG_DSP_FAST_SHAPE 3   // no data
#define ALG_DSP_SLOW_MAX   4
#define ALG_DSP_FAST_MAX   5
#define ALG_DSP_LIN_CFD    6
#define ALG_DSP_INTA       7
#define ALG_DSP_INTB       8
#define ALG_DSP_TZERO_CUB  9
#define ALG_DSP_SYNC      10
#define ALG_ALL_SAMPLES   11
#define ALG_DSP_RISETIME  12
#define ALG_DSP_BIT_PAT   13
#define ALG_DSP_MICRO     14
#define ALG_DSP_SMOOTH_RT 15
#define ALG_DSP_TRAP_FILT 16
#define ALG_FPGA_E_I      17
#define ALG_FPGA_DEBUG    18

class garf_algo {
private:
    uint8_t algo_id;
    size_t size;
    size_t algo_offset;
    std::vector<uint16_t> dati;

public:
    garf_algo();
    garf_algo(uint32_t algo_header,size_t offset,std::istringstream& iss);
    uint8_t get_algo_id() const;
    size_t get_size() const;
    size_t get_offset() const;
    uint16_t operator[](int index) const;
    void print() const;
    std::vector<uint16_t> get_data() const;


};
#endif






