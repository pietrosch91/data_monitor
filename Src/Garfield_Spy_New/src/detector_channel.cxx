#include "detector_channel.h"
#include "pad_utils.h"

detector_channel::detector_channel(std::string line){
    value=0;
    std::istringstream iss(line);
    char type[100];
    iss>>type>>vsn>>type;
    if(!strcmp(type,"ring")){
        double t,dt,f,df;
        iss>>t>>dt>>f>>df;
        GenerateRing(pad,t,dt,f,df);
        double xc=t*cos(f/57.2958);
        double yc=t*sin(f/57.2958);
        txt.SetText(xc,yc,"");
        txt.SetTextAlign(22);
        txt.SetTextSize(0.02);
        txt.SetTextAngle(f-90);
    }
    else if(!strcmp(type,"trapeze")){
        double t,dt,f,df;
        iss>>t>>dt>>f>>df;
        GenerateTrapeze(pad,t,dt,f,df);
        double Rc=t+dt/2;
        double phic=f+df/2;
//         double phirot=f-90;
        double xc=Rc*cos(phic/57.2958);
        double yc=Rc*sin(phic/57.2958);
        txt.SetText(xc,yc,"");
        txt.SetTextAlign(22);
        txt.SetTextSize(0.02);
        txt.SetTextAngle(f-90);
    }
    else if(!strcmp(type,"rect")){
        double cx,cy,dx,dy;
        iss>>cx>>cy>>dx>>dy;
        GenerateRect(pad,cx,cy,dx,dy);
        txt.SetText(cx,cy,"");
        txt.SetTextAlign(22);
        txt.SetTextSize(0.02);
    }
    printf("Finished detector build\n");
}

detector_channel::~detector_channel(){
    printf("Entro in destructor\n");
}

void detector_channel::setValue(double v){
    value=v;
}

void detector_channel::incValue(double v){
    setValue(value+v);
}

void detector_channel::Draw(Option_t *option){
    pad.Draw(option);
    txt.Draw();
}

uint16_t detector_channel::get_vsn(){
    return vsn;
}

void detector_channel::update(){
    if(value==0){
         txt.SetText(txt.GetX(),txt.GetY(),"");
    }
    else{
        char t[10];
        sprintf(t,"%.2lf",value);
        txt.SetText(txt.GetX(),txt.GetY(),t);
    }
}

