#ifndef __MONITOR_CHANNEL
#define __MONITOR_CHANNEL

#define NDATA_PER_CHANNEL 20
#include <cstdint>
#include "monitor_calibrator.h"


struct monitor_channel_calibrator{
    monitor_var_calibrator calibs[NDATA_PER_CHANNEL];
};


class monitor_channel{
private:
    int32_t channel_id;
    int8_t ndata=0;
    double parsed_data[NDATA_PER_CHANNEL];

public:
    monitor_channel();
    void reset();

    void set_channel(int32_t _id);
    int32_t get_channel() const;

//     void calibrate(monitor_channel_calibrator* mycal);

    bool push_data(double v);
    double operator[](uint16_t ind) const;
    double get(uint16_t ind) const;

};

#endif
