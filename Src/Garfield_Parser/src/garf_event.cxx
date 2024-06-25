#include "garf_event.h"
#include "garf_utils.h"

garf_event::garf_event(){
        tot_event=0;
        n_event=0;
        vsns=std::map<uint16_t,garf_vsn> ();
}

garf_event::garf_event(std::string ll){
    tot_event=0;
    std::istringstream iss(ll);
    while(true){
        int nxt=iss.peek();
        if(nxt==std::char_traits<char>::eof()) break;
        garf_vsn thevsn(iss);
        vsns[thevsn.get_vsn()]=thevsn;
    }
    iss.unget();
    iss.unget();
    iss.unget();
    iss.unget();
//     iss.seekg(4,iss.end);
    uint32_t last=read_int(iss);
//     printf("LAST=%8.8x, %x, %x\n",last,last & 0x3C000000,(last & 0x3C000000)>>26);
    n_event=(uint8_t)((last & 0x3C000000)>>26);
}

void garf_event::refresh(std::string ll){
    tot_event++;
    std::istringstream iss(ll);
    vsns.clear();
    while(true){
        int nxt=iss.peek();
        if(nxt==std::char_traits<char>::eof()) break;
        garf_vsn thevsn(iss);
        vsns[thevsn.get_vsn()]=thevsn;
    }
    iss.unget();
    iss.unget();
    iss.unget();
    iss.unget();
//     iss.seekg(4,iss.end);
    uint32_t last=read_int(iss);
//     printf("LAST=%8.8x, %x, %x\n",last,last & 0x3C000000,(last & 0x3C000000)>>26);
    n_event=(uint8_t)((last & 0x3C000000)>>26);
}

uint8_t garf_event::get_event_number() const{
    return n_event;
}

uint32_t garf_event::get_event_counter() const{
    return tot_event;
}

size_t garf_event::get_vsn_count() const{
    return vsns.size();
}

garf_vsn garf_event::operator[](uint16_t index) const{
    try{
        garf_vsn res=vsns.at(index);
        return res;
    }catch(std::out_of_range &ex){
        return garf_vsn();
    }/*

    if(index<0) return garf_vsn();
    if(index>=get_vsn_count()) return garf_vsn();
    return vsns[index];*/
}

void garf_event::print() const{
    printf("* EV %d\n",tot_event);
    for (auto it = vsns.begin(); it != vsns.end(); ++it)
//         for (const auto& [key, value] : vsns)
//  for(int i=0;i<get_vsn_count();i++) vsns[i].print();
//     value.print();
        it->second.print();
    printf("\n\n");
}

uint16_t garf_event::get_next_unplotted(){
    for (auto it = vsns.begin(); it != vsns.end(); ++it){
        if(it->second.has_signal()){
            if(!it->second.is_plotted()){
                it->second.set_plotted();
                return it->second.get_vsn();
            }
        }
    }
    return 0;
}

std::vector<uint16_t> garf_event::get_signals_vsn(uint16_t vsnmin,uint16_t vsnmax,bool fpga_only){
    std::vector<uint16_t> res;
    for (auto it = vsns.begin(); it != vsns.end(); ++it){
        if(it->second.has_signal()){
            uint16_t vsn=it->second.get_vsn();
            //test if vsn meets the requirements
            if(vsnmin>0 && vsn<vsnmin) continue;
            if(vsnmax>0 && vsn>vsnmax) continue;
            if(fpga_only && !(it->second.has_fpga_debug())){
                printf("Found signal matching filter, but no FPGA DEBUG!\n");
                continue;
            }
            res.push_back(vsn);
        }
    }
    return res;
}

bool garf_event::test_vsn(uint16_t vsn) const{
    try{
        vsns.at(vsn);
        return true;
    }catch(std::out_of_range &e){
        return false;
    }
}
