#ifndef __MONITOR_UTILS
#define __MONITOR_UTILS



#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>


class monitor_axis_info{
public:
    std::string chan_name;
    int32_t chan_id;
    std::string var_name;
    uint16_t var_id;
    uint32_t bins;
    double min;
    double max;

    void print();
    void parse();

};

class monitor_histo_info{
public:
    uint16_t n_axis;
    std::string h_name;
    std::string def_opt;

    monitor_axis_info xAxis;
    monitor_axis_info yAxis;

    void print();
};



#endif
