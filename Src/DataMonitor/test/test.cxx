#include "monitor_manager.h"


void garf_vmap(std::map<std::string,uint16_t>* vmap){
    (*vmap)[std::string("dsp_scaling")]=0;
    (*vmap)[std::string("dsp_bl")]=1;
    (*vmap)[std::string("dsp_rawmax")]=2;
    (*vmap)[std::string("dsp_slow")]=3;
    (*vmap)[std::string("dsp_fast")]=4;
    (*vmap)[std::string("dsp_slowpsa")]=5;
    (*vmap)[std::string("dsp_max_pos")]=6;
    (*vmap)[std::string("dsp_tcfd")]=7;
    (*vmap)[std::string("dsp_trise")]=8;
    (*vmap)[std::string("fpga_e")]=9;
    (*vmap)[std::string("fpga_i")]=10;
}

int main (int argc,char** argv){
    monitor_manager::addVariables(garf_vmap);
    monitor_manager::loadChannels("testvsn.dat");
    monitor_manager::loadHisto("testhisto.dat");
    monitor_manager::loadPages("testpages.dat");
    monitor_manager::printAll();
    return 0;
}
