#ifndef __MONITOR_GUICAT
#define __MONITOR_GUICAT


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
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <vector>

#include "monitor_page.h"


class monitor_catselect: public TGTransientFrame{
 public:
  std::vector<monitor_category_info>* nomi;

  std::vector<TGCheckButton *> checks;
  TGListBox *listbox;
public:
  //Constructor
  monitor_catselect();
  //Method invoked on pressing the OK Button
  void HandleOk();
  ClassDef(monitor_catselect,0);

};

#endif
