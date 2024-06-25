#include "monitor_histogram_status.h"


void monitor_histo_status::store(TH1* src_h,TPad* src_p){
    X.bin_inf=src_h->GetXaxis()->GetFirst();
    X.bin_sup=src_h->GetXaxis()->GetLast();
    if(src_p!=nullptr) X.is_log=src_p->GetLogx();
    else X.is_log=0;

    Y.bin_inf=src_h->GetYaxis()->GetFirst();
    Y.bin_sup=src_h->GetYaxis()->GetLast();
    if(src_p!=nullptr) Y.is_log=src_p->GetLogy();
    else Y.is_log=0;

    if(src_h->GetZaxis()!=nullptr){
        Z.bin_inf=src_h->GetZaxis()->GetFirst();
        Z.bin_sup=src_h->GetZaxis()->GetLast();
        if(src_p!=nullptr) Z.is_log=src_p->GetLogz();
        else Z.is_log=0;
    }
}

void monitor_histo_status::restore(TH1* dest_h,TPad* dest_p){
    dest_h->GetXaxis()->SetRange(X.bin_inf,X.bin_sup);
    dest_p->SetLogx(X.is_log);

    if(dest_h->GetDimension()==2){
        dest_h->GetYaxis()->SetRange(Y.bin_inf,Y.bin_sup);
        dest_p->SetLogz(Z.is_log);
    }
    dest_p->SetLogy(Y.is_log);
/*
    if(dest_h->GetZaxis()!=nullptr){
        dest_h->GetZaxis()->SetRange(Z.bin_inf,Z.bin_sup);
        dest_p->SetLogz(Z.is_log);
    }*/
}
