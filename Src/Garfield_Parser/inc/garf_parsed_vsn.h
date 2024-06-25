#ifndef __GARF_VSN_PARSED
#define __GARF_VSN_PARSED
#include "garf_algo.h"
#include "garf_vsn.h"
#include <cstring>


#define ID_DSP_SCALING 0
#define ID_DSP_BL 1
#define ID_DSP_RAWMAX 2
#define ID_DSP_SLOW 3
#define ID_DSP_FAST 4
#define ID_DSP_SLOWPSA 5
#define ID_DSP_MAX_POS 6
#define ID_DSP_TCFD 7
#define ID_DSP_TRISE 8
#define ID_FPGA_E 9
#define ID_FPGA_I 10


#define dsp_scaling parsed_data[0]
#define dsp_bl parsed_data[1]
#define dsp_rawmax parsed_data[2]
#define dsp_slow parsed_data[3]
#define dsp_fast parsed_data[4]
#define dsp_slowpsa parsed_data[5]
#define dsp_max_pos parsed_data[6]
#define dsp_tcfd parsed_data[7]
#define dsp_trise parsed_data[8]
#define fpga_e parsed_data[9]
#define fpga_i parsed_data[10]




class garf_parsed_vsn{
private:
    uint16_t vsn;
    uint16_t vsn_ev;

    double DO_CFD_INTERP(garf_algo &rawdata,size_t offset,double soglia);

    bool parse_algo(uint8_t algo_id,garf_vsn &raw);
    void reset();

public:
    bool vsn_ok;
    double parsed_data[10];

    void parse(std::istringstream &iss);
    garf_parsed_vsn();
    garf_parsed_vsn(std::istringstream &iss);

    uint16_t get_vsn() const;
    uint16_t get_vsn_ev() const;
};

uint8_t string2id(const char* str);
#endif
