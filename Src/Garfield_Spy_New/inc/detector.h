#ifndef __DETECTOR
#define __DETECTOR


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
#include "detector_channel.h"
#include <iostream>
#include <fstream>


class detector{
private:
    std::string name;
    TCanvas plotc;
    TH2I bghisto;
    std::vector<detector_channel *> channels;
public:
    detector(const char* file);
    ~detector();
    void update();
    void fillmap(std::map<uint16_t,detector_channel*> &mp);
};


#endif
