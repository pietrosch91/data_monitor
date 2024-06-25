#include "monitor_configuration.h"
#include "monitor_catselect.h"
#include <chrono>


using namespace pugi;

monitor_ev_counter monitor_configuration::events;

monitor_ev_counter monitor_configuration::get_event_count(){
    return events;
}

calibrator_t monitor_configuration::default_calib=0;
monitor_hfiller* monitor_configuration::stat_histos[NMAX_STAT];

std::vector<monitor_category_info> monitor_configuration::available_categories;
std::map<std::string,monitor_category_info* > monitor_configuration::available_categories_map;

std::vector<monitor_histo_info> monitor_configuration::available_histograms;
std::map<std::string,monitor_histo_info*> monitor_configuration::available_histograms_map;

std::vector<monitor_channel_info> monitor_configuration::available_channels;

std::map<std::string,monitor_variable_info*> monitor_configuration::available_variables;

std::vector<monitor_category_info *> monitor_configuration::loaded_categories;

std::vector<monitor_page*> monitor_configuration::loaded_pages;
std::map<std::string,uint32_t> monitor_configuration::loaded_pages_map;
uint32_t monitor_configuration::current_page;

std::map<std::string,std::map<std::string,uint32_t>> monitor_configuration::loaded_pages_tree;

std::vector<monitor_hfiller* > monitor_configuration::loaded_histos;
std::map<std::string,monitor_hfiller*> monitor_configuration::loaded_histos_map;

std::map<std::string,int32_t> monitor_configuration::loaded_channels_map;
std::map<int32_t,monitor_channel_calibrator*> monitor_configuration::loaded_calibrators_map;

void monitor_configuration::addChannel(std::string ll){
    monitor_channel_info ch(ll);
    if(!ch.valid()) return;
    available_channels.push_back(ch);
}

void monitor_configuration::addChannelXML(xml_node &nd){
     monitor_channel_info ch(nd);
     if(!ch.valid()) return;
      available_channels.push_back(ch);
}

void monitor_configuration::loadChannelsXML(const char* fname){
    xml_document db= load_and_parse(fname);
    if(!db) return;
    for (xml_node_iterator it = db.document_element().begin(); it != db.document_element().end();++it){
        addChannelXML(*it);
    }
}

void monitor_configuration::mapChannels(){
    loaded_channels_map.clear();
    for(int i=0;i<available_channels.size();i++){
        monitor_channel_info ch=available_channels[i];
        ch.fill_map(&loaded_channels_map);
        int32_t ch_id=ch.get_id();
        try{
            loaded_calibrators_map.at(ch_id);
        }catch(std::out_of_range &e){
            loaded_calibrators_map[ch_id]=new monitor_channel_calibrator();
            if(default_calib!=nullptr) default_calib(loaded_calibrators_map[ch_id]);
        }
    }
}


//The function to create the var map must be externally provided (format dependent)
void monitor_configuration::addVariable(std::string vname,uint16_t id){
    monitor_variable_info *vinfo=new monitor_variable_info();
    vinfo->name=vname;
    vinfo->index=id;
    available_variables[vname]=vinfo;
}

void monitor_configuration::addVariables(varfiller_t fill_vmap,bool add){
    if(!add) available_variables.clear();
    fill_vmap();
}

void monitor_configuration::initVariableXML(pugi::xml_node &nd){
    if(strcmp(nd.name(),"variable")) return;
    xml_attribute att=nd.attribute("name");
    if(!att) return;
    try{
        monitor_variable_info *mv=available_variables.at(std::string(att.value()));
        mv->load(nd);
    }catch(std::out_of_range &e){
        return;
    }
}

void monitor_configuration::initVariablesXML(const char* fname){
    xml_document db= load_and_parse(fname);
    if(!db) return;
    for (xml_node_iterator it = db.document_element().begin(); it != db.document_element().end();++it){
        initVariableXML(*it);
    }
}

void monitor_configuration::addHisto(std::string ll){
    monitor_histo_info infonow;
    if(!infonow.load(ll)) return;
    available_histograms.push_back(infonow);
}


void monitor_configuration::addHistoXML(pugi::xml_node &nd){
    monitor_histo_info infonow;
    if(!infonow.load(nd)) return;
    available_histograms.push_back(infonow);
}


void monitor_configuration::loadHistosXML(const char* fname){
    xml_document db= load_and_parse(fname);
    if(!db) return;
    for (xml_node_iterator it = db.document_element().begin(); it != db.document_element().end();++it){
        addHistoXML(*it);
    }
}

void monitor_configuration::mapHistos(){
    available_histograms_map.clear();
    for(int i=0;i<available_histograms.size();i++){
        monitor_histo_info* infonow=&(available_histograms[i]);
        try{
            available_histograms_map.at(infonow->h_name)=infonow;
            printf("Warning: Duplicate name found! Overwriting Histo assignment for %s\n",infonow->h_name.c_str());
        }catch(std::out_of_range &e){
            available_histograms_map[infonow->h_name]=infonow;
        }
    }
}

void monitor_configuration::addCategory(std::string ll){
    available_categories.push_back(monitor_category_info(ll));
//     pages_tree[ll]=std::map<std::string,uint32_t>();
}

void monitor_configuration::mapCategories(){
    available_categories_map.clear();
    for(int i=0;i<available_categories.size();i++){
        available_categories_map[available_categories[i].name]=&(available_categories[i]);
    }
}


void monitor_configuration::addPage(std::string category,std::string ll){
    monitor_category_info *c;
    try{
        c=available_categories_map.at(category);
    }catch(std::out_of_range &e){
        return;
    }
    c->add_page(ll);
}


void monitor_configuration::addPageXML(std::string category,pugi::xml_node &nd){
    monitor_category_info *c;
    try{
        c=available_categories_map.at(category);
    }catch(std::out_of_range &e){
        return;
    }
    c->add_page(nd);
}

void monitor_configuration::loadPagesXML(const char* fname,std::string category){
    xml_document db= load_and_parse(fname);
    if(!db) return;
    for (xml_node_iterator it = db.document_element().begin(); it != db.document_element().end();++it){
        addPageXML(category,*it);
    }
}

void monitor_configuration::register_stat_histo(std::string hname,uint16_t index){
    if(index>=NMAX_STAT) return;
    if(stat_histos[index]!=nullptr) return;
    stat_histos[index]=getHistogram(hname);
}

void monitor_configuration::load_config(varfiller_t fill_vmap,calibrator_t def_cal,const char* base_cfg_folder){
    for(int i=0;i<NMAX_STAT;i++) stat_histos[i]=nullptr;
    available_categories.clear();
    available_categories_map.clear();
    available_histograms.clear();
    available_histograms_map.clear();
    available_channels.clear();
    available_variables.clear();

    char fname[100];
    sprintf(fname,"/tmp/monitor_%d.tmp",getpid());
    std::string ll;
    char cmd[500];


    addVariables(fill_vmap);
    sprintf(cmd,"ls %s/Variables/*.xml > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fvar(fname);
    if(fvar.is_open()){
        while(getline(fvar,ll)){
            printf("Processing line %s\n",ll.c_str());
            initVariablesXML(ll.c_str());
        }
        fvar.close();
    }



    default_calib=def_cal;
    //Load the channels
    //channels_map.clear();
    sprintf(cmd,"ls %s/Channels/*.xml > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fchan(fname);
    if(fchan.is_open()){
        while(getline(fchan,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadChannelsXML(ll.c_str());
        }
        fchan.close();
    }
    mapChannels();

    //Load the Histo definitions
    //add special histo
    addHisto("1 histo_fill hist null null Time_[us] 1000 0 200");
    addHisto("1 histo_parse hist null null Time_[us]  1000 0 200");
    addHisto("1 histo_single_fill hist null null Time_[us] 1000 0 20");
    addHisto("1 histo_multiplicity hist null null Multiplicity 50 0 50");
    addHisto("1 histo_parse_channel hist null null Time_[us]  1000 0 20");
    sprintf(cmd,"ls %s/Histograms/*.xml > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fhisto(fname);
    if(fhisto.is_open()){
        while(getline(fhisto,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadHistosXML(ll.c_str());
        }
        fhisto.close();
    }
    mapHistos();
    register_stat_histo("histo_fill",HFILL);
    register_stat_histo("histo_parse",HPARSE);
    register_stat_histo("histo_single_fill",HFILL_SINGLE);
    register_stat_histo("histo_multiplicity",HMULTI);
    register_stat_histo("histo_parse_channel",HPARSE_CHANNEL);

    //load the categories
    addCategory("Statistics");
    sprintf(cmd,"ls %s/Categories/*.xml > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fcats(fname);
    if(fcats.is_open()){
        while(getline(fcats,ll)){
            ll=ll.substr(ll.rfind("/")+1);
            ll=ll.substr(0,ll.size()-4);
            printf("Processing line %s\n",ll.c_str());
            addCategory(ll);
//             the_categories.push_back(ll);
//             loadPages(ll.c_str(),true);
        }
        fcats.close();
    }
//     printf("Before MApCat\n");
    mapCategories();
//     printf("After MApCat\n");
    //load Pages
    addPage("Statistics","Statistics Statistics 2 2 Parse_Time:histo_parse Total_Fill_Time:histo_fill Channel_Parse_Time:histo_parse_channel Raw_Multiplicity:histo_multiplicity");
    for(int i=0;i<available_categories.size();i++){
        char catname[400];
        sprintf(catname,"%s/Categories/%s.xml",base_cfg_folder,available_categories[i].name.c_str());
        loadPagesXML(catname,available_categories[i].name);
    }

    print_config();
    sprintf(cmd,"rm %s",fname);
    system(cmd);
}

void monitor_configuration::print_config(){
    std::cout<<"CONFIG DUMP\n";
    std::cout<<"Variables:\n";
    for(auto it=available_variables.begin();it!=available_variables.end();++it){
        std::cout<<it->first<<" => ";
        it->second->print();
    }
    std::cout<<"Channels:\n";
    for(int i=0;i<available_channels.size();i++){
        available_channels[i].print();
    }
    std::cout<<"Histograms:\n";
    for(int i=0;i<available_histograms.size();i++){
        available_histograms[i].print();
    }
    std::cout<<"Categories:\n";
    for(int i=0;i<available_categories.size();i++){
        available_categories[i].print();
    }
}

void monitor_configuration::initialize_category(std::string catname){
    //recover the infos about the category
    monitor_category_info* cat;
    try{
        cat=available_categories_map.at(catname);
    }catch(std::out_of_range &e){
        return;
    }
    loaded_categories.push_back(cat);
    //Create the pages and page vector
    std::map<std::string,uint32_t>plist;
    for(int i=0;i<cat->pages.size();i++){
        monitor_page *np=new monitor_page(cat->pages[i]);
        int pid=loaded_pages.size();
        loaded_pages.push_back(np);
        loaded_pages_map[np->name]=pid;
        plist[np->name]=pid;
    }
    loaded_pages_tree[catname]=plist;
}

void monitor_configuration::initialize_data_structure(){
//     for(int i=0;i<available_categories.size();i++){
//         initialize_category(available_categories[i].name);
//     }
    monitor_catselect *Mcat=new monitor_catselect();
    print_implemented();
}

void monitor_configuration::print_implemented(){
    std::cout<<"IMPLEMENT DUMP\n";
    std::cout<<"Channel map:\n";
    for(auto it=loaded_channels_map.begin();it!=loaded_channels_map.end();++it){
        std::cout<<it->first<<" => "<<it->second<<"\n";
    }
    std::cout<<"Calibrators map:\n";
    for(auto it=loaded_calibrators_map.begin();it!=loaded_calibrators_map.end();++it){
        std::cout<<it->first<<" => "<<it->second<<"\n";
    }
    std::cout<<"Histos map:\n";
    for(auto it=loaded_histos_map.begin();it!=loaded_histos_map.end();++it){
        std::cout<<it->first<<" => "<<it->second<<"\n";
    }
    std::cout<<"Pages map:\n";
    for(auto it=loaded_pages_map.begin();it!=loaded_pages_map.end();++it){
        std::cout<<it->first<<" => "<<it->second<<"\n";
    }
    std::cout<<"Categories.\n";
    for(int i=0;i<loaded_categories.size();i++){
        loaded_categories[i]->print();
    }

    printCatTree();
}



monitor_hfiller* monitor_configuration::getHistogram(std::string hname){
    monitor_hfiller *res;
    try{
        res=loaded_histos_map.at(hname);
        printf("Histogram Found!\n");
        return res;
    }catch(std::out_of_range &e){
    }
    printf("Histogram not allocated yet! Trying allocation\n");
    try{
        monitor_histo_info* infonow=available_histograms_map.at(hname);
        printf("Allocating Histo\n");
        if(infonow->n_axis==1){
            printf("Sono in 1D %d\n",infonow->n_axis);
            infonow->print();
            res=new monitor_hfiller1d(*infonow);
        }
        else{
            printf("Sono in 2D %d\n",infonow->n_axis);
            infonow->print();
            res=new monitor_hfiller2d(*infonow);
        }
        loaded_histos.push_back(res);
        loaded_histos_map[hname]=res;
        printf("Histogram Created!\n");
        return res;
    }catch(std::out_of_range &e){
    }
    printf("Both Histo and initializer missing!\n");
    return nullptr;
}

int32_t monitor_configuration::parseChannel(std::string name){
    try{
        int32_t v=loaded_channels_map.at(name);
        return v;
    }catch(std::out_of_range &e){
        printf("Warning! Error parsing channel +%s+\n",name.c_str());
        return -1;
    }
}

uint16_t monitor_configuration::parseVariable(std::string name){
     try{
        monitor_variable_info *v=available_variables.at(name);
        return v->index;
    }catch(std::out_of_range &e){
        printf("Warning! Error parsing variable +%s+\n",name.c_str());
        return 0xFFFF;
    }
}

monitor_variable_info* monitor_configuration::getVariable(std::string name){
     try{
        monitor_variable_info *v=available_variables.at(name);
        return v;
     }catch(std::out_of_range &e){
         return nullptr;
     }
}

uint16_t monitor_configuration::get_selected_page_index(){
    return  current_page;
}

monitor_page* monitor_configuration::get_selected_page(){
    if(current_page<loaded_pages.size()){
        return loaded_pages[current_page];
    }
    return nullptr;
}

uint16_t monitor_configuration::next_page(){
    current_page=(current_page+1) % loaded_pages.size();
    return current_page;
}

uint16_t monitor_configuration::prev_page(){
    if(current_page==0) current_page=loaded_pages.size()-1;
    else current_page--;
    return current_page;
}

void monitor_configuration::select_page(std::string name){
    try{
        uint32_t np=loaded_pages_map.at(name);
        select_page(np);
    }catch(std::out_of_range &e){
    }
}

void monitor_configuration::select_page(uint32_t index){
    if(index<loaded_pages.size()){
        current_page=index;
    }
}

size_t monitor_configuration::get_page_count(){
    return loaded_pages.size();
}

std::string monitor_configuration::get_page_name(size_t ind){
    if(ind<loaded_pages.size()) return loaded_pages[ind]->name;
    return std::string("");
}

/*
void monitor_configuration::initialize(varfiller_t fill_vmap,calibrator_t def_cal,const char* base_cfg_folder){
#ifndef SKIP_MANAGER
    addVariables(fill_vmap);
    default_calib=def_cal;
    char fname[100];
    sprintf(fname,"/tmp/monitor_%d.tmp",getpid());
    std::string ll;
    char cmd[500];
    //Load the channel association map
    channels_map.clear();
    sprintf(cmd,"ls %s/Channels/*.chmap > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fchan(fname);
    if(fchan.is_open()){
        while(getline(fchan,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadChannels(ll.c_str());
        }
        fchan.close();
    }

    //Load the Histo definitions
    histo_info_map.clear();
    //add special histo
    addHisto("1 histo_fill hist null null Time_[us] 1000 0 200");
    addHisto("1 histo_parse hist null null Time_[us]  1000 0 200");
    addHisto("1 histo_single_fill hist null null Time_[us] 1000 0 20");
    addHisto("1 histo_multiplicity hist null null Multiplicity 50 0 50");
    addHisto("1 histo_parse_channel hist null null Time_[us]  1000 0 20");
    sprintf(cmd,"ls %s/Histograms/*.histo > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fhisto(fname);
    if(fhisto.is_open()){
        while(getline(fhisto,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadHisto(ll.c_str());
        }
        fhisto.close();
    }



    //new way
    sprintf(cmd,"ls %s/Categories/*.cat > %s",base_cfg_folder,fname);
    system(cmd);
    the_categories.clear();
    the_pages.clear();
    pages_tree.clear();
    the_actual_categories.clear();
    addCategory("Statistics");
    //add special page
    addPage("Statistics","Statistics Statistics 2 2 Parse_Time:histo_parse Total_Fill_Time:histo_fill Channel_Parse_Time:histo_parse_channel Raw_Multiplicity:histo_multiplicity");
    std::ifstream fcats(fname);
    if(fcats.is_open()){
        while(getline(fcats,ll)){
            printf("Processing line %s\n",ll.c_str());
            the_categories.push_back(ll);
//             loadPages(ll.c_str(),true);
        }
        fcats.close();
    }

    monitor_catselect *Mcat=new monitor_catselect();
    mapPages();

    printCatTree();
    stat_histos.clear();
    stat_histos.push_back(getHistogram("histo_parse"));
    stat_histos.push_back(getHistogram("histo_fill"));
    stat_histos.push_back(getHistogram("histo_single_fill"));
    stat_histos.push_back(getHistogram("histo_multiplicity"));
    stat_histos.push_back(getHistogram("histo_parse_channel"));

    sprintf(cmd,"rm %s",fname);
    system(cmd);
#endif
}

void monitor_configuration::initialize_XML(varfiller_t fill_vmap,calibrator_t def_cal,const char* base_cfg_folder){
#ifndef SKIP_MANAGER
    addVariables(fill_vmap);
    default_calib=def_cal;
    char fname[100];
    sprintf(fname,"/tmp/monitor_%d.tmp",getpid());
    std::string ll;
    char cmd[500];
    //Load the channel association map
    channels_map.clear();
    sprintf(cmd,"ls %s/Channels/*.xml > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fchan(fname);
    if(fchan.is_open()){
        while(getline(fchan,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadChannelsXML(ll.c_str());
        }
        fchan.close();
    }

    //Load the Histo definitions
    histo_info_map.clear();
    //add special histo
    addHisto("1 histo_fill hist null null Time_[us] 1000 0 200");
    addHisto("1 histo_parse hist null null Time_[us]  1000 0 200");
    addHisto("1 histo_single_fill hist null null Time_[us] 1000 0 20");
    addHisto("1 histo_multiplicity hist null null Multiplicity 50 0 50");
    addHisto("1 histo_parse_channel hist null null Time_[us]  1000 0 20");
    sprintf(cmd,"ls %s/Histograms/*.xml > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fhisto(fname);
    if(fhisto.is_open()){
        while(getline(fhisto,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadHistoXML(ll.c_str());
        }
        fhisto.close();
    }



    //new way
    sprintf(cmd,"ls %s/Categories/*.cat > %s",base_cfg_folder,fname);
    system(cmd);
    the_categories.clear();
    the_pages.clear();
    pages_tree.clear();
    the_actual_categories.clear();
    addCategory("Statistics");
    //add special page
    addPage("Statistics","Statistics Statistics 2 2 Parse_Time:histo_parse Total_Fill_Time:histo_fill Channel_Parse_Time:histo_parse_channel Raw_Multiplicity:histo_multiplicity");
    std::ifstream fcats(fname);
    if(fcats.is_open()){
        while(getline(fcats,ll)){
            printf("Processing line %s\n",ll.c_str());
            the_categories.push_back(ll);
//             loadPages(ll.c_str(),true);
        }
        fcats.close();
    }

    monitor_catselect *Mcat=new monitor_catselect();
    mapPages();

    printCatTree();
    stat_histos.clear();
    stat_histos.push_back(getHistogram("histo_parse"));
    stat_histos.push_back(getHistogram("histo_fill"));
    stat_histos.push_back(getHistogram("histo_single_fill"));
    stat_histos.push_back(getHistogram("histo_multiplicity"));
    stat_histos.push_back(getHistogram("histo_parse_channel"));


    sprintf(cmd,"rm %s",fname);
    system(cmd);
#endif
}
*/
std::vector<monitor_category_info>* monitor_configuration::get_categories(){
    return &available_categories;
}


#define printcat(x) printf("\t%s:\n",x->name.c_str());
#define printpage(x,y) printf("\t\t%s [%d]:\n",x.c_str(),y);
void monitor_configuration::printCatTree(){
    printf("ROOT:\n");
    for(int i=0;i<loaded_categories.size();i++){
        printcat(loaded_categories[i]);
        std::map<std::string,uint32_t> &pp=loaded_pages_tree[loaded_categories[i]->name];
        for(auto it=pp.begin();it!=pp.end();++it){
            printpage(it->first,it->second);
        }
    }
}

std::vector<monitor_category_info *>* monitor_configuration::get_implemented_cats(){
    return &loaded_categories;
}

// std::vector<std::string>* monitor_configuration::get_implemented_cats(){
//     return &the_actual_categories;
// }

std::map<std::string,std::map<std::string,uint32_t>>* monitor_configuration::get_cat_structure(){
    return &loaded_pages_tree;
}

void monitor_configuration::reset_page(uint16_t page_id){
   if(page_id>=loaded_pages.size()) return;
   monitor_page *cpg=loaded_pages[page_id];
   cpg->reset();
}

void monitor_configuration::reset_all(){
    for(int i=0;i<loaded_histos.size();i++){
        loaded_histos[i]->ResetHisto();
    }
}

monitor_var_calibrator* monitor_configuration::get_var_calibrator(int32_t ch, uint16_t var_id){
    try{
        monitor_channel_calibrator* cc=loaded_calibrators_map.at(ch);
        return &(cc->calibs[var_id]);
    }catch(std::out_of_range &e){
        return nullptr;
    }
}


monitor_channel_calibrator* monitor_configuration::get_channel_calibrator(int32_t ch){
    try{
        monitor_channel_calibrator* cc=loaded_calibrators_map.at(ch);
        return cc;
    }catch(std::out_of_range &e){
        return nullptr;
    }
}
