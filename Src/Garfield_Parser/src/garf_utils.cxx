#include "garf_utils.h"
#define BIG2LITTLE
// #define UTILS_DEBUG


uint8_t tdata[4];

uint16_t read_short(std::istringstream &iss){
    iss.read((char*)tdata,4);

#ifdef UTILS_DEBUG
    for(int i=0;i<4;i++) printf("%2.2x\t",tdata[i]);
    printf("\n");
#endif

#ifdef BIG2LITTLE
    uint16_t res=tdata[2];
    res=(res<<8) | tdata[3];
#else
    uint16_t res=tdata[1];
    res=(res<<8) | tdata[0];
#endif

#ifdef UTILS_DEBUG
    printf("%4.4x\n",res);
//     getchar();
#endif

    return res;
}

std::vector<uint16_t> read_nshort(std::istringstream &iss,size_t n){
    std::vector<uint16_t> res;
    res.reserve(n);
    for(int i=0;i<n;i++){
        uint16_t v=read_short(iss);
        res.push_back(v);
    }
    return res;
}

uint32_t read_int(std::istringstream &iss){
     iss.read((char*)tdata,4);

#ifdef UTILS_DEBUG
    for(int i=0;i<4;i++) printf("%2.2x\t",tdata[i]);
    printf("\n");
#endif

     uint32_t res=0;
     for(int i=0;i<4;i++){
#ifdef BIG2LITTLE
        res=(res<<8) | tdata[i];
#else
        res=(res<<8) | tdata[3-i];
#endif
    }

#ifdef UTILS_DEBUG
    printf("%8.8x\n",res);
//     getchar();
#endif
    return res;
}

std::vector<uint16_t> get_vsns(std::string ll){
    std::istringstream iss(ll);
    std::vector<uint16_t> vsns (0);
    while(!iss.eof()){
        uint32_t val=read_int(iss);
        if((val & 0x80000000) != 0){
            vsns.push_back((uint16_t)(val & 0xFFFF));
        }
    }
    return vsns;
}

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
