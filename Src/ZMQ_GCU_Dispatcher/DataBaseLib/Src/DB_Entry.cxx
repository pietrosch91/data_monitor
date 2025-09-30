#include "DB_Entry.h"

std::string GroupNames[N_GROUPS]={"Unassigned","RingCounter","Garfield_FW","Garfield_BW","Other"};

   void DB_Entry::BuildChanType(){
        for(uint32_t i=0;i<8;i++){
            if(!Present(i)) chantp[i]='-';
            else if (channels[i].ch_type==TYPE_FI) chantp[i]='F';
            else  chantp[i]='B';
        }
    }
    
     void DB_Entry::SetChanType(){
        channel_mask=0;
        for(uint32_t i=0;i<8;i++){
            if(chantp[i]=='-')continue;
            else if (chantp[i]=='F'){
                channels[i].ch_type=TYPE_FI;
                channel_mask |=(1<<i);
            }
            else if(chantp[i]=='B'){
                channels[i].ch_type=TYPE_BO;
                channel_mask |=(1<<i);
            }
        }
    }
    
    void DB_Entry::FindGroup(){
        GroupID=0;
        for(uint32_t i=1;i<5;i++){
            if(!strcmp(Group,GroupNames[i].c_str())) GroupID=i;
        }
        sprintf(Group,"%s",GroupNames[GroupID].c_str());
    }
        

    uint32_t DB_Entry::GenerateID(){
        uint32_t val=RAND_MAX*(rand()%2)+rand();
        sprintf(ID,"x%8.8x",val);
        IDHEX=val;
        return val;
    }
    
    DB_Entry::DB_Entry(){
        channel_mask=0;
        enabled=0;
        sprintf(Descr,"Empty");
        sprintf(Group,"");  
        FindGroup();
        MOBO_Serial=0;
        IDHEX=0;
        sprintf(ID,"");
        VSN=0;
    }
    
    
    DB_Entry::~DB_Entry(){}
    
     
    bool DB_Entry::Is_ON(){
        return enabled>0;
    }
    
    uint32_t DB_Entry::GetOnlineMask(){
        uint32_t res=0;
        for(uint32_t i=0;i<8;i++){
            if(!Present(i)) continue;
            if(channels[i].Is_ON()) res+=(1<<i);
        }
        return res;
    }
    
    void DB_Entry::SetOnlineMask(uint32_t mask){
        for(uint32_t i=0;i<8;i++){
            if(!Present(i)) continue;
            uint32_t on=((mask >>i) & 1);
            channels[i].ch_enabled=on;
        }
    }
    
    bool DB_Entry::Present(uint32_t ch){
        return (channel_mask & (1<<ch))!=0;
    }
        
    //Print to XML
    void DB_Entry::PrintXMLVar(FILE *f,uint32_t val, char *vname,int8_t nindent){
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"<%s>%u</%s>\n",vname,val,vname);
    }
    
    void DB_Entry::PrintXMLVar(FILE *f,char* val, char *vname,int8_t nindent){
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"<%s>%s</%s>\n",vname,val,vname);
    }
    
    void DB_Entry::Print(int8_t skip){
        int8_t i;
        for(i=0;i<skip;i++) printf("\t");
        printf("*ENTRY: %s\n",ID);
        for(i=0;i<skip+1;i++) printf("\t");
        printf("*SERIAL: %u\n",MOBO_Serial);
        for(i=0;i<skip+1;i++) printf("\t");
        printf("*VSN: %u\n",VSN);
        for(i=0;i<skip+1;i++) printf("\t");
        printf("*DESCR: %s\n",Descr);
        for(i=0;i<skip+1;i++) printf("\t");
        printf("*GROUP: %s\n",Group);
        for(i=0;i<skip+1;i++) printf("\t");
        printf("*STATUS: %u\n",enabled);
        for(i=0;i<8;i++) if(Present(i)) channels[i].Print(skip+1,i);
    }
    
    //for the dispatcher    
    char* DB_Entry::DispatchBoardInfo(char *dest){
        BuildChanType();
        char* out=dest;
        out+=sprintf(out,"%s ",ID);
        out+=sprintf(out,"%u ",GroupID);
        out+=sprintf(out,"%u ",MOBO_Serial);
        out+=sprintf(out,"%u ",VSN);
        out+=sprintf(out,"%s ",Descr);
        out+=sprintf(out,"%u ",enabled);
        out+=sprintf(out,"%s ",chantp);
        for(int i=0;i<8;i++){
            if(Present(i)) out=channels[i].DispatchChannelInfo(i,out);
        }
        *out='\0';
        return out;
    }
    
    //from the dispatcher
    void DB_Entry::SetFromDispatchString(char *dispstring){
        std::istringstream iss(dispstring);
        iss>>ID>>GroupID>>MOBO_Serial>>VSN>>Descr>>enabled>>chantp;
        sscanf(ID+1,"%x",&IDHEX);
        SetChanType();
        for(int i=0;i<8;i++){
            if(Present(i)) channels[i].SetFromDispatchString(iss);
        }
    }
    
    void DB_Entry::GetChanTypesFromDispatchString(char *dispstring,char *dest){
        if(!dest) return;
        std::istringstream iss(dispstring);
        char dummy[200];
        int dummyI;
        char res[10];
        iss>>dummy>>dummyI>>dummyI>>dummyI>>dummy>>dummyI>>res;
        strcpy(dest,res);
    }
    
    uint32_t DB_Entry::GetMoboSNFromDispatchString(char *dispstring){
        std::istringstream iss(dispstring);
        char dummy[200];
        int dummyI;
        uint32_t res;
        iss>>dummy>>dummyI>>res;
        return res;
    }
    
    uint32_t DB_Entry::GetGeneralInfo(char* dest){
        BuildChanType();
        char *out=dest;
        out+=sprintf(out,"%s ",ID);
        out+=sprintf(out,"%u ",GroupID);
        out+=sprintf(out,"%u ",MOBO_Serial);
        out+=sprintf(out,"%u ",VSN);
        out+=sprintf(out,"%s ",Descr);
        out+=sprintf(out,"%u ",enabled);
        out+=sprintf(out,"%s ",chantp);
        *out='\0';
        return (uint32_t)((out-dest)/sizeof(char)+1);
    }
    
    uint32_t DB_Entry::SetGeneralInfo(char* src,char* dest){
        char temp[20];
        char cmd[20];
        sscanf(src,"%s %s",cmd,temp);
        if(strcmp(temp,ID)){
                return sprintf(dest,"NO\0");
        }
        sscanf(src,"%s %s %u %x %x %s %u",cmd,temp,&GroupID,&MOBO_Serial,&VSN,Descr,&enabled);
        strcpy(Group,GroupNames[GroupID].c_str());
        return (uint32_t)sprintf(dest,"OK\0");
    }
    
    uint32_t DB_Entry::GetChannelInfo(uint32_t chan,char* dest){
        return channels[chan].GetChannelInfo(dest);
    }
    
    uint32_t DB_Entry::SetChannelInfo(uint32_t chan,char *src,char* dest){
        return channels[chan].SetChannelInfo(src,dest);
    }
        

#define XML_IO(_VAR,_NAME) PrintXMLVar(f,_VAR,(char*)_NAME,nindent+1) 
    void DB_Entry::PrintXML(FILE *f,int8_t nindent){
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"<dbentry id=\"%s\">\n",ID);
        XML_IO(MOBO_Serial,"boardserial");
        XML_IO(VSN,"vsn");
        XML_IO(Descr,"description");
        XML_IO(Group,"group");
        if(Is_ON())XML_IO("on","status");
        else XML_IO("off","status");
        for(uint32_t i=0;i<8;i++){
            if(Present(i)) channels[i].PrintXML(f,nindent+1,i);
        }
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"</dbentry>\n");
    }
#undef XML_IO   

    //Set from XML NODE
#define XML_IO(_VAR,_NAME) _VAR=atoi(topnode.child(_NAME).child_value())
    void DB_Entry::SetFromXML(xml_node topnode){
        char *temp=new char[100];
        temp=(char*)topnode.attribute("id").value();
        strncpy(ID,temp,9);
        ID[9]=0;
        sscanf(ID+1,"%x",&IDHEX);
        XML_IO(MOBO_Serial,"boardserial");
        XML_IO(VSN,"vsn");
        strcpy(Descr,(char*)topnode.child("description").child_value());
        strcpy(Group,(char*)topnode.child("group").child_value());
        FindGroup();
        temp=(char*)topnode.child("status").child_value();
        if(!strcmp(temp,"on")) enabled=1;
        else enabled=0;
        channel_mask=0;
        for(uint32_t i=0;i<8;i++){
            char nname[20];
            sprintf(nname,"channel_%d",i);
            xml_node chtop=topnode.child(nname);
            if(chtop){
                channel_mask = channel_mask | (1<<i);
                channels[i].SetFromXML(chtop);
            }            
        }
    }
#undef XML_IO   
