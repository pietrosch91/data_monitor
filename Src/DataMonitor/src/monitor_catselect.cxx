#include <monitor_catselect.h>
#include "monitor_configuration.h"

ClassImp(monitor_catselect);

monitor_catselect::monitor_catselect(): TGTransientFrame(){
    //Recover the available categories
    nomi=monitor_configuration::get_categories();
    AddFrame(new TGLabel(this, "Which categories do you want to load?"), new TGLayoutHints(kLHintsLeft|kLHintsCenterY,5,10,3,2));
    AddFrame(new TGLabel(this, "Select one or more...."), new TGLayoutHints(kLHintsLeft|kLHintsCenterY,5,2,3,5));

    listbox=new TGListBox(this);
    listbox->SetMultipleSelections(1);

    for(unsigned int i=0;i<nomi->size();i++){
        std::string catname=nomi->operator[](i).name;
//         catname=catname.substr(catname.find_last_of('/')+1);
//         catname=catname.substr(0,catname.length()-4);

        listbox->AddEntry(catname.c_str(),i);
    }
    listbox->Resize(250, 150);

    AddFrame(listbox, new TGLayoutHints(kLHintsExpandX,0,0,3,10));

    AddFrame(new TGHorizontal3DLine(this), new TGLayoutHints(kLHintsExpandX|kLHintsCenterY,3,10,3,10));


    TGTextButton *ok= new TGTextButton(this,"    Ok    ");
    AddFrame(ok, new TGLayoutHints(kLHintsCenterX|kLHintsCenterY,3,10,3,10));

    ok->Connect("Clicked()","monitor_catselect",this,"HandleOk()");

    // Set a name to the main frame
    SetWindowName("Monitor for DAQ");
    // Map all subwindows of main frame
    MapSubwindows();
    // Initialize the layout algorithm
    Resize(GetDefaultSize());

    CenterOnParent();
    // Map main frame
    MapWindow();
    gClient->WaitForUnmap(this);
}

void monitor_catselect::HandleOk(){
    for(int i=0;i<nomi->size();i++){
        if(listbox->GetEntry(i)->IsActive()){
            monitor_configuration::initialize_category(nomi->operator[](i).name);
        }
    }
    UnmapWindow();
}
