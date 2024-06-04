#ifndef __MONITOR_OPT
#define __MONITOR_OPT


#include <cstdio>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdint>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <map>


using option_t = std::vector<std::string>;
using options_t = std::map<std::string,option_t>;

options_t parse_option(int argc,char** argv);

bool test_option(options_t opts,std::string opt);


#endif
