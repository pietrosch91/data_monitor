#ifndef __MONITOR_HFILLER
#define __MONITOR_HFILLER

#include "monitor_event.h"
#include <TObject.h>
#include <TGraph.h>
#include <TF1.h>
#include <TH1I.h>
#include <TH2I.h>
#include <TMath.h>
#include <TArrayD.h>
#include <TArrayL64.h>
#include <TAxis.h>
#include <TMatrixF.h>
#include <TMatrixD.h>


#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

#include <condition_variable>
#include <vector>

#include "monitor_config.h"
#include "monitor_histogram_status.h"
#include "monitor_calibrator.h"

class monitor_hfiller {
protected:
//     TH1 histo;
    monitor_histo_info info;
    std::mutex hmut;
public:
    virtual int Fill(monitor_event &ev) =0;
    virtual void Fill(double x) =0;
    virtual void Fill(double x,double y) =0;
    virtual TH1* Draw(Option_t *opt,std::string title) =0;
    virtual TH1* GetHisto()=0;
    virtual int GetEntries()=0;
    virtual void ReAlign(TH1* href)=0;
    virtual void ResetHisto() =0;
    virtual
//     void store(TH1* src_h,TPad* src_p);
//     void restore(TH1* dest_h,TPad* dest_p);
    TH1* Draw(std::string title);
    TH1* Draw();
    std::string getName();
    int getDimension();
//     ClassDef(monitor_hfiller,0);
};


class monitor_hfiller1d : public monitor_hfiller {
     TH1I histo;

//     axisInfo var1;

public:
    int Fill(monitor_event &ev);
    void Fill(double x);
    void Fill(double x,double y);
    TH1* Draw(Option_t *opt,std::string title);
    TH1* GetHisto();
    void ReAlign(TH1* href);
    void ResetHisto();
//     void Draw();

    monitor_hfiller1d(monitor_histo_info _info);
    int GetEntries();
};

class monitor_hfiller2d : public monitor_hfiller {
      TH2I histo;
//     axisInfo var1;
//     axisInfo var2;

//     bool is_2vsn;
public:
    int Fill(monitor_event &ev);
    void Fill(double x);
    void Fill(double x,double y);
    TH1* Draw(Option_t *opt,std::string title);
    TH1* GetHisto();
    void ReAlign(TH1* href);
    void ResetHisto();
//     void Draw();
//     histofiller_1d(char* name,uint16_t var_vsn,char* var_name,double var_min, double var_max,uint16_t var_bins);

    monitor_hfiller2d(monitor_histo_info _info);
    int GetEntries();
};



#endif

