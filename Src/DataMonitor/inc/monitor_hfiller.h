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

#include "monitor_utils.h"


class monitor_hfiller {
protected:
//     TH1 histo;
    monitor_histo_info info;
    std::mutex hmut;
public:
    virtual void Fill(monitor_event &ev) =0;
    virtual void Fill(double x) =0;
    virtual void Fill(double x,double y) =0;
    virtual TH1* Draw(Option_t *opt) =0;
    virtual int GetEntries()=0;
    virtual void ReAlign(TH1* href)=0;
    TH1* Draw();
    std::string getName();
    int getDimension();
};


class monitor_hfiller1d : public monitor_hfiller {
     TH1I histo;

//     axisInfo var1;

public:
    void Fill(monitor_event &ev);
    void Fill(double x);
    void Fill(double x,double y);
    TH1* Draw(Option_t *opt);
    void ReAlign(TH1* href);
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
    void Fill(monitor_event &ev);
    void Fill(double x);
    void Fill(double x,double y);
    TH1* Draw(Option_t *opt);
    void ReAlign(TH1* href);
//     void Draw();
//     histofiller_1d(char* name,uint16_t var_vsn,char* var_name,double var_min, double var_max,uint16_t var_bins);

    monitor_hfiller2d(monitor_histo_info _info);
    int GetEntries();
};
#endif

