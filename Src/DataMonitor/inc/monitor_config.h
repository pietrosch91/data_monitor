#ifndef _MONITOR_CONFIG_
#define _MONITOR_CONFIG_



#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
#include <cstring>

#include "monitor_calibrator.h"
#include "monitor_event.h"

#include "pugixml.hpp"

class monitor_variable_info{
public:
    std::string name;
    uint16_t index;
    std::string axis_title="";
    double min = 0;
    double max = 1000;
    double bins_1d = 100;
    double bins_2d = 100;

    void reset();

    bool load(const pugi::xml_node &nd);
    void print(std::ostream &os);
    void print();
};


class monitor_channel_info{
private:
    int32_t channel_id=-1;
    std::vector<std::string> aliases;
public:
    bool valid() const;
    bool load(std::string &ll);
    bool load(const pugi::xml_node &nd);
    monitor_channel_info();
    monitor_channel_info(std::string &ll);
    monitor_channel_info(const pugi::xml_node &nd);
    bool fill_map(std::map<std::string,int32_t>* map) const;
    void print(std::ostream &os);
    void print();
    int32_t get_id();
};

class monitor_axis_info{
public:
    std::string chan_name;
    int32_t chan_id;
    std::string var_name;
    std::string axis_title;
    uint16_t var_id;
    uint32_t bins;
    double min;
    double max;

    monitor_var_calibrator* calibrator;

    void print(std::ostream &os);
    void print();
    void parse();

    double calibrate(double V);
    double getCalibratedValue(monitor_event &ev);

    bool load(pugi::xml_node &nd,int n_axis=1);
};


class monitor_histo_info{
public:
    uint16_t n_axis;
    std::string h_name;
    std::string def_opt;

    monitor_axis_info xAxis;
    monitor_axis_info yAxis;

    void print(std::ostream &os);
    void print();
    double calibrateX(double V);
    double calibrateY(double V);

    double getCalibratedX(monitor_event &ev);
    double getCalibratedY(monitor_event &ev);

    bool load(std::string &ll);
    bool load(pugi::xml_node& nd);

};

class monitor_page_info{
public:
    std::string category;
    std::string name;
    std::string title;
    uint16_t nx,ny;
    std::vector<std::string> histo_names;
    std::vector<std::string> histo_titles;

    void print(std::ostream &os);
    void print();
    bool load(pugi::xml_node& nd,std::string cat);
    bool load(std::string &ll,std::string cat);
};

class monitor_category_info{
public:
    std::string name;
    std::vector<monitor_page_info> pages;

    void print(std::ostream &os);
    void print();
    monitor_category_info(std::string &ll);
    bool add_page(pugi::xml_node& nd);
    bool add_page(std::string  &ll);
};


int32_t parseChannel(std::string name,std::map<std::string,int32_t>*map);
uint16_t parseVariable(std::string name,std::map<std::string,monitor_variable_info*>*map);


#endif
