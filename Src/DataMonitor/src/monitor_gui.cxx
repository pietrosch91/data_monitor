#include "monitor_configuration.h"
#include "monitor_hfiller.h"

#include <TASImage.h>
#include <TStyle.h>
#include <TPaletteAxis.h>
#include <TEnv.h>

#include "monitor_gui.h"
#include "monitor_zoom_gui.h"

#define USE_MENU
#define INFO_UPDATE_TIME   5    /* secondi */
#define HISTO_UPDATE_NTIME 4  /* 20 secondi */

#define  IMG_D 0.02/2.

ClassImp(monitor_gui);

#define LINE()

enum{
    MENU_EXIT=0,

    MENU_NEXTPAGE,
    MENU_PREVIOUSPAGE,
    MENU_CLEARALL,
    MENU_CLEARPAGE,

    MENU_PAGES=10000
};

std::map<monitor_hfiller*,monitor_zoom_gui*> monitor_gui::zoomed_canvases=std::map<monitor_hfiller*,monitor_zoom_gui*>();
monitor_gui *monitor_gui::thegui=0;

int monitor_gui::is_working=0;



class NoRecursive{
    int *val;
public:
    NoRecursive(int *v){val=v; *val++;monitor_gui::is_working++;};
    ~NoRecursive()     {       *val--;monitor_gui::is_working--;if(*val<0) *val=0; if(monitor_gui::is_working<0)monitor_gui::is_working=0;};
};

#define NO_RECURSIVE()  static int _val_=0; if(_val_!=0) return -1;NoRecursive _v_(&_val_);
#define NO_RECURSIVEV() static int _val_=0; if(_val_!=0) return   ;NoRecursive _v_(&_val_);


void force_color(TGTextButton *b, const char *col){
    if(b==NULL) return;
    Pixel_t mycolor;
    gClient->GetColorByName(col, mycolor);
    b->ChangeBackground(mycolor);
    gClient->NeedRedraw(b);
    gClient->ForceRedraw();
    //  gSystem->ProcessEvents();
    gClient->HandleInput();
}

int getmem(){
    FILE *data;
    int realsize,pid;
    char temp[300];
    pid=getpid();
    sprintf(temp,"more /proc/%d/status | grep Size | grep k > ./.checkmem.data",pid);
    system(temp);
    data=fopen("./.checkmem.data","r");
    fscanf(data,"%s %d",temp,&realsize);
    fclose(data);
    //  unlink("./.checkmem.data");
    return realsize;
}


#ifndef SKIP_MONITOR_GUI
/*********************************/
int monitor_gui::Ask(const char *frase, int buttons){
    //  NO_RECURSIVE();
    int retval;

    if(thegui==NULL){
        new TGMsgBox(gClient->GetRoot(), gClient->GetRoot(),frase,frase,kMBIconQuestion,buttons, &retval);
    }
    else{
         new TGMsgBox(gClient->GetRoot(), thegui,frase,frase,kMBIconQuestion,buttons, &retval);
    }
    if(retval==kMBYes){
        return 1;
    }
    return 0;
}

// GarfGui::GarfGui( HMAP *p, TMutex *m, TString *f):  TGMainFrame(gClient->GetRoot(),1000,800)
monitor_gui::monitor_gui( TMutex *m, TString *f):  TGMainFrame(gClient->GetRoot(),1000,800){
    is_endoffile=0;
    //   zoom_canvas=NULL;
    thegui=this;
    drawn_page=nullptr;
    if(f){
        filename=*f;
    }
    else{
        filename=TString("");
    }
    mutex=m;
    TGMainFrame *fMain=this;
    //pagine_histos=&(HistoManager::the_pages);
//     nlast=-1;

    Pixel_t green;
    gClient->GetColorByName("green", green);
    memset(nevs_min, 0, 60*sizeof(double));

    //=================== MENU ==============================================
    //  menufile->AddEntry("Advanced: change DSP EEPROM...",3);
    //  menufile->AddPopup("Change trigger names...",slowmenu);
    #ifdef USE_MENU
    TGMenuBar *bar =new TGMenuBar(this, 100,20);

    TGPopupMenu* menufile = new TGPopupMenu(gClient->GetRoot());
    //   menufile->AddEntry("Save Image...",MENU_SAVEIMAGE);
    //   menufile->AddEntry("Print current page...",MENU_PRINTIMAGE);
    //   menufile->AddEntry("Export Histograms...",MENU_EXPORT);

    //   menufile->AddSeparator();
    menufile->AddEntry("Exit",MENU_EXIT);
    menuhistos = new TGPopupMenu(gClient->GetRoot());
    //  menuhistos->AddEntry("View...",MENU_EXIT);

    menufile->Connect("Activated(Int_t)", "monitor_gui", this, "HandleMenu(Int_t)");
    menuhistos->Connect("Activated(Int_t)", "monitor_gui", this, "HandleMenu(Int_t)");

    bar->AddPopup("&File", menufile, new TGLayoutHints(kLHintsLeft | kLHintsTop ,2,2,2,2));

    menuhistos->AddEntry("Next Page",MENU_NEXTPAGE);
    menuhistos->AddEntry("Previous Page",MENU_PREVIOUSPAGE);
    menuhistos->AddEntry("Clear Current Page",MENU_CLEARPAGE);
    menuhistos->AddEntry("Clear All Histos",MENU_CLEARALL);
    menuhistos->AddSeparator();
    //   menuhistos->AddEntry("1D: use Log Y",MENU_LOGY);
    //   menuhistos->AddEntry("2D: use Log Z",MENU_LOGZ);
    //   menuhistos->AddEntry("Draw histo axes",MENU_DRAWAXES);
    //   menuhistos->AddSeparator();

    //   menuhistos->CheckEntry(MENU_LOGY);
    //   menuhistos->CheckEntry(MENU_LOGZ);
    //   menuhistos->CheckEntry(MENU_DRAWAXES);

    bar->AddPopup("&Histograms", menuhistos, new TGLayoutHints(kLHintsLeft | kLHintsTop ,2,2,2,2));

    menucat = new TGPopupMenu(gClient->GetRoot());
    menucat->Connect("Activated(Int_t)", "monitor_gui", this, "HandleMenu(Int_t)");

    bar->AddPopup("&Categories", menucat, new TGLayoutHints(kLHintsLeft | kLHintsTop ,2,2,2,2));

    //   TGPopupMenu* menupedestal = new TGPopupMenu(gClient->GetRoot());
    //   menupedestal->AddEntry("ADC pedestals: recompute...",MENU_PEDESTALS);
    //   menupedestal->AddEntry("ADC pedestals: view error file...",MENU_PEDESTALSERROR);
    //   menupedestal->AddEntry("ADC pedestals: save...",MENU_PEDESTALSSAVE);
    //   menupedestal->AddEntry("ADC pedestals: reset",MENU_PEDERESET);
    //   menupedestal->AddSeparator();
    //   menupedestal->AddEntry("DSP thresholds: recompute...",MENU_PEDEDSP);
    //   menupedestal->AddEntry("DSP thresholds: view error file...",MENU_PEDEDSPERROR);
    //   menupedestal->AddEntry("DSP thresholds: save...",MENU_PEDEDSPSAVE);
    //   menupedestal->AddEntry("DSP thresholds: reset",MENU_PEDEDSPRESET);
    //   menupedestal->Connect("Activated(Int_t)", "GarfGui", this, "HandleMenu(Int_t)");


    //   bar->AddPopup("&Pedestals&Thres.", menupedestal, new TGLayoutHints(kLHintsLeft | kLHintsTop ,2,2,2,2));

    //   TGPopupMenu* menuutils = new TGPopupMenu(gClient->GetRoot());
    //   menuutils->AddEntry("Fit gaussian on visible 1D histos...",MENU_FITGAUS);
    //   menuutils->AddSeparator();
    //   menuutils->AddEntry("Open Weblog...",MENU_VIEWWEBLOG);
    //   menuutils->AddEntry("Check for latest version...",MENU_AUTOUPDATE);

    //   menuutils->AddSeparator();
    //   menuutils->AddEntry("View garfield geometry...",MENU_VIEWGEO);
    //   menuutils->Connect("Activated(Int_t)", "GarfGui", this, "HandleMenu(Int_t)");

    AddFrame(bar,  new TGLayoutHints(kLHintsLeft | kLHintsTop | kLHintsExpandX,0,0,0,0));


    //  TGPopupMenu* fMenuHelp = new TGPopupMenu(gClient->GetRoot());
    //  fMenuHelp->AddEntry("View garfield_monitor manual...",MENU_VIEWMANUAL);
    //  fMenuHelp->AddEntry("View internal documentation...",MENU_VIEWDOXY);
    //  fMenuHelp->AddSeparator();
    //  fMenuHelp->AddEntry("View garfield_monitor LNL Annual Report...",MENU_VIEWLNLREPORT);
    //  fMenuHelp->AddEntry("Go to ROOT web site...",MENU_VIEWROOTWWW);
    // fMenuHelp->AddEntry("&Contents", MENU_HELP);
    // fMenuHelp->AddEntry("&Search...", MENU_HELP);
    //  fMenuHelp->AddSeparator();
    //  fMenuHelp->AddEntry("&About", MENU_ABOUT);
    //  fMenuHelp->Connect("Activated(Int_t)", "GarfGui", this, "HandleMenu(Int_t)");


    //   bar->AddPopup("&Utils",menuutils, new TGLayoutHints(kLHintsLeft | kLHintsTop ,2,2,2,2));

    //   bar->AddPopup("&HELP", fMenuHelp, new TGLayoutHints(kLHintsRight | kLHintsTop ,2,2,2,2));




    #endif
    //=======================================================================

    // Create canvas widget
    fEcanvas = new TRootEmbeddedCanvas("Ecanvas",fMain,1000,800);
    fMain->AddFrame(fEcanvas, new TGLayoutHints(kLHintsExpandX| kLHintsExpandY,
                                                3,3,3,1));

    // Create a horizontal frame widget with buttons
    TGHorizontalFrame *hframe = new TGHorizontalFrame(fMain,800,40);
    #ifdef USE_MENU
    statusbar=new TGStatusBar(fMain);
    int parts[] = { 23, 10, 100-40-23-10, 40 };

    statusbar->SetParts(parts,4);
    #else
    TGHorizontalFrame *hframe2= new TGHorizontalFrame(fMain,800,40);
    #endif

    //   /*******************************************************************/
    //   // questa parte DEVE essere uguale per il combo e per i menu:
    //   // faccio tutto qui.
    combo_pages= new TGComboBox(hframe,COMBO_ID);
    for(int i=0;i<monitor_configuration::get_page_count();i++){
        combo_pages->AddEntry(monitor_configuration::get_page_name(i).c_str(),i);
    }


    std::vector<monitor_category_info *>* catlist=monitor_configuration::get_implemented_cats();
    std::map<std::string,std::map<std::string,uint32_t>>* pmap=monitor_configuration::get_cat_structure();

    for(int i=0;i<catlist->size();i++){
        std::string catname=(*catlist)[i]->name;
        TGPopupMenu* lastcatpop=new TGPopupMenu(gClient->GetRoot());
        menucat->AddPopup(catname.c_str(),lastcatpop);

        //recover the map
        std::map<std::string,uint32_t> &pp=(*pmap)[catname];
        for(auto it=pp.begin();it!=pp.end();++it){
            lastcatpop->AddEntry(it->first.c_str(),MENU_PAGES+it->second);
        }
    }

    combo_pages->SetHeight(25);
    combo_pages->SetWidth(400);
    combo_pages->Connect("Selected(int)","monitor_gui",this,"SelectedPage(int)");

    hframe->AddFrame(combo_pages, new TGLayoutHints(kLHintsLeft|kLHintsCenterY,3,3,3,3));
    /*******************************************************************/
    draw = new TGTextButton(hframe,"*** Update! ***", DRAW_ID);
    draw->Connect("Clicked()","monitor_gui",this,"DrawPage()");
    hframe->AddFrame(draw, new TGLayoutHints(kLHintsCenterX|kLHintsExpandX,5,5,3,4));
    draw->ChangeBackground(green);

    TGTextButton *prev = new TGTextButton(hframe,"Previous Page", DRAW_ID);
    prev->Connect("Clicked()","monitor_gui",this,"PrevPage()");
    hframe->AddFrame(prev, new TGLayoutHints(kLHintsCenterX|kLHintsExpandX ,5,5,3,4));

    TGTextButton *next = new TGTextButton(hframe,"Next Page", DRAW_ID);
    next->Connect("Clicked()","monitor_gui",this,"NextPage()");
    hframe->AddFrame(next, new TGLayoutHints(kLHintsCenterX|kLHintsExpandX,5,5,3,4));


    combo_up= new TGComboBox(hframe);
    combo_up->AddEntry("AutoUpdate: never",0);
    //  combo_up->AddEntry("AutoUpdate: 10 sec",10);
    combo_up->AddEntry("AutoUpdate: 5 sec",5);
    combo_up->AddEntry("AutoUpdate: 30 sec",30);
    combo_up->AddEntry("AutoUpdate: 1 min",60);
    combo_up->AddEntry("AutoUpdate: 2 min",120);
    combo_up->AddEntry("AutoUpdate: 5 min",5*60);
    combo_up->AddEntry("AutoUpdate: 10 min",10*60);
    combo_up->AddEntry("AutoUpdate: 30 min",30*60);
    combo_up->SetHeight(25);
    combo_up->SetWidth(150);
    combo_up->Select(0);
    combo_up->Connect("Selected(int)","monitor_gui",this,"UpdateTimer()");


    hframe->AddFrame(combo_up, new TGLayoutHints(kLHintsLeft|kLHintsCenterY,3,3,3,3));


    //  this->Connect("CloseWindow()","GarfGui",this,"MyExit()");
    fMain->AddFrame(hframe, new TGLayoutHints(kLHintsLeft|kLHintsExpandX,2,2,2,2));

    #ifdef USE_MENU
    fMain->AddFrame(statusbar, new TGLayoutHints(kLHintsRight|kLHintsExpandX,2,2,2,2));
    #endif
    /******************************/
    BuildHeader();
    /******************************/

    // Set a name to the main frame
    fMain->SetWindowName("Monitor for Garfield DAQ");
    // Map all subwindows of main frame
    fMain->MapSubwindows();
    // Initialize the layout algorithm
    fMain->Resize(fMain->GetDefaultSize());
    // Map main frame
    Move(1,1); // upper left corner
    SetWMPosition(1,1);

    fMain->MapWindow();

    update_timer= new TTimer(1000);
    update_timer->Connect("Timeout()",  "monitor_gui",this, "UpdateTimer()");
    //   update_timer->TurnOn();

    //BOH  TTimer::SingleShot(1000, "GarfGui",gui, "UpdateStatus()");

    fEcanvas->GetCanvas()->Modified();
    fEcanvas->GetCanvas()->Update();
    combo_pages->Select(0);/*monitor_configuration::prev_page());*/
    DrawPage();
    DrawPage();
    tlast=std::chrono::steady_clock::now();
    //  if(mutex!=NULL) mutex->UnLock();
};

/***********************************************************/
/***********************************************************/
/***********************************************************/
// void monitor_gui::DrawEmpty(int padnum){
//     data_pad->cd(padnum+1);
//
//     NO_RECURSIVEV();
//     //   static TLatex *l1=NULL;
//     //   static TLatex *l2=NULL;
//     //   if(l1==NULL)
//     //     {
//     //       l1=new TLatex(0.5,0.7,"NO HISTOGRAM!");
//     //       l1->SetTextAlign(22);
//     //       l1->SetTextSize(0.3);
//     //       //    l1->SetBit(TObject::kNotEditable);
//     //       l2=new TLatex(0.5,0.3,"Check detector!");
//     //       l2->SetTextAlign(22);
//     //       l2->SetTextSize(0.3);
//     //       //      l2->SetBit(TObject::kNotEditable);
//     //     }
//     static TLine *l1=NULL;
//     static TLine *l2=NULL;
//     static TLatex *l3=NULL;
//     if(l1==NULL){
//         const double delta=0.2;
//         l1=new TLine(0+delta,0+delta,1-delta,1-delta);
//         l1->SetLineWidth(3);
//         l1->SetLineColor(2);
//         l2=new TLine(0+delta,1-delta,1-delta,0+delta);
//         l2->SetLineWidth(3);
//         l2->SetLineColor(2);
//         l3= new TLatex(0.5,0.6,"?");
//         l3->SetTextAlign(21);
//         l3->SetTextColor(2);
//         l3->SetTextSize(2*l3->GetTextSize());
//         l3->Draw();
//         l1->SetBit(kCannotPick);
//         l2->SetBit(kCannotPick);
//         l3->SetBit(kCannotPick);
//     }
//     l1->Draw();
//     l2->Draw();
//     l3->Draw();
// }
//
// void monitor_gui::DrawHisto(int padnum,monitor_hfiller *histo,std::string title){
//     data_pad->cd(padnum+1);
//     fillers[padnum]=histo;
//     drawn_histos[padnum]=histo->Draw(title);
//     histo->restore(drawn_histos[padnum],(TPad*)gPad);
//     gPad->AddExec("myexec",TString::Format("monitor_gui::ZoomPad(%d)",padnum));
//     gPad->Update();
// }


void monitor_gui::ZoomPad(Int_t padnum){
    if(thegui==nullptr) return;
    if(thegui->drawn_page==nullptr) return;
    int p  = gPad->GetEvent();
    if(p!=61) return;
    monitor_hfiller* hnow=thegui->drawn_page->linkedhistos[padnum]; //thegui->fillers[padnum];
    if(hnow==nullptr) return;
    CreateZoomedPad(hnow);
//     monitor_zoom_gui *mzg=new monitor_zoom_gui(hnow);
}

void monitor_gui::CreateZoomedPad(monitor_hfiller* zoomed_filler){
    try{
        monitor_zoom_gui* mzg=zoomed_canvases.at(zoomed_filler);
        mzg->RaiseWindow();
    }catch(std::out_of_range &e){
        zoomed_canvases[zoomed_filler]=new monitor_zoom_gui(zoomed_filler);
    }
}

void monitor_gui::RemoveZoomPad(monitor_hfiller* zoomed_filler){
    zoomed_canvases.erase(zoomed_filler);
}

void monitor_gui::DrawPage(){
    //   if(status_timer==NULL)
    //     {
    //       status_timer=new TTimer(1000,kFALSE);
    //       status_timer->Connect("Timeout()",  "GarfGui",this, "UpdateStatus()");
    //       status_timer->Start();
    //       //   UpdateStatus();
    //     }

    /*************** AUTOUPDATE ************************/
//     static int last_autoupdate=time(NULL);
//     int updatenow=time(NULL);
//     if(updatenow-last_autoupdate>5*60) // 5 minuti
//     {
//         last_autoupdate=updatenow;
//         //       AutoUpdate(2);
//     }
    /*************** AUTOUPDATE ************************/


    NO_RECURSIVEV();
    //  printf("NOW DRAWPAGE 2!!!!!!!!!\n");
    //int id=combo_pages->GetSelected();
    monitor_page* nextpage=monitor_configuration::get_selected_page();
    //  printf("%d has been requested...\n", id);fflush(stdout);
    if(nextpage==nullptr) return;
    LINE();

    if(mutex!=NULL)    mutex->Lock();
    if(drawn_page!=nullptr) drawn_page->UnDraw(data_pad);

//     //Sync Back the data
//     for(int i=0;i<fillers.size();i++){
//         if(fillers[i]!=nullptr && drawn_histos[i]!=nullptr){
//             data_pad->cd(i+1);
//             fillers[i]->store(drawn_histos[i],(TPad*)gPad);
// //             fillers[i]->ReAlign(drawn_histos[i]);
//         }
//     }


    PleaseWait();
    gStyle->SetOptStat(1110);
    la_title->SetText(0.5,0.65,nextpage->title.c_str());
    head_pad->Modified();
    head_pad->Update();
    LINE();
//     data_pad->cd();
//     LINE();
//     data_pad->Clear();
//     LINE();

//     drawn_histos.clear();
//     fillers.clear();
//     LINE();
    //  const char *name=(const char *) id;
    nextpage->print();


    //   const char *name=(const char *) i->first.Data();
    //   printf("%s has been requested...\n", name);
//     LINE();

    //   vector<GAHisto*> current_page=pagine_histos->operator[] ( name  );
//     LINE();
    //  printf("devo disegnare %d histos...\n",current_page.size());

    /**************/
//     LINE();
//     TCanvas *ccc=(TCanvas *) gROOT->FindObject("mypad_0");
//     if(ccc!=NULL)
//         ccc->Close();
//     LINE();

    /*************************************************/
    nextpage->Draw(data_pad);
    drawn_page=nextpage;

//     // divisione del pad:
//     int nx=nextpage->nx;
//     int ny=nextpage->ny;
//     nlast=nx*ny;
//     drawn_histos.reserve(nlast);
//     fillers.reserve(nlast);
//     for(int i=0;i<nlast;i++){
//         drawn_histos.push_back(nullptr);
//         fillers.push_back(nullptr);
//     }
//
//
//     LINE();
//     if(nx!=1 || ny!=1)
//         data_pad->Divide(nx,ny,0.001,0.001);
//     LINE();
//     /*************************************************/
//     //  int is_logx=logx->GetState()==kButtonDown ? kTRUE  : kFALSE;
//
//     LINE();
//     LINE();
//     for(unsigned int i=0;i<nextpage->linkedhistos.size();i++){
//         monitor_hfiller* hnow=nextpage->linkedhistos[i];
//         if(hnow==nullptr){
//             DrawEmpty(i);
//         }
//         else{
//             DrawHisto(i,hnow,nextpage->histo_names[i]);
//         }
//     }


    // ho commentato questo che tanto verra' eseguito dal loop sui listofcanvasses
    //  data_pad->Modified();
    //  data_pad->Update();
    LINE();
    fEcanvas->GetCanvas()->cd();

    LINE();
    if(mutex!=NULL)  mutex->UnLock();
    LINE();
    UpdateInfo();
    LINE();
    drawn_page=nextpage;
    PleaseWaitDone();
    LINE();
}
/***********************************************************/
/***********************************************************/
/***********************************************************/
void monitor_gui::BuildHeader()
{
    NO_RECURSIVEV();
    gROOT->SetStyle("Plain");
    gStyle->SetPalette(1,0);
    gStyle->SetPadGridX(kTRUE);
    gStyle->SetPadGridY(kTRUE);

    gStyle->SetStatX(0.9);
    gStyle->SetStatY(0.9);
    gStyle->SetStatW(0.2);
    gStyle->SetStatH(0.16);

    double margin=0.01;

    TVirtualPad *padre=gPad;

    head_pad=new TPad("head_pad","head_pad",margin,0.9,1-margin, 1-margin);

    head_pad->SetFillColor(30);
    head_pad->SetFillColor(38);

    head_pad->SetBorderMode(1);
    head_pad->SetBorderSize(2);
    head_pad->Draw();
    head_pad->cd();



    TPad *img_pad=new TPad("img_pad","img_pad",0.02-IMG_D,0.1,0.12-IMG_D,0.9);
    //  img_pad->SetFillColor(1);

    img_pad->SetFillStyle(4000);
    img_pad->SetFillColor(0);
    img_pad->SetFrameFillStyle(4000);


    img_pad->Draw();
    img_pad->cd();
    /*
     # ifdef MYPATH                                       *
     TASImage* i= new TASImage(MYPATH "garfield.png");
     #else
     TASImage* i= new TASImage("garfield.png");
     #endif
     //  i->SetConstRatio(kFALSE);
     i->Draw("X"); // EXPAND TO PAD SIZE*/

    head_pad->cd();


    la_title= new TLatex(0.5,0.65,"DATA MONITOR");
    la_title->SetTextAlign(22);
    la_title->SetTextSize(0.4);
    la_title->SetNDC();
    la_title->SetBit(kCannotPick);
    la_title->Draw();

    TLatex *la_version=new TLatex(0.99,0.98,"");
    la_version->SetTextAlign(33);
    la_version->SetTextSize(la_title->GetTextSize()/1.6);
    la_version->SetNDC();
    la_version->SetBit(kCannotPick);
    la_version->Draw();


    la_info= new TLatex(0.2,0.3,"");
    la_info->SetTextAlign(12);
    la_info->SetTextSize(la_title->GetTextSize()/2);
    la_info->SetNDC();
    la_info->SetBit(kCannotPick);
    la_info->Draw();



    /************************ DATA PAD ****************/
    head_pad->SetEditable(kFALSE);

    padre->cd();
    //  data_pad=new TPad("data_pad","data_pad",margin,margin,1-margin, 0.9-margin);
    data_pad=new TPad("data_pad","data_pad",0,0,1, 0.9-0.01);
    data_pad->Draw();
    data_pad->cd();
    TLatex *l= new TLatex(0.5,0.5,"Select a page to display...");
    l->SetTextSize(0.5*l->GetTextSize());
    l->SetNDC();
    l->SetTextAlign(22);
    l->Draw();

    padre->Modified();
    padre->Update();
}
/***********************************************************/
void monitor_gui::UpdateInfo(int force_up)
{
    NO_RECURSIVEV();

    monitor_ev_counter evnow=monitor_configuration::get_event_count();
    std::chrono::time_point<std::chrono::steady_clock> tnow=std::chrono::steady_clock::now();
    const std::chrono::duration<double> diff = tnow - tlast;
    double ev_rate=(evnow.received-ev_last.received) / diff.count();
    tlast=tnow;
    ev_last=evnow;

    if(is_endoffile){
        la_info->SetText(0.5,0.25,"***** END OF FILE *****");
        la_info->SetTextAlign(22);
        la_info->SetTextColor(2);
        head_pad->Modified();
        head_pad->Update();
        return;
    }
    int evs_uptonow=Nevs;
    //  printf("Now info %d\n", evs_uptonow);
    static int start_time=time(NULL);
    int now=time(NULL);
    double rate=0;
    if(now-start_time>0)
        rate=evs_uptonow/(now-start_time)/1000.;
    TDatime dnow;
    int t_hour=dnow.GetHour();
    int t_min=dnow.GetMinute();
    int t_sec=dnow.GetSecond();
    //   la_info->SetText(0.2,0.3, Form("FILE=%s     EVENTS: %d k (%.2f kEV/s average)    DATE: %s",
    // 				 filename, evs_uptonow/1000, rate, dnow.AsString()));

    int min=(time(NULL)/60)%60;
    int min1=min-1;
    if(min1<0)
        min1=59;
    int min2=min1-1;
    if(min2<0)
        min2=59;
    double rate_min=(nevs_min[min1]-nevs_min[min2])/60.;
    rate_min/=1000.;

    /************* memory ****************/
    double mem=0;
    //   struct rusage RUSAGE;
    //   getrusage (RUSAGE_SELF, &RUSAGE);
    //   mem=RUSAGE.ru_maxrss; // The maximum resident set size used, in kilobytes // NON FUNZIONA.
    mem=getmem();
    mem /=1024.;
    /************* memory ****************/

    la_info->SetText(0.5,0.25,Form("Last update: %2.2d:%2.2d:%2.2d : %.2lf kEVs received, %.2lf kEVs processed. Rate: %.2lf ev/s", t_hour,t_min,t_sec,(double)evnow.received/1000.,(double)(evnow.processed_ok+evnow.processed_bad)/1000.,ev_rate));
    la_info->SetTextAlign(22);
/*
    if(nevs_min[min1]==0 || nevs_min[min2]==0)
        la_info->SetText(0.12+0.005-IMG_D,0.25,
                         Form("Last update: %2.2d:%2.2d:%2.2d: %d kEVs (-- kEV/s last minute, %.2f kEV/s av) MEM=%.1f MB, FILE: %s",
                              t_hour,t_min,t_sec,evs_uptonow/1000, rate,mem, filename.Data()));
        else
            la_info->SetText(0.12+0.005-IMG_D,0.25,
                             Form("Last update: %2.2d:%2.2d:%2.2d: %d kEVs (%.2f kEV/s last minute, %.2f kEV/s av) MEM=%.1f MB, FILE: %s",
                                  t_hour,t_min,t_sec,evs_uptonow/1000,rate_min, rate,mem, filename.Data()));*/


            head_pad->Modified();
        if(force_up==1)
            head_pad->Update();
}

/****************************************************/
void monitor_gui::MyExit(){
    NO_RECURSIVEV();
    //   if(Ask("Do you really want to EXIT from GARFIELD MONITOR?")==1)
    //     {
    //      if(mutex!=NULL) mutex->Lock(); // stop analysis.
    //      usleep(100);
    printf("\n\n *** Bye Bye ***\n\n");
//     monitor_manager::Stop();
//     gApplication->Terminate();
    exit(0);
    sleep(2);
    kill(getpid(),9);
    //     }
}
/****************************************************/
void monitor_gui::UpdateTimer(){
    //  NO_RECURSIVEV();

    int id=combo_up->GetSelected();
    if(id<=0) return; // 0 means Never.
    if(gPad==0) {printf("gPad=0!?\n"); update_timer->SetTime(1000); return; }
//     if(nlast<0) {printf("nlast=0!?\n");  update_timer->SetTime(1000); return; };
    printf("NOW AUTOUPDATE TIMER:::::::::::::::::::::::::::::::::::...\n");
    update_timer->SetTime(id*1000);
    update_timer->TurnOn();
    if(is_working==1){update_timer->SetTime(1000); return;} // lo rifaremo tra un po'
    DrawPage();
}

/***************************************************************************/
void monitor_gui::SetNEvs(int N, int bad){
    Nevs=N;
    Nevsbad=bad;
    int min=(time(NULL)/60)%60;
    nevs_min[min]=Nevs;

    //   if(N<0)
    //     {
    //       _statusbar->SetText("Analysis: end of files(s)");
    //       return;
    //     }
    //   Nevs=N;

    //   if(N%1000!=0) return;

    //   int min=(time(NULL)/60)%60;
    //   nevs_min[min]=Nevs;
    //   const  char *rotellina="|/-\\";
    //   static int nloop=0;
    //   char c=rotellina[(nloop++)%4];
    //   //       lab_nevs->SetText(Form("%c Analysis: %.1f kevents (+%.1fk bad)...",c,N/1000., bad/1000.));
    //   _statusbar->SetText(Form("%c Analysis: %.1f kevents (+%.1fk bad)...",c,N/1000., bad/1000.),0);
}
/***************************************************************************/
void monitor_gui::PleaseWait()
{
    force_color(draw, "red");
    printf("PLEASE WAIT!\n");
}
void monitor_gui::PleaseWaitDone()
{
    force_color(draw, "green");
    printf("PLEASE WAIT DONE.\n");
}

/********************************************/
void monitor_gui::NextPage(){
//     monitor_configuration::next_page();
    combo_pages->Select(monitor_configuration::next_page());
//     DrawPage();
}

void monitor_gui::PrevPage(){
//     monitor_configuration::prev_page();
    combo_pages->Select(monitor_configuration::prev_page());
//     DrawPage();
}


void monitor_gui::SelectedPage(int page){
    monitor_configuration::select_page(page);
    DrawPage();
}

int monitor_gui::HandleMenu(int id){
    printf("%s chiamato con id=%d\n", __FUNCTION__, id);
    switch(id){



        case MENU_EXIT:
            MyExit();
            break;

        case MENU_NEXTPAGE:
            NextPage();
            break;

        case MENU_PREVIOUSPAGE:
            PrevPage();
            break;

        case MENU_CLEARPAGE:
            monitor_configuration::reset_page(monitor_configuration::get_selected_page_index());
            DrawPage();
            break;
        case MENU_CLEARALL:
            monitor_configuration::reset_all();
            DrawPage();
            break;

    }
    if(id>=MENU_PAGES){
      combo_pages->Select(id-MENU_PAGES);
      //      DrawPage();
    }



    return 0;
}


#else
int monitor_gui::Ask(const char *frase, int buttons){}

// GarfGui::GarfGui( HMAP *p, TMutex *m, TString *f):  TGMainFrame(gClient->GetRoot(),1000,800)
monitor_gui::monitor_gui( TMutex *m, TString *f):  TGMainFrame(gClient->GetRoot(),1000,800){}

void monitor_gui::DrawEmpty(int padnum){}

void monitor_gui::DrawHisto(int padnum,monitor_hfiller *histo,std::string title){}

void monitor_gui::ZoomPad(Int_t padnum){}

void monitor_gui::CreateZoomedPad(monitor_hfiller* zoomed_filler){}

void monitor_gui::RemoveZoomPad(monitor_hfiller* zoomed_filler){}

void monitor_gui::DrawPage(){}

void monitor_gui::BuildHeader(){}

void monitor_gui::UpdateInfo(int force_up){}

void monitor_gui::MyExit(){}

void monitor_gui::UpdateTimer(){}

void monitor_gui::SetNEvs(int N, int bad){}

void monitor_gui::PleaseWait(){}

void monitor_gui::PleaseWaitDone(){}

void monitor_gui::NextPage(){}

void monitor_gui::PrevPage(){}

void monitor_gui::SelectedPage(int page){}

int monitor_gui::HandleMenu(int id){
    return 0;
}

#endif


