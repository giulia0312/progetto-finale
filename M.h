#ifndef M_H
#define M_H

#include "Device.h"

//classe derivata che gestisce i dispositivi Manuali
class M : public Device{
    Time stopTime;

    public:
    M(Id id, const std::string& n);
    
    void setStopTime(Clock t);

    void removeTimer();

    bool isM();
};

#endif
