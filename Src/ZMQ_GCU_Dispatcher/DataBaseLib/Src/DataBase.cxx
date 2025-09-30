#include "DataBase.h"

    
// char* DataBase::HOME=new char[500];
// bool DataBase::homeset=false;

char* DataBase::DB_DIR(){
    return "";
//     if(!homeset){
// #ifndef USR_CONF_DIR
//         sprintf(HOME,"%s/GCU_DAQ/config/DATABASE",(char*)std::getenv("HOME"));
// #else
//         sprintf(HOME,"%s/DATABASE",USR_CONF_DIR);
// #endif
//         homeset=true;        
//     }
//     return (char*)HOME;
}

    
    DataBase::DataBase(char *name){
        has_comment=false;
        Entries=std::vector<DB_Entry>(0);
        if(name!=nullptr){
            strcpy(DBname,name);
            LoadFromXML();
            Print();
            PrintToXML();
        }
        else{
            sprintf(DBname,"");
        }
    }
    
    int32_t DataBase::LoadDBASE(char *name){
        strcpy(DBname,name);
        return LoadFromXML();
    }
    
    void DataBase::SetComment(char* comment){
        strcpy(Comment,comment);
        has_comment=true;
    }
    
    int32_t DataBase::LoadFromXML(){
        if(Entries.size()>0){
            printf("Clearing\n");
            Entries.clear();
        }
        char fname[300];
        xml_document doc;
        sprintf(fname,"%s/%s.xml",DB_DIR(),DBname);       
        
        xml_parse_result result = doc.load_file(fname);
        if(result.status!=status_ok){
             std::cout << "Load result: " << result.description() <<std::endl;
//         if (!doc.load_file(fname)){
             printf("Error Opening File %s\n",fname);
             return (int32_t)(-1);
         }
        
        xml_node db= doc.child("database");
               
        for (xml_node_iterator it = db.begin(); it != db.end();++it){
             if(!strcmp(it->name(),"dbentry")){
                //printf("Found DBEntry\n");
                DB_Entry ent;                
                ent.SetFromXML(*it);
               // ent.Print(1);
                Entries.push_back(ent);
            }        
        } 
        printf("Reached eof\n");
        return (int32_t)0;
    }

    int32_t DataBase::LoadFromFolder(char *filename){
        if(Entries.size()>0){
            printf("Clearing\n");
            Entries.clear();
        }
        xml_document doc;

        xml_parse_result result = doc.load_file(filename);
        if(result.status!=status_ok){
             std::cout << "Load result: " << result.description() <<std::endl;
//         if (!doc.load_file(filename)){
             printf("Error Opening File %s\n",filename);
             return (int32_t)(-1);
         }

        xml_node db= doc.child("database");

        for (xml_node_iterator it = db.begin(); it != db.end();++it){
             if(!strcmp(it->name(),"dbentry")){
                //printf("Found DBEntry\n");
                DB_Entry ent;
                ent.SetFromXML(*it);
               // ent.Print(1);
                Entries.push_back(ent);
            }
        }
        printf("Reached eof\n");
        return (int32_t)0;
    }

    
    void DataBase::InitializeNew(char *dname){
            strcpy(DBname,dname);
            Entries.clear();
            PrintToXML();        
    }
    
    void DataBase::Reset(char *newname){
        if(newname!=nullptr) strcpy(DBname,newname);
        Entries.clear();
     }
       
    void DataBase::Print(){
        printf("*DBASE:%s\n",DBname);
        for(uint32_t i=0;i<Entries.size();i++) Entries[i].Print(1);
    }
    
    void DataBase::PrintToXML(char *extname){
    /*    char fname[500];
        if(extname==nullptr){
            sprintf(fname,"%s/%s.xml",DB_DIR(),DBname);
        }
        else{
            strcpy(fname,extname);
        }
        lprintf(LOGTYPE_GENERIC,LOGLEVEL_MSG,"Saving DBASE TO %s\n",fname);
        FILE *f=fopen(fname,"w");
        fprintf(f,"<database>\n");
        if(has_comment) fprintf(f,"\t<comment>%s</comment>\n",Comment);
        for(uint32_t i=0;i<Entries.size();i++) Entries[i].PrintXML(f,1);
        fprintf(f,"</database>\n");
        fclose(f);
    */
    }
    
    //Funzioni di Editing
    //Add Entry
    int32_t DataBase::IDpresent(uint32_t ID){
        for(int32_t i=0;i<Entries.size();i++){
            if(Entries[i].IDHEX==ID) return i;
        }
        return (int32_t)(-1);
    }
    
    void DataBase::AddEntry(char *chlist){
        DB_Entry ent;
        uint32_t newID;
        do{
            newID=ent.GenerateID();
        }while(IDpresent(newID)>=0);
        uint32_t chm=0;
        char c;
        uint32_t imax=8;
        if(strlen(chlist)<imax)imax=strlen(chlist);
        for(uint32_t i=0;i<imax;i++){
            c=chlist[i];
            if(c=='b' || c=='B'){
                chm|= (1<<i);
                ent.channels[i].SetBO();                
                ent.channels[i].SetDefault();   
            }
            if(c=='f' || c=='F'){
                chm|= (1<<i);
                ent.channels[i].SetFI();                
                ent.channels[i].SetDefault();   
            }
        }
        ent.channel_mask=chm;
        Entries.push_back(ent);
        PrintToXML();
        MsgLen=sprintf(OutputMsg,"%s\0",ent.ID);
    }
    
    void DataBase::AddEntry(char *chlist,uint32_t SN){
        DB_Entry ent;
        uint32_t newID;
        do{
            newID=ent.GenerateID();
        }while(IDpresent(newID)>=0);
        uint32_t chm=0;
        char c;
        uint32_t imax=8;
        if(strlen(chlist)<imax)imax=strlen(chlist);
        for(uint32_t i=0;i<imax;i++){
            c=chlist[i];
            if(c=='b' || c=='B'){
                chm|= (1<<i);
                ent.channels[i].SetBO();                
                ent.channels[i].SetDefault();   
            }
            if(c=='f' || c=='F'){
                chm|= (1<<i);
                ent.channels[i].SetFI();                
                ent.channels[i].SetDefault();   
            }
        }
        ent.channel_mask=chm;
        ent.VSN=1+Entries.size();
        ent.MOBO_Serial=SN;
        Entries.push_back(ent);
        PrintToXML();
//         MsgLen=sprintf(OutputMsg,"%s\0",ent.ID);
    }
    
    void DataBase::AddFromDispatchString(char *dispstr){
          DB_Entry ent;
          ent.SetFromDispatchString(dispstr);
          Entries.push_back(ent);
    }
    
    //Delete Entry
    void DataBase::DeleteEntry(uint32_t EntryID){
        int32_t i=IDpresent(EntryID);
        if(i<0){
            MsgLen=sprintf(OutputMsg,"NotFound\0");
            return;
        }
        Entries.erase (Entries.begin()+i);
        PrintToXML();
        MsgLen=sprintf(OutputMsg,"OK\0");
    }        
    
    //Get Entry General
    void DataBase::GetGeneralInfo(uint32_t EntryID){
        int32_t i=IDpresent(EntryID);
        if(i<0){
            MsgLen=sprintf(OutputMsg,"NotFound\0");
            return;
        }
        MsgLen=Entries[i].GetGeneralInfo(OutputMsg);
    }
    
    //Set Entry General
    void DataBase::SetGeneralInfo(uint32_t EntryID,char *str){
        int32_t i=IDpresent(EntryID);
        if(i<0){
            MsgLen=sprintf(OutputMsg,"NotFound\0");
            return;
        }
        MsgLen=Entries[i].SetGeneralInfo(str,OutputMsg);
        PrintToXML();
    }
    
    void DataBase::DispatchBoardInfo(uint32_t nb){
        Entries[nb].DispatchBoardInfo(OutputMsg);
    }
    
    //Get Channel
    void DataBase::GetChannelInfo(uint32_t EntryID,uint32_t chan){
        int32_t i=IDpresent(EntryID);
        if(i<0){
            MsgLen=sprintf(OutputMsg,"NotFound\0");
            return;
        }
        MsgLen=Entries[i].GetChannelInfo(chan,OutputMsg);
    }
    
    //Set Channel
    void DataBase::SetChannelInfo(uint32_t EntryID,uint32_t chan,char *src){
        int32_t i=IDpresent(EntryID);
        if(i<0){
            MsgLen=sprintf(OutputMsg,"NotFound\0");
            return;
        }
        MsgLen=Entries[i].SetChannelInfo(chan,src,OutputMsg);
        PrintToXML();
    }
    
    //Get Channel
    //Set Channel
    
    //Get DB_Structure //For Tree Building
    //Unico messaggione
    //Group1_ID COUNT ID0 Desc0 ID1 Desc1 etc... Group2_ID COUNT etc....
    uint32_t DataBase::Get_Structure(){
        char *out=OutputMsg;
        out+=sprintf(out,"DBINFO ");
        for(uint32_t i=0;i<N_GROUPS;i++){
            uint32_t nentry=0;
            for(uint32_t j=0;j<Entries.size();j++) if(Entries[j].GroupID==i) nentry++;
            out+=sprintf(out,"%s %u ",GroupNames[i].c_str(),nentry);
            for(uint32_t j=0;j<Entries.size();j++){
                if(Entries[j].GroupID==i){
                    out+=sprintf(out,"%s %s ",Entries[j].ID,Entries[j].Descr);
                }
            }
        }
        *out='\0';
        MsgLen=(out-OutputMsg)/sizeof(char)+1;
        return MsgLen;
    }
    
    uint32_t DataBase::GetEntries(){
        return (uint32_t)Entries.size();
    }
    
