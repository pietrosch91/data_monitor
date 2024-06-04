#ifndef __MONITOR_PAGE
#define __MONITOR_PAGE




#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
#include "monitor_hfiller.h"

class monitor_page{
public:
    std::string title;
    uint16_t nx,ny;
    std::vector<monitor_hfiller *> linkedhistos;

    void print();
    monitor_page(std::string init);
};

#endif
