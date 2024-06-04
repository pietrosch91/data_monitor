#include <monitor_catselect.h>
#include "monitor_manager.h"


ClassImp(monitor_catselect);

monitor_catselect::monitor_catselect(): TGTransientFrame(){
    nomi=monitor_manager::get_categories();
// #ifdef MYPATH
//     TGPictureButton *p= new TGPictureButton(this, MYPATH "garfield.png", -1,  TGPictureButton::GetDefaultGC()(), 0);
// #else
//     TGPictureButton *p= new TGPictureButton(this,        "garfield.png", -1,  TGPictureButton::GetDefaultGC()(), 0);
// #endif
//     AddFrame(p, new TGLayoutHints(kLHintsCenterX|kLHintsCenterY,0,0,0,10));

    AddFrame(new TGLabel(this, "Which categories do you want to load?"), new TGLayoutHints(kLHintsLeft|kLHintsCenterY,5,10,3,2));
    AddFrame(new TGLabel(this, "Select one or more...."), new TGLayoutHints(kLHintsLeft|kLHintsCenterY,5,2,3,5));


    listbox=new TGListBox(this);
    listbox->SetMultipleSelections(1);




    for(unsigned int i=0;i<nomi->size();i++){
        std::string catname=nomi->operator[](i);
        catname=catname.substr(catname.find_last_of('/')+1);
        catname=catname.substr(0,catname.length()-4);

        listbox->AddEntry(catname.c_str(),i);
//         // checked!?
//         unsigned int temp=0;
//         FILE *f=fopen("last_used_categories.dat","r");
//         if(f!=NULL)
//         {
//             while(fscanf(f,"%d",&temp)>0)
//                 if(temp==i)
//                 {
//                     listbox->Select(i);
//                     break;
//                 }
//                 fclose(f);
//         }
    }
    listbox->Resize(250, 150);

    AddFrame(listbox, new TGLayoutHints(kLHintsExpandX,0,0,3,10));

//     AddFrame(new TGLabel(this, Form("[%d cat, %d pages, %d histos]",nomi->size(),PAGES, NUM)), new TGLayoutHints(kLHintsCenterX|kLHintsCenterY,5,2,3,15));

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
            monitor_manager::loadPages(nomi->operator[](i).c_str(),true);
        }
    }
    UnmapWindow();
}
/*
    std::vector<TString> risultati;
    TList l;
    listbox->GetSelectedEntries(&l);
    FILE *f=fopen("last_used_categories.dat","w");
    if(f!=NULL)
    {
        for(int i=0;i<l.GetSize();i++)
        {
            printf("Category \"%s\" selected\n", l.At(i)->GetTitle());
            fprintf(f,"%d ",((TGLBEntry*)l.At(i))->EntryId());
            risultati.push_back( l.At(i)->GetTitle());
        }
        fclose(f);
    }

    printf("%d selezionati\n",(int) risultati.size());
    if(risultati.size()==0) return;
    *nomi= risultati;
    UnmapWindow();
    //    Delete();
}*/
