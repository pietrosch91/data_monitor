#include "monitor_config.h"
#include "monitor_configuration.h"

using namespace pugi;

void monitor_variable_info::reset(){
    axis_title="";
    min = 0;
    max = 1000;
    bins_1d = 100;
    bins_2d = 100;
}

bool monitor_variable_info::load(const pugi::xml_node &nd){
    reset();
    xml_attribute att;

    //axis label
    att=nd.attribute("axisTitle");
    if(att) axis_title=std::string(att.value());

    att=nd.attribute("bins_1d");
    if(att){
        try{
            bins_1d=std::stoi(att.value());
        }catch(std::invalid_argument &e){
        }
    }

    att=nd.attribute("bins_2d");
    if(att){
        try{
            bins_2d=std::stoi(att.value());
        }catch(std::invalid_argument &e){
        }
    }

    att=nd.attribute("min");
    if(att){
        try{
            min=std::stod(att.value());
        }catch(std::invalid_argument &e){
        }
    }

    att=nd.attribute("max");
    if(att){
        try{
            max=std::stod(att.value());
        }catch(std::invalid_argument &e){
        }
    }
    return true;
}

void monitor_variable_info::print(std::ostream &os){
    os<<name<<"["<<index<<"] : "<< axis_title<<" "<<min<<" "<<max<<" "<<bins_1d<<" "<<bins_2d<<std::endl;
}

void monitor_variable_info::print(){
    print(std::cout);
}






bool monitor_channel_info::valid() const{
    return channel_id>=0;
}

monitor_channel_info::monitor_channel_info(){
    channel_id=-1;
}

bool monitor_channel_info::load(std::string &ll){
    channel_id=-1;
    aliases.clear();
    if(ll.empty()) return false;
    if(ll[0]=='#') return false;
    if(ll[0]==' ') return false;
    char temp[300];
    std::istringstream iss(ll);
    iss>>channel_id>>temp;
    aliases.push_back(std::string(temp));
    return true;
}

bool monitor_channel_info::load(const pugi::xml_node &nd){
    aliases.clear();
//     printf("parsing node ");
//     nd.print(std::cout);
    if(strcmp(nd.name(),"channel")){
        channel_id=-1;
        return false;
    }
    xml_attribute att=nd.attribute("id");
    if(!att){
        channel_id=-1;
        return false;
    }
    try{
        channel_id=stoi(std::string(att.value()));
    }catch(std::invalid_argument &e){
        channel_id=-1;
        return false;
    }
    for(xml_node_iterator it = nd.begin(); it != nd.end();++it){
        if(!strcmp(it->name(),"alias")){
            aliases.push_back(std::string(it->text().get()));
        }
    }
    if(aliases.size()==0){
        channel_id=-1;
        return false;
    }
    return true;
}

monitor_channel_info::monitor_channel_info(const pugi::xml_node &nd){
    load(nd);
}

monitor_channel_info::monitor_channel_info(std::string &ll){
    load(ll);
}

bool monitor_channel_info::fill_map(std::map<std::string,int32_t>* map) const{
    if(!valid()) return false;
    if(map==nullptr) return false;
    bool res=true;
    for(int i=0;i<aliases.size();i++){
        try{
            map->at(aliases[i]);
            res=false;
        }catch(std::out_of_range &e){
            (*map)[aliases[i]]=channel_id;
        }
    }
    return res;
}

void monitor_channel_info::print(std::ostream &os){
    os<<channel_id <<" aka :";
    for(int i=0;i<aliases.size();i++){
        os<<"  "<<aliases[i];
    }
    os<<std::endl;
}

void monitor_channel_info::print(){
    print(std::cout);
}

int32_t monitor_channel_info::get_id(){
    return channel_id;
}


void monitor_axis_info::print(std::ostream &os){
    os<<chan_name<<"["<<chan_id<<"] "<<var_name<<"[ "<<var_id<<" ] "<<bins<<" "<<min<<" "<<max;
}

void monitor_axis_info::print(){
    print(std::cout);
}

void monitor_axis_info::parse(){
     chan_id=monitor_configuration::parseChannel(chan_name);
     var_id=monitor_configuration::parseVariable(var_name);
     calibrator=monitor_configuration::get_var_calibrator(chan_id,var_id);
     while(true){
         auto p=axis_title.find('_');
         if(p==std::string::npos) break;
         axis_title.at(p)=' ';
     }
}

double monitor_axis_info::calibrate(double V){
    if(calibrator==nullptr) return V;
    return calibrator->calibrate(V);
}

double monitor_axis_info::getCalibratedValue(monitor_event &ev){
    return calibrate(ev[chan_id]->get(var_id));
}

bool monitor_axis_info::load(xml_node &nd,int n_axis){
    xml_attribute att;

    //channel Name
    att=nd.attribute("channel");
    if(!att) return false;
    chan_name=std::string(att.value());

    att=nd.attribute("variable");
    if(!att) return false;
    var_name=std::string(att.value());

    monitor_variable_info* vinfo=monitor_configuration::getVariable(var_name);
    if(vinfo!=nullptr){
        axis_title=vinfo->axis_title;
        min=vinfo->min;
        max=vinfo->max;
        if(n_axis==1) bins=vinfo->bins_1d;
        else bins=vinfo->bins_2d;
    }

    att=nd.attribute("title");
    if(att) axis_title=std::string(att.value());

    att=nd.attribute("bins");
    if(att){
        try{
            bins=std::stoi(att.value());
        }catch(std::invalid_argument &e){
        }
    }

    att=nd.attribute("min");
    if(att){
        try{
            min=std::stod(att.value());
        }catch(std::invalid_argument &e){
        }
    }

    att=nd.attribute("max");
    if(att){
        try{
            max=std::stod(att.value());
        }catch(std::invalid_argument &e){
        }
    }
    parse();
    return true;
}


void monitor_histo_info::print(std::ostream &os){
    os<<n_axis<<" "<<h_name<<" "<<def_opt<<"\n";
    os<<"x: ";
    xAxis.print(os);
    os<<"\n";
    if(n_axis==2){
        os<<"y: ";
        yAxis.print(os);
        os<<"\n";
    }
}

void monitor_histo_info::print(){
    print(std::cout);
}

double monitor_histo_info::calibrateX(double V){
    return xAxis.calibrate(V);
}


double monitor_histo_info::calibrateY(double V){
    return yAxis.calibrate(V);
}

double monitor_histo_info::getCalibratedX(monitor_event &ev){
    return xAxis.getCalibratedValue(ev);
}

double monitor_histo_info::getCalibratedY(monitor_event &ev){
    return yAxis.getCalibratedValue(ev);
}

bool monitor_histo_info::load(std::string &ll){
    if(ll.empty()) return false;
    if(ll[0]=='#') return false;
    if(ll[0]==' ') return false;
    std::istringstream iss(ll);
    iss>>n_axis>>h_name>>def_opt;
    iss>>xAxis.chan_name>>xAxis.var_name>>xAxis.axis_title>>xAxis.bins>>xAxis.min>>xAxis.max;
    xAxis.parse();
    if(n_axis==2){
        iss>>yAxis.chan_name>>yAxis.var_name>>yAxis.axis_title>>yAxis.bins>>yAxis.min>>yAxis.max;
        yAxis.parse();
    }
    return true;
}

bool monitor_histo_info::load(pugi::xml_node& nd){
    if(strcmp(nd.name(),"histo")) return false;
    xml_attribute att;

    //histo Name
    att=nd.attribute("name");
    if(!att) return false;
    h_name=std::string(att.value());

    att=nd.attribute("option");
    if(!att) def_opt="";
    else def_opt=std::string(att.value());

    xml_node axis_node;

    axis_node=nd.child("yaxis");
    if(!axis_node){
        n_axis=1;
    }
    else{
        n_axis=2;
    }

    axis_node=nd.child("xaxis");
    if(!axis_node) return false;
    xAxis.load(axis_node,n_axis);

    if(n_axis==2){
        axis_node=nd.child("yaxis");
        yAxis.load(axis_node,2);
    }
    return true;
}

void monitor_page_info::print(std::ostream &os){
    os<<name<<" "<<title<<" ["<<nx<<","<<ny<<"] : ";
    for(int i=0;i<histo_names.size();i++){
        os<<"  "<<histo_titles[i]<<":"<<histo_names[i];
    }
    os<<std::endl;
}

void monitor_page_info::print(){
    print(std::cout);
}

bool monitor_page_info::load(xml_node& nd,std::string cat){
    if(strcmp(nd.name(),"page")) return false;
    category=cat;
    xml_attribute att;

    //page Name
    att=nd.attribute("name");
    if(!att) return false;
    name=std::string(att.value());

    //page Title
    att=nd.attribute("title");
    if(!att){
        title=name;
    }
    else{
        title=std::string(att.value());
    }

    //nx
    att=nd.attribute("nx");
    if(!att) nx=1;
    else{
        try{
            nx=std::stoi(att.value());
        }catch(std::invalid_argument &e){
            nx=1;
        }
    }

    //ny
    att=nd.attribute("ny");
    if(!att) ny=1;
    else{
        try{
            ny=std::stoi(att.value());
        }catch(std::invalid_argument &e){
            ny=1;
        }
    }

    histo_titles.clear();
    histo_names.clear();

    //histograms
    for(xml_node_iterator it = nd.begin(); it != nd.end();++it){
        if(!strcmp(it->name(),"histo")){
            std::string hn=std::string(it->text().get());
            histo_names.push_back(hn);
            if(it->attribute("title")){
                histo_titles.push_back(std::string(it->attribute("title").value()));
            }
            else{
                histo_titles.push_back(hn);
            }
        }
    }
    return true;
}

bool monitor_page_info::load(std::string &ll,std::string cat){
    if(ll.empty()) return false;
    if(ll[0]=='#') return false;
    if(ll[0]==' ') return false;
    category=cat;
    std::istringstream iss(ll);
    iss>>name>>title>>nx>>ny;
    int ntot=nx*ny;

    histo_titles.clear();
    histo_titles.reserve(ntot);
    histo_names.clear();
    histo_names.reserve(ntot);
    for(int i=0;i<ntot;i++){
        std::string hn;
        iss>>hn;
        auto p=hn.find_first_of(':');
        if(p==std::string::npos){
//             monitor_hfiller* hfn=monitor_manager::getHistogram(hn);
            histo_titles.push_back(hn);
            histo_names.push_back(hn);
        }
        else{
            std::string ht=hn.substr(0,p);
            hn=hn.substr(p+1);
//             monitor_hfiller* hfn=monitor_manager::getHistogram(hn);
            histo_titles.push_back(ht);
            histo_names.push_back(hn);
        }
        if(iss.eof()) break;
    }
    printf("Created page from %s\n",ll.c_str());
//     print();
    return true;
}


monitor_category_info::monitor_category_info(std::string &ll){
    name=ll;
}

bool monitor_category_info::add_page(pugi::xml_node& nd){
    monitor_page_info pinfo;
    if(pinfo.load(nd,name)){
        pages.push_back(pinfo);
        return true;
    }
    return false;
}

bool monitor_category_info::add_page(std::string  &ll){
    monitor_page_info pinfo;
    if(pinfo.load(ll,name)){
        pages.push_back(pinfo);
        return true;
    }
    return false;
}

void monitor_category_info::print(std::ostream &os){
    os<<name<<":\n";
    for(int i=0;i<pages.size();i++){
        os<<"\t";
        pages[i].print(os);
    }
}

void monitor_category_info::print(){
    print(std::cout);
}
