#include "vsn_counter.h"

void vsn_counter::set_refresh(uint32_t millis){
    refresh_ms=millis;
}


void vsn_counter::check_slice(){
    //ricavo il clock attuale
    auto tnow=std::chrono::steady_clock::now();
    //ricavo i millisecondi
    uint32_t t_ms=std::chrono::duration_cast<std::chrono::duration<uint32_t,std::milli>>(tnow.time_since_epoch()).count();
    //verifico se lo slice è diverso
    uint32_t newslice=((t_ms-t_ms%refresh_ms)/refresh_ms) % NSLICES;
    if(newslice!=current_slice){
        last_refresh=(t_ms-t_ms%refresh_ms);
        current_slice=newslice;
        slices[current_slice].slice.clear();
    }
    else if((t_ms-last_refresh)>refresh_ms){//improbable but can happen
        last_refresh=(t_ms-t_ms%refresh_ms);
        current_slice=newslice;
        slices[current_slice].slice.clear();
    }
}

vsn_counter::vsn_counter(uint32_t refresh_time){
    refresh_ms=refresh_time;
    current_slice=0;
    last_refresh=0;
}


void vsn_counter::add_hits(std::vector<uint16_t> vsns){
    check_slice();
    {
        std::lock_guard<std::mutex> lock(slices[current_slice].slice_mut);
        for(int i=0;i<vsns.size();i++){
            slices[current_slice].slice[vsns[i]]+=1.;
        }
    }
}

std::map<uint16_t,double> vsn_counter::combine(){

    std::map<uint16_t,double> res;
    double factor=(refresh_ms*(NSLICES-1.))/1000.;
    for(int i=0;i<NSLICES;i++){
        if(i==current_slice) continue;
        {
            std::lock_guard<std::mutex> lock(slices[i].slice_mut);
            for (auto it = slices[i].slice.begin(); it != slices[i].slice.end(); ++it){
                res[it->first]+=factor*it->second;
            }
        }
    }
    return res;
}



