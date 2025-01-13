#ifndef CP_H
#define CP_H

#include "Device.h"

//classe derivata che gestisce i dispositivi a Ciclo Prefissato
class CP : public Device{
    Time cycleDuration;

    public:
    CP(Id id, const std::string& n);

    Time getCycleDuration() const;
    
    //imposta l'orario d'inizio e di conseguenza anche di fine (in base al cycleDuration)
    std::string setTimerStart(Time t);

    //nei CP, quando si rimuove il timer, finiscono comunque il ciclo corrente
    void removeTimer();
    
    //restituisce false
    bool isM() const;
};

#endif