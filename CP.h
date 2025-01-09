#ifndef CP_H
#define CP_H

#include "Device.h"

//classe derivata che gestisce i dispositivi a Ciclo Prefissato
class CP : public Device{
    Time cycleDuration;

    public:
    CP(Id id, const std::string& n);

    Time getCycleDuration();
    
    //imposta l'orario d'inizio e di conseguenza anche di fine (in base al cycleDuration)
    void setStartTime(Time t);
    
    void removeTimer();

    bool isM();
};

#endif