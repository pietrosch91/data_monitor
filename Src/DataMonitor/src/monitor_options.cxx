#include "monitor_options.h"

std::map<std::string,std::vector<std::string>> parse_option(int argc,char** argv){
//     printf("argc=%d\n",argc);
    std::map<std::string,std::vector<std::string>> res;
    std::string optn("");
    std::vector<std::string> optv;
    for(int i=0;i<argc;i++){
        std::string t(argv[i]);
//         printf("parsing %s\n",t.c_str());
        if(t.substr(0,2).compare("--")==0){
          if(!optn.empty()) res[optn]=optv;
          optn=t.substr(2);
          optv.clear();
        }
        else if(t.substr(0,1).compare("-")==0){
          if(!optn.empty()) res[optn]=optv;
          optn=t.substr(1);
          optv.clear();
        }
        else optv.push_back(t);
    }
    if(!optn.empty()) res[optn]=optv;
    return res;
}

bool test_option(options_t opts,std::string opt){
    try{
        auto v=opts.at(opt);
    }catch(std::out_of_range &e){
        return false;
    }
    return true;
}
