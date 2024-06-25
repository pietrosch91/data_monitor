#ifndef _DETPAD
#define _DETPAD
#include <iostream>
#include <vector>
#include <string>
#include <stdio.h>

#include <TApplication.h>
#include <TCanvas.h>
#include <TAxis.h>
#include <TF1.h>
#include <TGraph.h>
#include <TRandom3.h>
#include <TGClient.h>
#include <TMath.h>
#include <TROOT.h>
#include <TH1F.h>
#include <TH2F.h>
#include <TStyle.h>
#include <TThread.h>
#include <TLine.h>
#include <TPolyLine.h>
#include <TLatex.h>

#define ARC_MAX_DPHI 3.
#define MARGIN 0.5
#define MARGINT 0.1
#define MARGINT2 0.3
#define MEMORY 10000
enum{
  NONE,
  RCO_SI,
  RCO_IC,
  RCO_CSI,
  GARF_FW_CSI,
  GARF_FW_US,
  GARF_BW_CSI,
  GARF_BW_US  
};

//RCO CONST
double rco_si_phi0=180;
double rco_si_dphi=-45;
double rco_si_theta[9]={4,6,8,10,12,14,16,18,20};

//garf_fw const
double garf_fw_phi0=180;
double garf_fw_dphi=-15;
double garf_fw_theta[5]={30,40,52,66,82};

//garf_fw const
double garf_bw_phi0=180;
double garf_bw_dphi=-15;
double garf_bw_theta[5]={30,40,52,66,82};




class Det_Pad: public TPolyLine{
public:
  //TPolyLine *tl;
  int Group,Vsn;
  TLatex *label;
  int cursor;
  bool has_memory;
  bool *theHits;
  int type;
  int sect;
  int sub;
  TLatex *vlat;
  TLatex *evlat1;
  TLatex *evlat2;
  
  double LocalMax;
  double Value;
  
public:
  Det_Pad(){
    //tl=new TPolyLine();
    has_memory=true;
    theHits=new bool[MEMORY];
    cursor=0;
    TPolyLine();
    vlat=evlat1=evlat2=0;
    label=new TLatex();
    type=NONE;
    Group=Vsn=0;
  }
  
  Det_Pad(TString detname,int Sector,int Subnum=0,int Gr=0,int vsn=0,bool use_memory=true){
    has_memory=use_memory;
    if(has_memory) theHits=new bool[MEMORY];
   //tl=new TPolyLine();
   cursor=0;
   TPolyLine();
   Group=Gr;
   Vsn=vsn;
   label=new TLatex();
   vlat=evlat1=evlat2=0;
   type=NONE;
   if(detname.EqualTo("RCo_Si")){
     type=RCO_SI;
     sect=Sector;
     sub=Subnum;
     SetFillColor(kRed);
   }
   else if(detname.EqualTo("RCo_IC")){
     type=RCO_IC;
     sect=Sector;
    // sub=Subnum;
     SetFillColor(kGreen);
   }
   else if(detname.EqualTo("RCo_CsI")){
     type=RCO_CSI;
     sect=Sector;
     sub=Subnum;
     SetFillColor(kBlue);
   }
   else if(detname.EqualTo("Garf_CsI_F")){
     type=GARF_FW_CSI;
     sect=Sector;
     sub=Subnum;
     SetFillColor(kYellow);
   }
   else if(detname.EqualTo("Garf_CsI_B")){
     type=GARF_BW_CSI;
     sect=Sector;
     sub=Subnum;
     SetFillColor(kYellow);
   }
    else if(detname.EqualTo("Garf_uS_F")){
     type=GARF_FW_US;
     sect=Sector;
     sub=Subnum;
     SetFillColor(kYellow);
   }
   if(type!=NONE) BuildLine();    
  }
  
  void AddHit(){
    if(!has_memory) return;
    theHits[cursor]=true;
    SetValue();
  }
  
  void NewEvent(){
    if(!has_memory) return;
    cursor++;
    if(cursor>=MEMORY) cursor=0;
    theHits[cursor]=false;
    SetValue();
  }
  
  void Clear(){
     if(!has_memory){
     	SetValue(0);
	return;
     }
     for(int i=0;i<MEMORY;i++) theHits[i]=false;
     SetValue();
  }
  
  ~Det_Pad(){
    if(label) delete label;
  }
  
  void SetMaxValue(double vmax){ 
    LocalMax=vmax;
  }
  
  void SetValue(){
      int nc=TColor::GetNumberOfColors();
      int val=0;
      for(int i=0;i<MEMORY;i++) if(theHits[i]) val++;
      int cc=(int)round((val/LocalMax)*(nc-1));
      if(cc<0)cc=0;
      if(cc>=nc) cc=nc-1;
      Value=val;
      SetFillColor(TColor::GetColorPalette(cc));
      if(cc==0) SetFillColor(kWhite);
      if(vlat){
	if(val==0) vlat->SetText(vlat->GetX(),vlat->GetY(),"");
	else{
	  char t[5];
	  sprintf(t,"%d",val);
	  vlat->SetText(vlat->GetX(),vlat->GetY(),t);
      }
      }
  }
  
  void SetValue(double fval){
      int nc=TColor::GetNumberOfColors();
      //int val=0;
     // for(int i=0;i<MEMORY;i++) if(theHits[i]) val++;
      int cc=(int)round((fval/LocalMax)*(nc-1));
      if(cc<0)cc=0;
      if(cc>=nc) cc=nc-1;
      Value=fval;
      SetFillColor(TColor::GetColorPalette(cc));
      if(cc==0) SetFillColor(kWhite);
      if(vlat){
	  char t[10];
	  sprintf(t,"%.2lf",fval);
	  vlat->SetText(vlat->GetX(),vlat->GetY(),t);
      }
  }
  
  
  
   void Draw(Option_t *option=""){
      TPolyLine::Draw(option);
      if(vlat!=0) vlat->Draw();
       if(evlat1!=0) evlat1->Draw();
        if(evlat2!=0) evlat2->Draw();
      
  }
  
private:
  
  void AddArc(double Cx,double Cy,double R,double phistart,double phistop){
      int np=(int)ceil(fabs(phistop-phistart)/ARC_MAX_DPHI);
      double dphi=(phistop-phistart)/np;
      for(int i=0;i<=np;i++){
	double PHI=(phistart+i*dphi)/57.2958;
	double NEWX=Cx+R*cos(PHI);
	double NEWY=Cy+R*sin(PHI);
	SetNextPoint(NEWX,NEWY);
      }
  }
  
  void AddRadialSegment(double Rstart,double Rstop,double phi){
	double PHI=phi/57.2958;
	double NEWX=Rstart*cos(PHI);
	double NEWY=Rstart*sin(PHI);
	SetNextPoint(NEWX,NEWY);
	NEWX=Rstop*cos(PHI);
	NEWY=Rstop*sin(PHI);
	SetNextPoint(NEWX,NEWY);
  }
  
    void AddPoint(double R,double phi){
	double PHI=phi/57.2958;
	double NEWX=R*cos(PHI);
	double NEWY=R*sin(PHI);
	SetNextPoint(NEWX,NEWY);
    }
  
  void BuildLine(){
      if(type==RCO_SI){
	if(sect<1 || sect>8) return;
	if(sub<1 || sub>8) return;
	double R0,R1,Phi0,Phi1;
	Phi0=rco_si_phi0+(sect-1)*rco_si_dphi-MARGIN;
	Phi1=rco_si_phi0+(sect)*rco_si_dphi+MARGIN;
	R0=rco_si_theta[8-sub]+MARGINT;
	R1=rco_si_theta[9-sub]-MARGINT;
	AddRadialSegment(R1,R0,Phi0);
	AddArc(0,0,R0,Phi0,Phi1);
	AddRadialSegment(R0,R1,Phi1);
	AddArc(0,0,R1,Phi1,Phi0);
	double phic=rco_si_phi0+(sect-0.5)*rco_si_dphi;
	double xc=(R1+R0)/2*cos(phic/57.2958);
	double yc=(R1+R0)/2*sin(phic/57.2958);
	char pp[10];
	sprintf(pp,"%d_%d",sect,sub);
	vlat=new TLatex(xc,yc,pp);
	vlat->SetTextAlign(22);
	vlat->SetTextSize(0.02);
	vlat->SetTextAngle(phic-90);
	if(sub==1){
	    xc=(R1+1.5*(R1-R0))*cos(phic/57.2958);
	    yc=(R1+1.5*(R1-R0))*sin(phic/57.2958);
	    sprintf(pp,"Sect %d",sect);
	    evlat1=new TLatex(xc,yc,pp);
	    evlat1->SetTextAlign(22);
	    evlat1->SetTextSize(0.04);
	    evlat1->SetTextAngle(phic-90);
	}
      }
      else if(type==RCO_IC){
	if(sect<1 || sect>8) return;
	double R0,R1,Phi0,Phi1;
	Phi0=rco_si_phi0+(sect-1)*rco_si_dphi-MARGIN;
	Phi1=rco_si_phi0+(sect)*rco_si_dphi+MARGIN;
	R0=rco_si_theta[0]+MARGINT;
	R1=rco_si_theta[8]-MARGINT;
	AddRadialSegment(R1,R0,Phi0);
	AddArc(0,0,R0,Phi0,Phi1);
	AddRadialSegment(R0,R1,Phi1);
	AddArc(0,0,R1,Phi1,Phi0);
	double phic=rco_si_phi0+(sect-0.5)*rco_si_dphi;
	double xc=(R1+R0)/2*cos(phic/57.2958);
	double yc=(R1+R0)/2*sin(phic/57.2958);
	char pp[10];
	sprintf(pp,"%d_%d",sect,sub);
	vlat=new TLatex(xc,yc,pp);
	vlat->SetTextAlign(22);
	vlat->SetTextSize(0.04);
	vlat->SetTextAngle(phic-90);
	xc=(R1+0.2*(R1-R0))*cos(phic/57.2958);
	yc=(R1+0.2*(R1-R0))*sin(phic/57.2958);
	sprintf(pp,"Sect %d",sect);
	evlat1=new TLatex(xc,yc,pp);
	evlat1->SetTextAlign(22);
	evlat1->SetTextSize(0.04);
	evlat1->SetTextAngle(phic-90);
      }
      else if(type==RCO_CSI){
	if(sect<1 || sect>8) return;
	if(sub<1 || sub>6) return;	
	double R0,R1,Phi0,Phi1;
	double dphi=fabs(0.5*rco_si_dphi);
	double RMIN=rco_si_theta[0]*cos(dphi/57.2958);
	double RMAX=rco_si_theta[8];
	double DR=(RMAX-RMIN)/3;
	double RA=RMAX-floor((sub-1)/2)*DR-MARGINT;
	double RB=RMAX-(floor((sub-1)/2)+1)*DR+MARGINT;
	double RC=RB/cos(dphi/57.2958);
	double RD=RA/cos(dphi/57.2958);
	if((sub)%2==1){
	  Phi0=rco_si_phi0+(sect-1)*rco_si_dphi-MARGIN;
	  Phi1=Phi0-dphi+2*MARGIN;
	}
	else{
	  Phi0=rco_si_phi0+(sect)*rco_si_dphi+MARGIN;
	  Phi1=Phi0+dphi-2*MARGIN;  
	}
	AddRadialSegment(RA,RB,Phi1);
	AddRadialSegment(RC,RD,Phi0);	
	AddPoint(RA,Phi1);
	double phic=rco_si_phi0+(sect-0.5)*rco_si_dphi;
	if((sub%2)==0) phic-=0.5*dphi;
	else  phic+=0.5*dphi;
	double xc=(RC+RD)/2*cos(phic/57.2958);
	double yc=(RC+RD)/2*sin(phic/57.2958);
	char pp[10];
	sprintf(pp,"%d_%d",sect,sub);
	vlat=new TLatex(xc,yc,pp);
	vlat->SetTextAlign(22);
	vlat->SetTextSize(0.02);
	vlat->SetTextAngle(phic-90);
	if(sub==1){
	    phic=rco_si_phi0+(sect-0.5)*rco_si_dphi;
	    xc=(RMAX+0.2*(RMAX-RMIN))*cos(phic/57.2958);
	    yc=(RMAX+0.2*(RMAX-RMIN))*sin(phic/57.2958);
	    sprintf(pp,"Sect %d",sect);
	    evlat1=new TLatex(xc,yc,pp);
	    evlat1->SetTextAlign(22);
	    evlat1->SetTextSize(0.04);
	    evlat1->SetTextAngle(phic-90);
	}
      }
      else  if(type==GARF_FW_CSI){
	if(sect<1 || sect>24) return;
	if(sub<5 || sub>8) return;	
	double R0,R1,Phi0,Phi1;
	Phi0=garf_fw_phi0+(sect-1)*garf_fw_dphi-MARGIN;
	Phi1=garf_fw_phi0+(sect)*garf_fw_dphi+MARGIN;
	R0=garf_fw_theta[8-sub]+MARGINT2;
	R1=garf_fw_theta[9-sub]-MARGINT2;
	AddRadialSegment(R1,R0,Phi0);
	AddArc(0,0,R0,Phi0,Phi1);
	AddRadialSegment(R0,R1,Phi1);
	AddArc(0,0,R1,Phi1,Phi0);	
	double phic=garf_fw_phi0+(sect-0.5)*garf_fw_dphi;
	double xc=(R1+R0)/2*cos(phic/57.2958);
	double yc=(R1+R0)/2*sin(phic/57.2958);
	char pp[10];
	sprintf(pp,"%d_%d",sect,sub);
	vlat=new TLatex(xc,yc,pp);
	vlat->SetTextAlign(22);
	vlat->SetTextSize(0.02);
	vlat->SetTextAngle(phic-90);
	if(sub==5){
	    xc=(90*cos(phic/57.2958));
	    yc=(90*sin(phic/57.2958));
	    sprintf(pp,"Sect %d",sect);
	    evlat1=new TLatex(xc,yc,pp);
	    evlat1->SetTextAlign(22);
	    evlat1->SetTextSize(0.02);
	    evlat1->SetTextAngle(phic-90);
	}
      }
      else  if(type==GARF_FW_US){
	if(sect<1 || sect>24) return;
	if(sub<0 || sub>3) return;	
	double R0,R1,Phi0,Phi1;
	if(sub<2){
	 Phi1=garf_fw_phi0+(sect-1)*garf_fw_dphi-2*MARGIN;
	 Phi0=Phi1+0.5*garf_fw_dphi+3*MARGIN;
	}
	else{
	  Phi1=garf_fw_phi0+(sect-0.5)*garf_fw_dphi-MARGIN;
	  Phi0=Phi1+0.5*garf_fw_dphi+3*MARGIN;
	}
	if(sub%2==0){
	  R0=garf_fw_theta[0]+MARGINT2;
	  R1=garf_fw_theta[2]-MARGINT2;
	}
	else{
	  R0=garf_fw_theta[2]+MARGINT2;
	  R1=garf_fw_theta[4]-MARGINT2;
	}
	AddRadialSegment(R1,R0,Phi0);
	AddArc(0,0,R0,Phi0,Phi1);
	AddRadialSegment(R0,R1,Phi1);
	AddArc(0,0,R1,Phi1,Phi0);	
      }
       else  if(type==GARF_BW_CSI){
	if(sect<1 || sect>24) return;
	if(sub<1 || sub>4) return;	
	double R0,R1,Phi0,Phi1;
	Phi0=garf_bw_phi0+(sect-1)*garf_bw_dphi-MARGIN;
	Phi1=garf_bw_phi0+(sect)*garf_bw_dphi+MARGIN;
	R0=garf_bw_theta[sub-1]+MARGINT2;
	R1=garf_bw_theta[sub]-MARGINT2;
	AddRadialSegment(R1,R0,Phi0);
	AddArc(0,0,R0,Phi0,Phi1);
	AddRadialSegment(R0,R1,Phi1);
	AddArc(0,0,R1,Phi1,Phi0);
	double phic=garf_bw_phi0+(sect-0.5)*garf_bw_dphi;
	double xc=(R1+R0)/2*cos(phic/57.2958);
	double yc=(R1+R0)/2*sin(phic/57.2958);
	char pp[10];
	sprintf(pp,"%d_%d",sect,sub);
	vlat=new TLatex(xc,yc,pp);
	vlat->SetTextAlign(22);
	vlat->SetTextSize(0.02);
	vlat->SetTextAngle(phic-90);
	if(sub==4){
	    xc=(90*cos(phic/57.2958));
	    yc=(90*sin(phic/57.2958));
	    sprintf(pp,"Sect %d",sect);
	    evlat1=new TLatex(xc,yc,pp);
	    evlat1->SetTextAlign(22);
	    evlat1->SetTextSize(0.02);
	    evlat1->SetTextAngle(phic-90);
	}	
	if(sect==3){
	    phic=garf_bw_phi0+(sect-1.5)*garf_bw_dphi;
	    xc=(R1+R0)/2*cos(phic/57.2958);
	    yc=(R1+R0)/2*sin(phic/57.2958);
	    sprintf(pp,"Ring %d",sub);
	    evlat2=new TLatex(xc,yc,pp);
	    evlat2->SetTextAlign(22);
	    evlat2->SetTextSize(0.02);
	    evlat2->SetTextAngle(phic-90);
      }
   }
  }
  
 
};


      
void genera_VSNMAP_RCOSI(){
    FILE *f=fopen("VSNMAP_SI.dat","w");
    for(int is=1;is<9;is++){
      for(int iS=1;iS<9;iS++){
	int VSN=1000+10*(2*is+1)+iS-1;
	//printf("%d RCo_Si %d %d\n",VSN,iS,is);
	fprintf(f,"%d RCo_Si %d %d\n",VSN,iS,is);
      }
    }
    fclose(f);
}

void genera_VSNMAP_RCOCSI(){
    FILE *f=fopen("VSNMAP_CSI.dat","w");
    for(int is=1;is<7;is++){
      for(int iS=1;iS<9;iS++){
	int VSN=2000+10*(2*is+1)+iS-1;
	//printf("%d RCo_Si %d %d\n",VSN,iS,is);
	fprintf(f,"%d RCo_CsI %d %d\n",VSN,iS,is);
      }
    }
    fclose(f);
}
 
void genera_VSNMAP_RCOIC(){
    FILE *f=fopen("VSNMAP_IC.dat","w");
    //for(int is=1;is<7;is++){
    for(int iS=1;iS<9;iS++){
	int VSN=2150+iS-1;
	//printf("%d RCo_Si %d %d\n",VSN,iS,is);
	fprintf(f,"%d RCo_IC %d %d\n",VSN,iS,0);
      }
    fclose(f);
}

void genera_VSNMAP_GARFCSIFW(){
    FILE *f=fopen("VSNMAP_GCSIF.dat","w");
    //for(int is=1;is<7;is++)    
    for(int iS=1;iS<25;iS++){
      for(int is=5;is<=8;is++){
	int VSN;
	if(iS<17){
	  int iB=3+2*((iS-1)>>1);
	  int ich=(is-1)%4;
	  if((iS%2)==0) ich+=4;
	  VSN=3000+10*iB+ich;
	}
	else{
	  int iB=3+2*((iS-17)>>1);
	  int ich=(is-1)%4;
	  if((iS%2)==0) ich+=4;
	  VSN=4000+10*iB+ich;
	}
	printf("CsI%d Sect%d VSN=%d\n",is,iS,VSN);
	//printf("%d RCo_Si %d %d\n",VSN,iS,is);
	fprintf(f,"%d Garf_CsI_F %d %d\n",VSN,iS,is);
      }
    }
    fclose(f);
}

TString usn[4]={"DR","UR","DL","UL"};

void genera_VSNMAP_GARFUSFW(){
    FILE *f=fopen("VSNMAP_GUSF.dat","w");
    //for(int is=1;is<7;is++)    
    for(int iS=1;iS<25;iS++){
      for(int is=0;is<4;is++){
	int VSN;
	if(iS<9){
	  int iB=11+2*((iS-1)>>1);
	  int ich=is;
	  if((iS%2)==0) ich+=4;
	  VSN=4000+10*iB+ich;
	}
	else{
	  int iB=3+2*((iS-9)>>1);
	  int ich=is;
	  if((iS%2)==0) ich+=4;
	  VSN=5000+10*iB+ich;
	}
	printf("uStrip %s Sect%d VSN=%d\n",usn[is].Data(),iS,VSN);
	//printf("%d RCo_Si %d %d\n",VSN,iS,is);
	fprintf(f,"%d Garf_uS_F %d %d\n",VSN,iS,is);
      }
    }
    fclose(f);
}


void genera_VSNMAP_GARFCSIBW(){
    FILE *f=fopen("VSNMAP_GCSIB.dat","w");
    //for(int is=1;is<7;is++)    
    for(int iS=3;iS<24;iS++){
      for(int is=1;is<=4;is++){
	int VSN;
	if(iS<19){
	  int iB=3+2*((iS-3)>>1);
	  int ich=(is-1)%4;
	  if((iS%2)==0) ich+=4;
	  VSN=8000+10*iB+ich;
	}
	else{
	  int iB=3+2*((iS-19)>>1);
	  int ich=(is-1)%4;
	  if((iS%2)==0) ich+=4;
	  VSN=7000+10*iB+ich;
	}
	printf("CsI%d Sect%d VSN=%d\n",is,iS,VSN);
	//printf("%d RCo_Si %d %d\n",VSN,iS,is);
	fprintf(f,"%d Garf_CsI_B %d %d\n",VSN,iS,is);
      }
    }
    fclose(f);
}

class Detector{
    bool use_memory;
    std::vector <int> Vsns;
    std::vector <Det_Pad*> thePads;
    std::vector <TString> GrNames;
    std::vector <int> GrFirst;
    std::vector <int> GrLast;
    std::vector <TH2F> GrHisto;
    std::vector <TCanvas *> GrCanvas;
    
public:
    Detector(bool has_memory=true){ 
    	use_memory=has_memory;     
    }
    
    ~Detector(){
      thePads.clear();
      GrNames.clear();
      GrCanvas.clear();
      GrHisto.clear();
      GrFirst.clear();
      GrLast.clear();
    }
    
    void AddGroup(TString GrName,TString GrFile,double Hlim){
	char tp[40];
	int vsn,sect,sub;
	FILE *f=fopen(GrFile.Data(),"r");
	if(f==NULL){
	  printf("Warning, group file not found\n");
	  return;
	}
	//Allocate new group
	int cg=GrNames.size();
	GrNames.push_back(GrName);
	GrFirst.push_back(thePads.size());
	GrCanvas.push_back(new TCanvas(GrName,GrName,800,600));
	GrCanvas[cg]->cd();
	printf("Canvas %d %p\n",cg,GrCanvas[cg]);
	TH2F ht=TH2F(GrName+"h",GrName+"h",2,-Hlim,Hlim,2,-Hlim,Hlim);
	ht.SetStats(kFALSE);
	ht.DrawClone();
	while(fscanf(f,"%d %s %d %d",&vsn,tp,&sect,&sub)>0){
	    Vsns.push_back(vsn);
	    thePads.push_back(new Det_Pad(TString(tp),sect,sub,cg,vsn,use_memory));
	    printf("Pad %lu %p\n",thePads.size(),thePads[thePads.size()-1]);
	    thePads[thePads.size()-1]->SetMaxValue(MEMORY/1000);	  
	    thePads[thePads.size()-1]->Draw("f");	  
	}   
	GrLast.push_back(thePads.size()-1);
	fclose(f);
    }
    
    void AddHit(int Vsn){
      if(!use_memory) return;
      for(int i=0;i<Vsns.size();i++){
	if(Vsns[i]==Vsn) thePads[i]->AddHit();
      }
    }
  
    void NewEvent(){
       if(!use_memory) return;
       for(int i=0;i<Vsns.size();i++){
	  thePads[i]->NewEvent();
	}
    }
  
    void Clear(){
	for(int i=0;i<Vsns.size();i++){
	   thePads[i]->Clear();
	}
    }
    
    void UpdateCount(int Vsn,double Value){
    	if(use_memory) return;
	for(int i=0;i<Vsns.size();i++){
		if(Vsns[i]==Vsn) thePads[i]->SetValue(Value);
      	}     
    }
    
    void NormalizeGroup(int igr){
	if(igr<0)return;
	if(igr>=GrFirst.size()) return;
	int i;
	int maxc=0;
	for(i=GrFirst[igr];i<=GrLast[igr];i++){
	    if(thePads[i]->Value>maxc) maxc=thePads[i]->Value;	  
	}
	for(int i=GrFirst[igr];i<=GrLast[igr];i++){
	     thePads[i]->SetMaxValue(maxc+1);
	     if(use_memory) thePads[i]->SetValue();
	     else thePads[i]->SetValue(thePads[i]->Value);
	}      
    }
    
    void UpdateCanvases(){
      
     // printf("Total pads=%zu\n",thePads.size());
      for(int i=0;i<GrNames.size();i++){
	NormalizeGroup(i);
	GrCanvas[i]->Modified();
	GrCanvas[i]->Update();
	//gClient->HandleInput();
      }  
    }
};

  
 
#endif
