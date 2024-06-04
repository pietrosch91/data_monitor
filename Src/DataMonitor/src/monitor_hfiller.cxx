#include "monitor_hfiller.h"
// #include "monitor_manager.h"


std::string monitor_hfiller::getName(){
    return info.h_name;
}


TH1* monitor_hfiller::Draw(){
    return Draw((Option_t*) info.def_opt.c_str());
}

int monitor_hfiller::getDimension(){
    return info.n_axis;
}

void monitor_hfiller1d::Fill(monitor_event &ev){
    if(!ev.test_channels(info.xAxis.chan_id)) return;
    //ok, proceed
    {
        std::lock_guard<std::mutex> lock(hmut);
        histo.Fill(ev[info.xAxis.chan_id]->get(info.xAxis.var_id));
//         printf("Filled %s\n",info.h_name.c_str());
    }
}

void monitor_hfiller1d::Fill(double x){
    histo.Fill(x);
}

void monitor_hfiller1d::Fill(double x,double y){
    return;
}

TH1* monitor_hfiller1d::Draw(Option_t *opt){
//     std::lock_guard<std::mutex> lock(hmut);
    return (TH1*)(histo.DrawCopy(opt));
}

void monitor_hfiller1d::ReAlign(TH1* href){
    if(!href) return;
    printf("Re-Aligning 1d\n");
    TH1I *ref=(TH1I*)href;
    histo.GetXaxis()->SetRange(ref->GetXaxis()->GetFirst(),ref->GetXaxis()->GetLast());
}

monitor_hfiller1d::monitor_hfiller1d(monitor_histo_info _info) :  histo(_info.h_name.c_str(),_info.h_name.c_str(),_info.xAxis.bins,_info.xAxis.min,_info.xAxis.max){
    info=_info;
}

int monitor_hfiller1d::GetEntries(){
    return histo.GetEntries();
}


void monitor_hfiller2d::Fill(monitor_event &ev){
    if(!ev.test_channels(info.xAxis.chan_id,info.yAxis.chan_id)) return;
    {
        std::lock_guard<std::mutex> lock(hmut);
        histo.Fill(ev[info.xAxis.chan_id]->get(info.xAxis.var_id),ev[info.yAxis.chan_id]->get(info.yAxis.var_id));
//         printf("Filled 2D %s\n",info.h_name.c_str());
    }
}


void monitor_hfiller2d::Fill(double x){
    return;
}

void monitor_hfiller2d::Fill(double x,double y){
    histo.Fill(x,y);
}

TH1* monitor_hfiller2d::Draw(Option_t *opt){
//     std::lock_guard<std::mutex> lock(hmut);
    return (TH1*)(histo.DrawCopy(opt));
}

void monitor_hfiller2d::ReAlign(TH1* href){
    if(!href) return;
    TH2I *ref=(TH2I*)href;
    histo.GetXaxis()->SetRange(ref->GetXaxis()->GetFirst(),ref->GetXaxis()->GetLast());
    histo.GetYaxis()->SetRange(ref->GetYaxis()->GetFirst(),ref->GetYaxis()->GetLast());
}

monitor_hfiller2d::monitor_hfiller2d(monitor_histo_info _info) : histo(_info.h_name.c_str(),_info.h_name.c_str(),_info.xAxis.bins,_info.xAxis.min,_info.xAxis.max,_info.yAxis.bins,_info.yAxis.min,_info.yAxis.max){
     info=_info;
}

int monitor_hfiller2d::GetEntries(){
    return histo.GetEntries();
}
