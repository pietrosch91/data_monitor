#include "garf_vsn.h"
#include "garf_utils.h"
// #define UTILS_DEBUG
garf_vsn::garf_vsn(){
    vsn=0;
    vsn_ev=0;
    plotted=false;
    algos=std::map<uint8_t,garf_algo> ();
}

garf_vsn::garf_vsn(std::istringstream &iss){
#ifdef UTILS_DEBUG
    printf("Reading VSN\n");
#endif
    uint32_t next_header;
    plotted=false;
//     read from the data the vsn_event number
    vsn_ev=read_short(iss);
    size_t vsnstart=iss.tellg();
    while(true){
#ifdef UTILS_DEBUG
        printf("Checking ALGO\n");
#endif
        //read next header
        next_header=read_int(iss);
        if((next_header & 0x80000000) == 0){ //This is an algo
#ifdef UTILS_DEBUG
            printf("Found ALGO\n");
#endif
            size_t algostart=iss.tellg()-vsnstart-1;
            uint8_t aid=(uint8_t)((next_header & 0xFF00) >> 8);
            algos[aid]=garf_algo(next_header,algostart,iss);
        }
        else{
#ifdef UTILS_DEBUG
            printf("Found End VSN\n");
#endif
            vsn=(uint16_t)(next_header & 0xFFFF);
            break;
        }
    }
    if(has_fpga_debug()){
        printf("hurray. Found VSN with FPGA DATA %d\n",vsn);
    }
#ifdef UTILS_DEBUG
    getchar();
#endif
}





uint16_t garf_vsn::get_vsn() const{
    return vsn;
}

uint16_t garf_vsn::get_vsn_ev() const{
    return vsn_ev;
}

size_t garf_vsn::get_nalgos() const{
    return algos.size();
}

garf_algo garf_vsn::operator[](uint8_t index) const{
    try{
        garf_algo res=algos.at(index);
        return res;
    }catch(std::out_of_range &ex){
        return garf_algo();
    }/*

    if(index<0) return garf_vsn();
    if(index>=get_vsn_count()) return garf_vsn();
    return vsns[index];*/
}

bool garf_vsn::has_algo(uint8_t id){
    try{
        garf_algo res=algos.at(id);
        return true;
    }catch(std::out_of_range &ex){
        return false;
    }
}


void garf_vsn::print() const{
    printf("*\n*** VSN %d %4.4x\n",vsn,vsn);
    for (auto it = algos.begin(); it != algos.end(); ++it)
    //for (const auto& [key, value] : algos)
//  for(int i=0;i<get_vsn_count();i++) vsns[i].print();
        it->second.print();
//     for(int i=0;i<get_nalgos();i++) algos[i].print();
}

bool garf_vsn::is_plotted() const{
    return plotted;
}

void garf_vsn::set_plotted(){
    plotted=true;
}

bool garf_vsn::has_signal() const{
    try{
        garf_algo res=algos.at(ALG_ALL_SAMPLES);
        return true;
    }catch(std::out_of_range &ex){
        return false;
    }/*

    if(index<0) return garf_vsn();
    if(index>=get_vsn_count()) return garf_vsn();
    return vsns[index];*/
}

bool garf_vsn::has_fpga_debug() const{
    try{
        garf_algo res=algos.at(ALG_FPGA_DEBUG);
        return true;
    }catch(std::out_of_range &ex){
        return false;
    }/*

    if(index<0) return garf_vsn();
    if(index>=get_vsn_count()) return garf_vsn();
    return vsns[index];*/
}

vsn_signal garf_vsn::extract_signal(uint32_t evn) const{
    vsn_signal res;
    res.vsn=vsn;
    res.event=evn;

    res.has_signal=false;
    try{
        res.algo_signal=algos.at(ALG_ALL_SAMPLES);
        res.has_signal=true;
    }catch(std::out_of_range &e){
    }

    res.has_debug=false;
    try{
        res.algo_debug=algos.at(ALG_FPGA_DEBUG);
        res.has_debug=true;
    }catch(std::out_of_range &e){
    }

    res.has_e_i=false;
    try{
        res.algo_e_i=algos.at(ALG_FPGA_E_I);
        res.has_e_i=true;
    }catch(std::out_of_range &e){
    }

    return res;
}


