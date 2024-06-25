#include "garf_parsed_event.h"
#include "garf_utils.h"

garf_parsed_event::garf_parsed_event(){
        tot_event=0;
        n_event=0;
        vsns=std::map<uint16_t,garf_parsed_vsn> ();
}

garf_parsed_event::garf_parsed_event(std::string ll){
    tot_event=0;
    std::istringstream iss(ll);
    while(true){
        int nxt=iss.peek();
        if(nxt==std::char_traits<char>::eof()) break;
        garf_parsed_vsn thevsn(iss);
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

void garf_parsed_event::refresh(std::string ll){
    tot_event++;
    std::istringstream iss(ll);
    vsns.clear();
    while(true){
        int nxt=iss.peek();
        if(nxt==std::char_traits<char>::eof()) break;
        garf_parsed_vsn thevsn(iss);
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

uint8_t garf_parsed_event::get_event_number() const{
    return n_event;
}

uint32_t garf_parsed_event::get_event_counter() const{
    return tot_event;
}

size_t garf_parsed_event::get_vsn_count() const{
    return vsns.size();
}

garf_parsed_vsn garf_parsed_event::operator[](uint16_t index) const{
    try{
        garf_parsed_vsn res=vsns.at(index);
        return res;
    }catch(std::out_of_range &ex){
        return garf_parsed_vsn();
    }
}

bool garf_parsed_event::test_vsn(uint16_t vsn1) const{
    try{
        vsns.at(vsn1);
        return true;
    }catch(std::out_of_range &e){
        return false;
    }
}

bool garf_parsed_event::test_vsn(uint16_t vsn1,uint16_t vsn2) const{
    return test_vsn(vsn1) && test_vsn(vsn2);
}
