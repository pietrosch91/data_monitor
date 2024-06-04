#include "monitor_page.h"
#include "monitor_manager.h"


void monitor_page::print(){
    std::cout<<"Page :"<<title <<" [ "<<nx<<" x "<<ny<<" ]\n";
    for(int i=0;i<linkedhistos.size();i++){
        if(linkedhistos[i]){
            std::cout<<i<<" "<<linkedhistos[i]->getName()<<"("<<linkedhistos[i]<<")\n";
        }
        else{
            std::cout<<i<<" NULL\n";
        }
    }
}

monitor_page::monitor_page(std::string init){
    std::istringstream iss(init);
    iss>>title>>nx>>ny;
    int ntot=nx*ny;
    linkedhistos.clear();
    linkedhistos.reserve(ntot);
    for(int i=0;i<ntot;i++){
        std::string hn;
        iss>>hn;
        monitor_hfiller* hfn=monitor_manager::getHistogram(hn);
        linkedhistos.push_back(hfn);
        if(iss.eof()) break;
    }
    printf("Created page from %s\n",init.c_str());
    print();
}
