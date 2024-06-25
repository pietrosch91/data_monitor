#ifndef p_FPGAPARSER
#define p_FPGAPARSER

#include  <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <cstdio>
#include <fstream>

using namespace std;

#ifndef FPGA_CONFIG_DIR
#define FPGA_CONFIG_DIR "./"
#warning NO FPGA_CONFIG_DIR set
#endif




class pFPGANetlistParser{
	private :
	static int ParseSubFile(char*inName,string instname,vector<string> *intsigs,vector<string> *outvars,vector<string> *blocks,vector<string> *deb,vector<int>* debnum,vector<string> *postproc,istringstream* sIn);
	public:
	static void ParseFile(char* inName);/*,char* outName);*/
	pFPGANetlistParser();
	~pFPGANetlistParser();	
};
#endif
