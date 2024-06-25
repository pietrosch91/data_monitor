#ifndef __MONITOR_HISTO_STATUS
#define __MONITOR_HISTO_STATUS


#include <TH1.h>
#include <TPad.h>
#include <TROOT.h>

struct monitor_axis_status{
    int bin_inf;
    int bin_sup;
    int is_log;
};



class monitor_histo_status{
public:
    monitor_axis_status X;
    monitor_axis_status Y;
    monitor_axis_status Z;

    void store(TH1* src_h,TPad* src_p=nullptr);
    void restore(TH1* dest_h,TPad* dest_p=nullptr);
};
#endif
