#ifndef __MONITOR_GUI
#define __MONITOR_GUI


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
#include <map>
#include <chrono>

#include "monitor_page.h"
#include "monitor_zoom_gui.h"
#include "monitor_configuration.h"

class monitor_gui : public TGMainFrame {

public:
  monitor_ev_counter ev_last;
  std::chrono::time_point<std::chrono::steady_clock> tlast;






  TMutex *mutex;
  monitor_gui( TMutex *m=nullptr, TString *f=nullptr);

//   std::vector<monitor_hfiller*> fillers;
//   std::vector<TH1* > drawn_histos;

//zoom canvas management
  static std::map<monitor_hfiller*,monitor_zoom_gui*> zoomed_canvases;
  static void ZoomPad(Int_t padnum);
  static void CreateZoomedPad(monitor_hfiller* zoomed_filler);
  static void RemoveZoomPad(monitor_hfiller* zoomed_filler);


//   void DrawHisto(int padnum,monitor_hfiller *histo,std::string title);
//   void DrawEmpty(int padnum);
  void DrawPage();

  void BuildHeader();
  void UpdateInfo(int force_up=0);

  void MyExit();
  static int Ask(const char *frase, int buttons= kMBYes|kMBNo);

  int HandleMenu(int id);

  void UpdateTimer();

  void SetNEvs(int N, int bad);

  void PleaseWait();
  void PleaseWaitDone();

  virtual void CloseWindow(){MyExit();};

//   void EndofFile(const vector<TString> skipped );

  void NextPage();
  void PrevPage();
  void SelectedPage(int page);
//   void ChangePage(int delta);



  ClassDef(monitor_gui,0);

private:
  TRootEmbeddedCanvas *fEcanvas;

//   TCanvas *zoom_canvas;
  TGLabel *lab_nevs;

  TGComboBox *combo_pages, *combo_up;

//   vector<TString> nomi;

  TGCheckButton  *logy, *logz, *useaxes;
  TGTextButton  *draw, *ped_compute, *esave;
  TGPopupMenu *menuhistos;
  TGPopupMenu *menucat;
  TGStatusBar *statusbar;
  TLatex *la_info;
  TLatex *la_title;
  TPad *head_pad, *data_pad;

//   int nlast;
  int  Nevs, Nevsbad;

  TGTransientFrame *please_wait;

  TTimer *update_timer, *status_timer;
  void UpdateStatus();

  monitor_page* drawn_page;

public:
//    void SetFilename(TString filename2);

  int is_endoffile;
  TString filename;

  double nevs_min[60]; // per last minute...

  static int is_working;
  static monitor_gui *thegui;
};
#endif
