#ifndef __MONITOR_MANAGER
#define __MONITOR_MANAGER



#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
#include "monitor_utils.h"
#include "monitor_event.h"
#include "monitor_channel.h"
#include "monitor_page.h"
#include "monitor_hfiller.h"
#include "monitor_fifo.h"

#include <TApplication.h>
#include <TCanvas.h>
#include <TAxis.h>
#include <TF1.h>
#include <TGraph.h>
#include <TGClient.h>
#include <TMath.h>
#include <TROOT.h>
#include <TH1F.h>
#include <TH2F.h>
#include <TStyle.h>
#include <TThread.h>
#include <TLine.h>
#include <TSystem.h>

#define N_PARALLEL 10
#define NSOGLIA_FULL 20
#define NSOGLIA_SPAWN 50

using varfiller_t = void (*)(std::map<std::string,uint16_t>* );
using parser_t = bool (*)(std::string ,monitor_event* );

class monitor_manager{
private:
    static bool running;
    static bool stopped;
//root classes
    static TApplication* monitor_app;

    static int id[N_PARALLEL];
    static int last_forced;
    static monitor_fifo<std::string> fifos[N_PARALLEL];
    static TThread *workers[N_PARALLEL];
    static int spawn_thread();
    static void printThreadState(int id);

    static std::vector<monitor_hfiller *> stat_histos;


//Parts used at runtime
    static parser_t parser; //Pointer to the function used to parse the events

    //fifo for storing temporary data
    static void* process_worker(void* arg); //function executed by worker threads

//Association maps
    //Channels : Name -> Id
    static  std::map<std::string,int32_t> channels_map;
    //Variables : Name -> Id
    static  std::map<std::string,uint16_t> variable_map;
    //Histograms : Name/Title -> Infos
    static std::map<std::string,monitor_histo_info> histo_info_map;

    static std::vector<std::string> the_categories;

    //Pages : Name -> Index
    static std::vector<monitor_page*> the_pages;
    static std::map<std::string,uint32_t> page_map;
    static uint32_t current_page;

    static std::vector<std::string> the_actual_categories;
    static std::map<std::string,std::map<std::string,uint32_t>> pages_tree;

    //Fillers : Name -> Pointer
    static std::vector<monitor_hfiller* > the_histos;
    static std::map<std::string,monitor_hfiller*> histo_map;

    static double parse(std::string *data,monitor_event* ev);

    static std::mutex event_mut;

public:
   static void addChannel(std::string ll);
   static void loadChannels(const char* fname,bool add=false);

   //The function to create the var map must be externally provided (format dependent)
   static void addVariables(varfiller_t fill_vmap,bool add=false);

   static void addHisto(std::string ll);
   static void loadHisto(const char* fname,bool add=false);

   static void addCategory(std::string ll);
   static void addPage(std::string category,std::string ll);
   static void loadPages(const char* fname,bool add=false);
   static void mapPages();

   static monitor_hfiller* getHistogram(std::string hname);

   static void printAll();

   static int32_t parseChannel(std::string name);
   static uint16_t parseVariable(std::string name);

//runtime requirement
   static void Run(parser_t _pp);
   static void Stop();


   static void addEvent(std::string event);

   static void initialize(varfiller_t fill_vmap,const char* base_cfg_folder);

//page management
   static monitor_page* get_selected_page();
   static uint16_t get_selected_page_index();
   static uint16_t next_page();
   static uint16_t prev_page();
   static void select_page(std::string name);
   static void select_page(uint32_t index);
   static size_t get_page_count();
   static std::string get_page_name(size_t ind);

//categories management
   static std::vector<std::string>* get_categories();

   static void printCatTree();

   static std::vector<std::string>* get_implemented_cats();
   static std::map<std::string,std::map<std::string,uint32_t>>* get_cat_structure();


};



#endif











