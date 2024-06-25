#ifndef __MONITOR_ZOOM_GUI
#define __MONITOR_ZOOM_GUI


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


#define COMBO_ID 10
#define DRAW_ID  11

#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <vector>

#include "monitor_hfiller.h"

class monitor_zoom_gui : public TGMainFrame {
private:
  monitor_histo_status hstate;
  TH1* hcopy;

public:
  //TMutex *mutex;
  monitor_zoom_gui(monitor_hfiller* target_histo);

  void DrawHisto();
  void UpdateHisto();

  void BuildHeader();
  void UpdateInfo(int force_up=0);

  void MyExit();

  void HandleMenu(int id);

  virtual void CloseWindow(){MyExit();};

  monitor_hfiller* target;

//   void EndofFile(const vector<TString> skipped );


  ClassDef(monitor_zoom_gui,0);

private:
  TRootEmbeddedCanvas *fEcanvas;

//   TCanvas *zoom_canvas;
  TGLabel *lab_nevs;

  TGTextButton  *draw;
  TLatex *la_info;
  TPad *head_pad, *data_pad;

  void UpdateStatus();


public:

};
#endif
