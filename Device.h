#ifndef DEVICE_H
#define DEVICE_H

#include "MyTime.h"

#include <string>

// classe base astratta che gestisce i dispositivi generici
class Device
{
    bool isOn;
    
    protected:
    Time startTime;
    Time stopTime;
    Time timerStart;
    Time timerStop;
    std::string name;
    std::string ID;
    float power;

    public:
    // lista dei possibili ID per i dispositivi
    enum class Id {FV, TS, SB, FR, LT, LS, TP, FM, AS, TV};

    Device() = delete;
    // Costruttore dispositivo generico che richiede ID e nome del dispositivo
    Device(Id id, const std::string& n);

    std::string getName();
    std::string getID();
    float getPower();
    Time getStartTime();
    Time getStopTime();
    Time getTimerStart();
    Time getTimerStop();

    void setStartTime(Time t);
    void setStopTime(Time t);
    virtual std::string setTimerStart(Time t);

    //resetta il timer del dispositivo
    void removeTimer();

    // imposta il dispositivo su "acceso", dato l'orario corrente
    void turnOn(Time t);
    // imposta il dispositivo su "spento", dato l'orario corrente
    void turnOff(Time t);

    // controlla se il dispositivo è acceso o spento
    bool is_on();
    // restituisce true se il dispositivo è Manuale, false se a Ciclo Prefissato
    virtual bool isM() = 0;
};

//restituisce true se il nome del dispositivo esiste
bool isValid(std::string& name);
//restituisce true se il nome del dispoitivo corrisponde a uno Manuale
bool isM(std::string& name);

#endif // DEVICE_H