#ifndef DEVICE_H
#define DEVICE_H

#include "Time.h"

#include <string>

// classe base che gestisce i dispositivi
class Device
{
    bool isOn;
    
    protected:
    Time startTime;
    Time stopTime;
    std::string name;
    std::string ID;
    float power;

    public:
    // lista dei possibili ID per i dispositivi
    enum class Id
    {
        FV,
        TS,
        SB,
        FR,
        LT,
        LS,
        TP,
        FM,
        AS,
        TV
    };

    Device() = delete;
    // Costruttore dispositivo generico che richiede il nome del dispositivo
    Device(Id id, const std::string& n);

    std::string getName();
    std::string getID();
    float getPower();

    virtual void setStartTime(Time t);

    virtual void removeTimer() = 0;

    // imposta il dispositivo su "acceso"
    void turnOn();
    // imposta il dispositivo su "spento"
    void turnOff();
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