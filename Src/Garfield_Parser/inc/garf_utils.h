#ifndef __GARF_UTILS
#define __GARF_UTILS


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
extern uint8_t tdata[4];



uint16_t read_short(std::istringstream &iss);
std::vector<uint16_t> read_nshort(std::istringstream &iss,size_t n);
uint32_t read_int(std::istringstream &iss);
std::vector<uint16_t> get_vsns(std::string ll);

using option_t = std::vector<std::string>;
using options_t = std::map<std::string,option_t>;


options_t parse_option(int argc,char** argv);

bool test_option(options_t opts,std::string opt);


#endif
