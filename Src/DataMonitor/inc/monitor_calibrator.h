#ifndef _MONITOR_CALIBRATOR
#define _MONITOR_CALIBRATOR

class monitor_var_calibrator{
    bool is_set=false;
    double m=1;
    double q=0;

public:
    bool set(double _m,double _q);
    void reset();
    double calibrate(double v) const;
};


#endif
