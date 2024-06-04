#include "monitor_utils.h"
#include "monitor_manager.h"


void monitor_axis_info::print(){
    std::cout<<chan_name<<"["<<chan_id<<"] "<<var_name<<"[ "<<var_id<<" ] "<<bins<<" "<<min<<" "<<max;
}

void monitor_axis_info::parse(){
     chan_id=monitor_manager::parseChannel(chan_name);
     var_id=monitor_manager::parseVariable(var_name);
}

void monitor_histo_info::print(){
    std::cout<<n_axis<<" "<<h_name<<" "<<def_opt<<"\n";
    std::cout<<"x: ";
    xAxis.print();
    std::cout<<"\n";
    if(n_axis==2){
        std::cout<<"y: ";
        yAxis.print();
        std::cout<<"\n";
    }
}








