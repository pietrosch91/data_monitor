#include "ChannelSettings.h"

uint16_t ChannelSettings::algoCount[9]={8,5,6,8,7,8,1,7,8};
uint16_t ChannelSettings::algoLists[9][8]={
    {0,1,2,3,4,5,6,11},
    {0,6,7,8,11,0,0,0},
    {0,6,7,8,10,11,0,0},
    {0,1,2,4,6,12,10,11},
    {0,1,2,4,6,12,11,0},
    {0,1,2,4,6,12,11,14},
    {13,0,0,0,0,0,0,0},
    {0,1,2,4,6,15,11,0},
    {0,1,2,4,6,15,10,11}
    };
    
#define INFO_IO(_VAR) out+=sprintf(out,"%u ",_VAR) 
    uint32_t ChannelSettings::GetChannelInfo(char* dest){
        char *out=dest;
        INFO_IO(ch_type);
        INFO_IO(ch_enabled);
        INFO_IO(algolist);
        INFO_IO(SWTHR);
        if(ch_type==TYPE_BO){
            INFO_IO(gain);
            INFO_IO(Offset);
            INFO_IO(Range);
            INFO_IO(polarity);
            INFO_IO(pretrigger);
            INFO_IO(trigRT);
            INFO_IO(trigRTFT);
            INFO_IO(trigHOLD);
            INFO_IO(trig_mode);
            INFO_IO(trigTHR);
            INFO_IO(TrapRT);
            INFO_IO(TrapRTFT);
            INFO_IO(TrapTAU_nano); //va bene tenerla intera direi.
            INFO_IO(TrapSHIFT);
            INFO_IO(TrapCUT);
            INFO_IO(TrapPEAK);   
            INFO_IO(Spl_Shift);
            INFO_IO(movav_spl);
            INFO_IO(Interp_Type);
            INFO_IO(Rec_Type);  
        }
        else{
            INFO_IO(FI_gain);
            INFO_IO(FI_low);
            INFO_IO(FI_high);            
        }
        *out='\0';
        return (uint32_t)((out-dest)/sizeof(char)+1);
    }
    
    char* ChannelSettings::DispatchChannelInfo(uint32_t nch, char* dest){
        char *out=dest;
        INFO_IO(nch);
        INFO_IO(ch_type);
        INFO_IO(ch_enabled);
        INFO_IO(algolist);
        INFO_IO(SWTHR);
        if(ch_type==TYPE_BO){
            INFO_IO(gain);
            INFO_IO(Offset);
            INFO_IO(Range);
            INFO_IO(polarity);
            INFO_IO(pretrigger);
            INFO_IO(trigRT);
            INFO_IO(trigRTFT);
            INFO_IO(trigHOLD);
            INFO_IO(trig_mode);
            INFO_IO(trigTHR);
            INFO_IO(TrapRT);
            INFO_IO(TrapRTFT);
            INFO_IO(TrapTAU_nano); //va bene tenerla intera direi.
            INFO_IO(TrapSHIFT);
            INFO_IO(TrapCUT);
            INFO_IO(TrapPEAK);   
            INFO_IO(Spl_Shift);
            INFO_IO(movav_spl);
            INFO_IO(Interp_Type);
            INFO_IO(Rec_Type);  
        }
        else{
            INFO_IO(FI_gain);
            INFO_IO(FI_low);
            INFO_IO(FI_high);            
        }
        return out;
    }
#undef INFO_IO    

#define INFO_IO(_VAR) iss>>_VAR
    int32_t ChannelSettings::SetFromDispatchString(std::istringstream &iss){
        int dummy,ttype;
        iss>>dummy>>ttype;
        if(ttype!=ch_type) return (int32_t)(-1);
        INFO_IO(ch_enabled);
        INFO_IO(algolist);
        INFO_IO(SWTHR);
        if(ch_type==TYPE_BO){
            INFO_IO(gain);
            INFO_IO(Offset);
            INFO_IO(Range);
            INFO_IO(polarity);
            INFO_IO(pretrigger);
            INFO_IO(trigRT);
            INFO_IO(trigRTFT);
            INFO_IO(trigHOLD);
            INFO_IO(trig_mode);
            INFO_IO(trigTHR);
            INFO_IO(TrapRT);
            INFO_IO(TrapRTFT);
            INFO_IO(TrapTAU_nano); //va bene tenerla intera direi.
            INFO_IO(TrapSHIFT);
            INFO_IO(TrapCUT);
            INFO_IO(TrapPEAK);   
            INFO_IO(Spl_Shift);
            INFO_IO(movav_spl);
            INFO_IO(Interp_Type);
            INFO_IO(Rec_Type);  
        }
        else{
            INFO_IO(FI_gain);
            INFO_IO(FI_low);
            INFO_IO(FI_high);            
        }
        return (int32_t)0;
    }
#undef INFO_IO

#define INFO_IO(_VAR) _VAR=listaval[indice++]
    uint32_t ChannelSettings::SetChannelInfo(char *src,char *dest){
        char dummy[40];
        uint32_t tipo;
        uint32_t listaval[30];
        sscanf(src,"%s %s %u %u",dummy,dummy,&tipo,&tipo);
        if(tipo!=ch_type) return (uint32_t)sprintf(dest,"NO\0");
        //lettura valori
        if(ch_type==TYPE_FI){
            int indice=0;
            sscanf(src,"%s %s %u %u %u %u %u %u %u %u",dummy,dummy,&tipo,&tipo,&listaval[0],&listaval[1],&listaval[2],&listaval[3],&listaval[4],&listaval[5]);
            INFO_IO(ch_enabled);
            INFO_IO(algolist);
            INFO_IO(SWTHR);
            INFO_IO(FI_gain);
            INFO_IO(FI_low);
            INFO_IO(FI_high);   
            return (uint32_t)sprintf(dest,"OK\0");
        }
        else if(ch_type==TYPE_BO){
            int indice=0;
            sscanf(src,"%s %s %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u",dummy,dummy,&tipo,&tipo,&listaval[0],&listaval[1],&listaval[2],&listaval[3],&listaval[4],&listaval[5],&listaval[6],&listaval[7],&listaval[8],&listaval[9],&listaval[10],&listaval[11],&listaval[12],&listaval[13],&listaval[14],&listaval[15],&listaval[16],&listaval[17],&listaval[18],&listaval[19],&listaval[20],&listaval[21],&listaval[22]);
            INFO_IO(ch_enabled);
            INFO_IO(algolist);
            INFO_IO(SWTHR);
            INFO_IO(gain);
            INFO_IO(Offset);
            INFO_IO(Range);
            INFO_IO(polarity);
            INFO_IO(pretrigger);
            INFO_IO(trigRT);
            INFO_IO(trigRTFT);
            INFO_IO(trigHOLD);
            INFO_IO(trig_mode);
            INFO_IO(trigTHR);
            INFO_IO(TrapRT);
            INFO_IO(TrapRTFT);
            INFO_IO(TrapTAU_nano); //va bene tenerla intera direi.
            INFO_IO(TrapSHIFT);
            INFO_IO(TrapCUT);
            INFO_IO(TrapPEAK);   
            INFO_IO(Spl_Shift);
            INFO_IO(movav_spl);
            INFO_IO(Interp_Type);
            INFO_IO(Rec_Type);  
            return (uint32_t)sprintf(dest,"OK\0");
        }
        return (uint32_t)sprintf(dest,"NO\0");        
    }
    
    //Default ctor
    ChannelSettings::ChannelSettings(){
        SetDefaults();
        ch_enabled=0;
        ch_type=TYPE_FI;
        algolist=ALGO_SI_SHAP_CFD_RISE_SMOOTH;
        SWTHR=0;
    }
            
    ChannelSettings::~ChannelSettings(){}
    
    void ChannelSettings::SetBO(){
        ch_type=TYPE_BO;
    }
    
    void ChannelSettings::SetDefault_FI(){
        ch_type=TYPE_FI;
        ch_enabled=1;
        algolist=0;
        SWTHR=10;
        FI_gain=10;
        FI_low=10;
        FI_high=200;
    }
    
    void ChannelSettings::SetDefault_BO(){
        ch_type=TYPE_BO;
        ch_enabled=1;
        algolist=0;
        SWTHR=10;
        gain=0x800;
        Offset=0x800;
        Range=0;
        polarity=0;
        pretrigger=512;
        trigRT=8;
        trigRTFT=16;
        trigHOLD=250;
        trig_mode=1;
        trigTHR=100;
        TrapRT=125;
        TrapRTFT=375;
        TrapTAU_nano=0;
        //INFO_IO(TrapTAU_nano); //va bene tenerla intera direi.
        TrapSHIFT=0;
        TrapCUT=0;
        TrapPEAK=250;
        Spl_Shift=0;
        movav_spl=0;
        Interp_Type=0;
        Rec_Type=2;
    }
    
    void ChannelSettings::SetDefault(){
        if(Is_BO()) SetDefault_BO();
        else SetDefault_FI();
    }
        
        
    
    void ChannelSettings::SetFI(){
        ch_type=TYPE_FI;
    }
    
    
    bool ChannelSettings::Is_BO(){
        return ch_type==TYPE_BO;
    }
    
    bool ChannelSettings::Is_ON(){
        return ch_enabled>0;
    }
    
    void ChannelSettings::SetDefaults(){
        ch_type=TYPE_FI;
        ch_enabled=0;
        algolist=ALGO_SI_SHAP_CFD_RISE_SMOOTH;
        SWTHR=0;
        polarity=0;
        trig_mode=0;
        movav_spl=0;
        Interp_Type=0;
        Rec_Type=0;
        Range=0;
        Spl_Shift=0;
        pretrigger=0;
        Offset=0;
        gain=0;
        trigRT=0;
        trigRTFT=0;
        trigHOLD=0;
        trigTHR=0;
        TrapRT=0;
        TrapRTFT=0;
        TrapTAU_nano=0; //va bene tenerla intera direi.
        TrapSHIFT=0;
        TrapCUT=0;
        TrapPEAK=0;   
        //FI only
        FI_gain=0;
        FI_low=0;
        FI_high=0;    
    }
    
#define PRINT_STR(_VAR,_NAME) for(int8_t i=0;i<skip+1;i++)printf("\t"); printf("*%s: %s\n",_NAME,_VAR);
#define PRINT_INT(_VAR,_NAME) for(int8_t i=0;i<skip+1;i++)printf("\t"); printf("*%s: %u\n",_NAME,_VAR);
    
    void ChannelSettings::Print(int8_t skip,uint32_t nch){
        char chname[20];
        sprintf(chname,"channel_%u",nch);
        for(int8_t i=0;i<skip;i++) printf("\t");
        printf("*CHANNEL: %s\n",chname);
        if(Is_BO()){
            PRINT_STR("BO","type");
        }
        else{
            PRINT_STR("FI","type");
        }
        if(Is_ON()){
            PRINT_STR("on","status");
        }
        else{
            PRINT_STR("off","status");
        }
        PRINT_INT(algolist,"algos");
        PRINT_INT(SWTHR,"sw_threshold");
        if(Is_BO()){
            PRINT_INT(polarity,"polarity");
            PRINT_INT(Range,"range");
            PRINT_INT(gain,"gain");
            PRINT_INT(Offset,"offset");
            PRINT_INT(pretrigger,"pretrigger");
            
            PRINT_INT(trigRT,"trigRT");
            PRINT_INT(trigRTFT,"trigRTFT");
            PRINT_INT(trigHOLD,"trigHOLD");
            PRINT_INT(trigTHR,"trigTHR");
            PRINT_INT(trig_mode,"trig_mode");
            
            PRINT_INT(TrapRT,"trapRT");
            PRINT_INT(TrapRTFT,"trapRTFT");
            PRINT_INT(TrapTAU_nano,"trapTAU");
            PRINT_INT(TrapSHIFT,"trapSHIFT");
            PRINT_INT(TrapCUT,"trapCUT");
            PRINT_INT(TrapPEAK,"trapPEAK");
            
            PRINT_INT(movav_spl,"spline_average");
            PRINT_INT(Interp_Type,"spline_interp_type");
            PRINT_INT(Rec_Type,"spline_rec_type");
            PRINT_INT(Spl_Shift,"spline_shift");            
        }
        else{
            PRINT_INT(FI_gain,"gain");
            PRINT_INT(FI_low,"low_threshold");
            PRINT_INT(FI_high,"high_threshold");            
        }
    }
#undef PRINT_STR
#undef PRINT_INT
        
    //Print to XML
    void ChannelSettings::PrintXMLVar(FILE *f,uint32_t val, char *vname,int8_t nindent){
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"<%s>%u</%s>\n",vname,val,vname);
    }
    
    void ChannelSettings::PrintXMLVar(FILE *f,char* val, char *vname,int8_t nindent){
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"<%s>%s</%s>\n",vname,val,vname);
    }

#define XML_IO(_VAR,_NAME) PrintXMLVar(f,_VAR,(char*)_NAME,nindent+1) 
    void ChannelSettings::PrintXML(FILE *f,int8_t nindent,uint32_t nch){
        char chname[20];
        sprintf(chname,"channel_%u",nch);
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"<%s>\n",chname);
        if(Is_BO()) PrintXMLVar(f,"BO","type",nindent+1);
        else PrintXMLVar(f,"FI","type",nindent+1);
        if(Is_ON()) PrintXMLVar(f,"on","status",nindent+1);
        else PrintXMLVar(f,"off","status",nindent+1);
        XML_IO(algolist,"algos");
        XML_IO(SWTHR,"sw_threshold");
        if(Is_BO()){
            XML_IO(polarity,"polarity");
            XML_IO(Range,"range");
            XML_IO(gain,"gain");
            XML_IO(Offset,"offset");
            XML_IO(pretrigger,"pretrigger");
            
            XML_IO(trigRT,"trigRT");
            XML_IO(trigRTFT,"trigRTFT");
            XML_IO(trigHOLD,"trigHOLD");
            XML_IO(trigTHR,"trigTHR");
            XML_IO(trig_mode,"trig_mode");
            
            XML_IO(TrapRT,"trapRT");
            XML_IO(TrapRTFT,"trapRTFT");
            XML_IO(TrapTAU_nano,"trapTAU");
            XML_IO(TrapSHIFT,"trapSHIFT");
            XML_IO(TrapCUT,"trapCUT");
            XML_IO(TrapPEAK,"trapPEAK");
            
            XML_IO(movav_spl,"spline_average");
            XML_IO(Interp_Type,"spline_interp_type");
            XML_IO(Rec_Type,"spline_rec_type");
            XML_IO(Spl_Shift,"spline_shift");            
        }
        else{
            XML_IO(FI_gain,"gain");
            XML_IO(FI_low,"low_threshold");
            XML_IO(FI_high,"high_threshold");            
        }
        for(int8_t i=0;i<nindent;i++)fprintf(f,"\t");
        fprintf(f,"</%s>\n",chname);
    }
#undef XML_IO   

    //Set from XML NODE
#define XML_IO(_VAR,_NAME) cc=topnode.child(_NAME); if(cc) _VAR=atoi((char*)cc.child_value());
    void ChannelSettings::SetFromXML(xml_node topnode){
        xml_node cc;
        SetDefaults();
        char *temp=new char[100];
        cc=topnode.child("type");
        if(cc){
            temp=(char*)cc.child_value();
            if(!strcmp(temp,"BO")) ch_type=TYPE_BO;
            else ch_type=TYPE_FI;
        }
        cc=topnode.child("status");
        if(cc){
            temp=(char*)topnode.child("status").child_value();
            if(!strcmp(temp,"on")) ch_enabled=1;
            else ch_enabled=0;
        }
        XML_IO(algolist,"algos");
        XML_IO(SWTHR,"sw_threshold");
        if(Is_BO()){
            XML_IO(polarity,"polarity");
            XML_IO(Range,"range");
            XML_IO(gain,"gain");
            XML_IO(Offset,"offset");
            XML_IO(pretrigger,"pretrigger");
            
            XML_IO(trigRT,"trigRT");
            XML_IO(trigRTFT,"trigRTFT");
            XML_IO(trigHOLD,"trigHOLD");
            XML_IO(trigTHR,"trigTHR");
            XML_IO(trig_mode,"trig_mode");
            
            XML_IO(TrapRT,"trapRT");
            XML_IO(TrapRTFT,"trapRTFT");
            XML_IO(TrapTAU_nano,"trapTAU");
            XML_IO(TrapSHIFT,"trapSHIFT");
            XML_IO(TrapCUT,"trapCUT");
            XML_IO(TrapPEAK,"trapPEAK");
            
            XML_IO(movav_spl,"spline_average");
            XML_IO(Interp_Type,"spline_interp_type");
            XML_IO(Rec_Type,"spline_rec_type");
            XML_IO(Spl_Shift,"spline_shift");            
        }
        else{
            XML_IO(FI_gain,"gain");
            XML_IO(FI_low,"low_threshold");
            XML_IO(FI_high,"high_threshold");            
        }        
    }
#undef XML_IO   
