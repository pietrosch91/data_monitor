#include "detector_set.h"



detector_set::detector_set(){
    vsnmap=std::map<uint16_t,detector_channel*>();
    detectors=std::vector<detector*>(0);
}

void detector_set::setValue(uint16_t vsn,double value){
    try{
        detector_channel *chan=vsnmap.at(vsn);
        if(chan!=nullptr) chan->setValue(value);
    }catch(std::out_of_range &e){
    }
}

void detector_set::update(){
    for(int i=0;i<detectors.size();i++) detectors[i]->update();
}

void detector_set::loadDetector(const char* f){
    printf("Inizio Load Detector %s\n",f);
    detectors.push_back(new detector(f));
    printf("Aggiorno Mappa\n");
    detectors[detectors.size()-1]->fillmap(vsnmap);
}

detector_set::~detector_set(){
    for(int i=0;i<detectors.size();i++) delete detectors[i];
}

void detector_set::loadDetector(std::string f){
    loadDetector(f.c_str());
}
