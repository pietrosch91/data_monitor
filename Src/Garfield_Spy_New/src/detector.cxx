#include "detector.h"

detector::~detector(){
     printf("Destroying detector\n");
      for(int i=0;i<channels.size();i++) delete channels[i];
}

detector::detector(const char* file) : plotc(file,file,400,400) {
    std::ifstream ifs(file);
    std::string ll;
    getline(ifs,ll);
    ifs>>name;
    printf("Detector = %s\n",name.c_str());
    double xmin,xmax,ymin,ymax;
    ifs>>xmin>>xmax>>ymin>>ymax;
    plotc.SetTitle(name.c_str());
//     =new TCanvas(TString(name)+"_c",name.c_str(),800,600);
    bghisto=TH2I(TString(name)+"_h",name.c_str(),2,xmin,xmax,2,ymin,ymax);
    channels.reserve(100);
    getline(ifs,ll);
    while(getline(ifs,ll)){
       if(ll.empty()) continue;
       if(ll[0]=='#') continue;
       if(ll[0]==' ') continue;
       printf("Creo Channel da %s\n",ll.c_str());
       channels.push_back(new detector_channel(ll));
       printf("dopo push\n");
    }
    printf("Sono fuori\n");
    plotc.cd();
    bghisto.SetStats(kFALSE);
    bghisto.DrawClone();
    for(int i=0;i<channels.size();i++){
        channels[i]->Draw("f");
        channels[i]->Draw();
    }
}

void detector::update(){
    for(int i=0;i<channels.size();i++) channels[i]->update();
    plotc.Modified();
    plotc.Update();
//     printf("%s\n",plotc.GetTitle());
}


void detector::fillmap(std::map<uint16_t,detector_channel*> &mp){
    for(int i=0;i<channels.size();i++){
        mp[channels[i]->get_vsn()]=channels[i];
    }
}
