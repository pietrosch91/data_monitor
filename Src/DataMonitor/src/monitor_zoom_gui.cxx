#include "monitor_zoom_gui.h"
#include "monitor_gui.h"



ClassImp(monitor_zoom_gui);

monitor_zoom_gui::monitor_zoom_gui(monitor_hfiller* target_histo):  TGMainFrame(gClient->GetRoot(),1000,800){
    target=target_histo;
    TGMainFrame *fMain=this;
    fEcanvas = new TRootEmbeddedCanvas("Ecanvas",fMain,1000,800);
    fMain->AddFrame(fEcanvas, new TGLayoutHints(kLHintsExpandX| kLHintsExpandY,3,3,3,1));
    TGHorizontalFrame *hframe = new TGHorizontalFrame(fMain,800,40);

    draw = new TGTextButton(hframe,"*** Update! ***", DRAW_ID);
    draw->Connect("Clicked()","monitor_zoom_gui",this,"UpdateHisto()");
    hframe->AddFrame(draw, new TGLayoutHints(kLHintsCenterX|kLHintsExpandX,5,5,3,4));
    //draw->ChangeBackground(green);

    fMain->AddFrame(hframe, new TGLayoutHints(kLHintsLeft|kLHintsExpandX,2,2,2,2));
    BuildHeader();
    fMain->SetWindowName("Monitor for Garfield DAQ");
    // Map all subwindows of main frame
    fMain->MapSubwindows();
    // Initialize the layout algorithm
    fMain->Resize(fMain->GetDefaultSize());
    // Map main frame
    Move(1,1); // upper left corner
    SetWMPosition(1,1);

    fMain->MapWindow();
    fEcanvas->GetCanvas()->Modified();
    fEcanvas->GetCanvas()->Update();
    DrawHisto();

}


void monitor_zoom_gui::DrawHisto(){
    data_pad->cd();
    hcopy=target->Draw();
    gPad->Update();
}

//To be modified
void monitor_zoom_gui::UpdateHisto(){
    hstate.store(hcopy,data_pad);
    data_pad->Clear();
    data_pad->cd();
    hcopy=target->Draw();
    hstate.restore(hcopy,data_pad);
    gPad->Update();
}

void monitor_zoom_gui::BuildHeader(){
    TVirtualPad *padre=gPad;
     padre->cd();
    //  data_pad=new TPad("data_pad","data_pad",margin,margin,1-margin, 0.9-margin);
    data_pad=new TPad("data_pad","data_pad",0,0,1, 0.9-0.01);
    data_pad->Draw();
    data_pad->cd();
    padre->Modified();
    padre->Update();
}

void monitor_zoom_gui::UpdateInfo(int force_up){
}

void monitor_zoom_gui::MyExit(){
    data_pad->Clear();
    monitor_gui::RemoveZoomPad(target);
    UnmapWindow();
}

void monitor_zoom_gui::HandleMenu(int id){
    UpdateHisto();
}

void monitor_zoom_gui::UpdateStatus(){
}
