#ifndef _MONITOR_CONFIGURATION
#define _MONITOR_CONFIGURATION





#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
// #include "monitor_utils.h"
#include "monitor_page.h"
#include "monitor_hfiller.h"

#include "monitor_config.h"
#include "monitor_xml_utils.h"
#include "pugixml.hpp"

#define NMAX_STAT 20
#define HFILL 0
#define HFILL_SINGLE 1
#define HPARSE 2
#define HPARSE_CHANNEL 3
#define HMULTI 4

using varfiller_t = void (*)();
using calibrator_t = void (*)(monitor_channel_calibrator*);


struct monitor_ev_counter{
    uint32_t received;
    uint32_t processed_ok;
    uint32_t processed_bad;
};


class monitor_configuration{
public:
    static monitor_ev_counter events;


    static calibrator_t default_calib; //Pointer to the function used to reset the calibrators

    //Configuration management
    //categories
    static std::vector<monitor_category_info> available_categories;
    static std::map<std::string,monitor_category_info* > available_categories_map;

    //histograms
    static std::vector<monitor_histo_info> available_histograms;
    static std::map<std::string,monitor_histo_info*> available_histograms_map;

    //channels
    static std::vector<monitor_channel_info> available_channels;

    //variables
    static  std::map<std::string,monitor_variable_info*> available_variables;

//runtime data structure
    //categories
    static std::vector<monitor_category_info *> loaded_categories;

    //pages
    static std::vector<monitor_page*> loaded_pages;
    static std::map<std::string,uint32_t> loaded_pages_map;
    static uint32_t current_page;

    static std::map<std::string,std::map<std::string,uint32_t>> loaded_pages_tree;

    //histograms
    static std::vector<monitor_hfiller* > loaded_histos;
    static std::map<std::string,monitor_hfiller*> loaded_histos_map;

    //channels and calibrators
    static  std::map<std::string,int32_t> loaded_channels_map;
    static std::map<int32_t,monitor_channel_calibrator*> loaded_calibrators_map;

//Association maps
    static monitor_hfiller* stat_histos[NMAX_STAT];



//Configuration Loading
   static void addChannel(std::string ll);
   static void addChannelXML(pugi::xml_node &nd);
   static void loadChannelsXML(const char* fname);
   static void mapChannels();

   //The function to create the var map must be externally provided (format dependent)
   static void addVariable(std::string vname,uint16_t id);
   static void addVariables(varfiller_t fill_vmap,bool add=false);
   static void initVariableXML(pugi::xml_node &nd);
   static void initVariablesXML(const char* fname);


   static void addHisto(std::string ll);
   static void addHistoXML(pugi::xml_node &nd);
   static void loadHistosXML(const char* fname);
   static void mapHistos();

   static void addCategory(std::string ll);
   static void mapCategories();

   static void addPage(std::string category,std::string ll);
   static void addPageXML(std::string category,pugi::xml_node &nd);
   static void loadPagesXML(const char* fname,std::string category);

   static void register_stat_histo(std::string hname,uint16_t index);
   static void load_config(varfiller_t fill_vmap,calibrator_t def_cal,const char* base_cfg_folder);
   static void print_config();

//Runtime Data Structure Inizialization
   static void initialize_category(std::string catname);
   static void initialize_data_structure();

   static void print_implemented();

   //end configuration Loading

   static monitor_hfiller* getHistogram(std::string hname);



//    static void printAll();

   static int32_t parseChannel(std::string name);
   static uint16_t parseVariable(std::string name);
   static monitor_variable_info* getVariable(std::string name);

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
   static std::vector<monitor_category_info>* get_categories();

   static void printCatTree();

   static std::vector<monitor_category_info *>* get_implemented_cats();
   static std::map<std::string,std::map<std::string,uint32_t>>* get_cat_structure();

   static void reset_page(uint16_t page_id);
   static void reset_all();

   static monitor_channel_calibrator* get_channel_calibrator(int32_t ch);
   static monitor_var_calibrator* get_var_calibrator(int32_t ch, uint16_t var_id);

   static monitor_ev_counter get_event_count();
};



#endif
