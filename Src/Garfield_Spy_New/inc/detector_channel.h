#ifndef __DETECTOR_CHAN
#define __DETECTOR_CHAN

#include "pad_utils.h"
#include <TCanvas.h>
#include <TAxis.h>
#include <TF1.h>
#include <TGraph.h>
#include <TGClient.h>
#include <TMath.h>
#include <TROOT.h>
#include <TH1F.h>
#include <TH2F.h>
#include <TStyle.h>
#include <TThread.h>
#include <TLine.h>
#include <TPolyLine.h>
#include <TLatex.h>
#include <iostream>
#include <sstream>





class detector_channel{
private:
    uint16_t vsn;
    TPolyLine pad;
    TLatex txt;
    double value;
public:
    detector_channel(std::string line);
    void setValue(double v);
    void incValue(double v);
    void Draw(Option_t *option="");
    uint16_t get_vsn();
    void update();
    ~detector_channel();
};
#endif
