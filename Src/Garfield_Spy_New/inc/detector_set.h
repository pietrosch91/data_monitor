#ifndef __DETECTOR_SET
#define __DETECTOR_SET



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
#include "detector.h"

#include <string>


class detector_set {
private:
    std::map<uint16_t,detector_channel*> vsnmap;
    std::vector<detector*> detectors;

public:
    detector_set();
    ~detector_set();
    void setValue(uint16_t vsn,double value);
    void update();
    void loadDetector(const char* f);
    void loadDetector(std::string f);

};




















#endif
