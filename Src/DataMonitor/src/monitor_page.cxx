#include "monitor_page.h"
#include "monitor_configuration.h"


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

monitor_page::monitor_page(const monitor_page_info pinfo){
    title=pinfo.title;
    name=pinfo.name;
    nx=pinfo.nx;
    ny=pinfo.ny;
    int ntot=nx*ny;
    drawn_histos.reserve(ntot);
    histo_statuses.reserve(ntot);
    histo_names.reserve(ntot);
    linkedhistos.reserve(ntot);
    for(int i=0;i<ntot;i++){
        drawn_histos.push_back(nullptr);
        histo_statuses.push_back(monitor_histo_status());
        histo_names.push_back("");
        linkedhistos.push_back(nullptr);
    }

    for(int i=0;i<ntot && i<pinfo.histo_names.size();i++){
        monitor_hfiller* hfn=monitor_configuration::getHistogram(pinfo.histo_names[i]);
        if(hfn){
            linkedhistos[i]=hfn;
            histo_names[i]=pinfo.histo_titles[i];
            histo_statuses[i].store(hfn->GetHisto());
        }
    }
    print();
}

void monitor_page::reset(){
    for(int i=0;i<linkedhistos.size();i++){
        if(linkedhistos[i]==nullptr) continue;
        linkedhistos[i]->ResetHisto();
    }
}

void monitor_page::Draw(TPad* pad){
    if(!pad) return;
    int ntot=nx*ny;
    pad->Divide(nx,ny,0.001,0.001);
    for(int i=0;i<ntot;i++){
         monitor_hfiller* hnow=linkedhistos[i];
         if(hnow==nullptr){
             continue;
         }
         pad->cd(i+1);
         drawn_histos[i]=hnow->Draw(histo_names[i]);
         histo_statuses[i].restore(drawn_histos[i],(TPad*)gPad);
         gPad->AddExec("myexec",TString::Format("monitor_gui::ZoomPad(%d)",i));
         gPad->Update();
    }
}

void monitor_page::UnDraw(TPad* pad){
    if(!pad) return;
    int ntot=nx*ny;
    for(int i=0;i<ntot;i++){
        monitor_hfiller* hnow=linkedhistos[i];
        if(hnow==nullptr) continue;
        pad->cd(i+1);
        histo_statuses[i].store(drawn_histos[i],(TPad*)gPad);
    }
    pad->cd();
    pad->Clear();
    for(int i=0;i<ntot;i++){
        drawn_histos[i]=nullptr;
    }
}


