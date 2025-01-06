#ifndef DEVICE_H
#define DEVICE_H

#include "Time.h"

#include <string>

//classe base che gestisce i dispositivi
class Device{
    bool isOn;
    Time startTime;
    float totalPower;

    protected:
    std::string name;
    std::string ID;
    float energy;

    public:
    //lista dei possibili ID per i dispositivi
    enum class Id 
    {
        AS, 
        FV,
        FR,
        LT,
        LS,
        FM,
        TS,
        SB,
        TP,
        TV
    };
    
    Device() = delete;
    //Costruttore dispositivo generico che richiede il nome del dispositivo
    Device(Id id, const std::string& n);

    std::string getName();
    std::string getID();
    float getPower();

    std::string setStartTime(Time t);
    std::string setStopTime(Time t);

    virtual void removeTimer();

    //imposta il dispositivo su "acceso"
    void turnOn();
    //imposta il dispositivo su "spento"
    void turnOff();
    //controlla se il dispositivo è acceso o spento
    bool is_on();
    //restituisce true se il dispositivo è Manuale, false se a Ciclo Prefissato
    virtual bool isM();

    //resetta la potenza totale accumulata durante la giornata
    void resetTotalPower(){
        totalPower = 0.0;
    }
};

//restituisce true se il nome del dispositivo esiste
bool isValid(std::string& name);

#endif //DEVICE_H
