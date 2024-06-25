#include "monitor_calibrator.h"
#include <cstdio>

bool monitor_var_calibrator::set(double _m,double _q){
    bool res=false;
    if(!is_set) res=true;
    is_set=true;
    if(_m!=m) res=true;
    m=_m;
    if(_q!=q) res=true;
    q=_q;
    return res;
}

void monitor_var_calibrator::reset(){
    is_set=false;
}

double monitor_var_calibrator::calibrate(double v) const{
    if(!is_set) return v;
//     printf("calibrating %lf\n",v);
    return m*v+q;
}





