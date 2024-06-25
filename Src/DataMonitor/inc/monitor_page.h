#ifndef __MONITOR_PAGE
#define __MONITOR_PAGE



#include <TGProgressBar.h>
#include <TMutex.h>
#include <TG3DLine.h>
#include <TText.h>
#include <TPaveText.h>
#include <TNtuple.h>
#include <TROOT.h>
#include <TFile.h>
#include <TGMsgBox.h>
#include <TGFileDialog.h>
#include <TApplication.h>
#include <TGPicture.h>
#include <TGToolTip.h>
#include <TVirtualX.h>
#include <TGStatusBar.h>
#include <TMarker.h>
#include <TLine.h>
#include <TGListBox.h>
#include <TGClient.h>
#include <TGFrame.h>
#include <TGIcon.h>
#include <TGLabel.h>
#include <TGButton.h>
#include <TGTextEntry.h>
#include <TGNumberEntry.h>
#include <TGMsgBox.h>
#include <TGMenu.h>
#include <TGCanvas.h>
#include <TGComboBox.h>
#include <TGTab.h>
#include <TGSlider.h>
#include <TGDoubleSlider.h>
#include <TGFileDialog.h>
#include <TGTextEdit.h>
#include <TGShutter.h>
#include <TGProgressBar.h>
#include <TGColorSelect.h>
#include <TRootEmbeddedCanvas.h>
#include <TCanvas.h>
#include <TH1.h>
#include <TH2.h>
#include <TMath.h>
#include <TPaveText.h>
#include <TRandom.h>
#include <TSystem.h>
#include <TEnv.h>
#include <TGFrame.h>
#include <TGTableLayout.h>
#include <TGWindow.h>
#include <TLatex.h>
#include <RQ_OBJECT.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
#include "monitor_hfiller.h"
#include "monitor_histogram_status.h"
#include "monitor_config.h"


class monitor_page{
public:
    std::string title;
    std::string name;
    uint16_t nx,ny;

    std::vector<TH1*> drawn_histos;
    std::vector<monitor_histo_status> histo_statuses;
    std::vector<std::string> histo_names;
    std::vector<monitor_hfiller *> linkedhistos;


    void print();
    monitor_page(const monitor_page_info pinfo);
    void reset();
    void Draw(TPad *pad);
    void UnDraw(TPad *pad);



};

#endif
