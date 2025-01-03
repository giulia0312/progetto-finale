#ifndef DEVICE_H
#define DEVICE_H

#include "Clock.h"

#include <string>

//classe base che gestisce i dispositivi
class Device{
    bool isOn;
    Clock startTime;

    protected:
    std::string name;
    std::string ID;
    double energy;

    public:
    //lista dei possibili ID per i dispositivi
    enum class Id {FV, TS, SB, FR, LT, LS, TP, FM, AS, TV};
    
    Device() = delete;
    //Costruttore dispositivo generico che richiede il nome del dispositivo
    Device(Id id, const std::string& n);

    std::string getName();
    std::string getID();
    double getEnergy();

    void setStartTime(Clock t);

    virtual void removeTimer() = 0;

    //imposta il dispositivo su "acceso"
    void turnOn();
    //imposta il dispositivo su "spento"
    void turnOff();
    //controlla se il dispositivo è acceso o spento
    bool is_on();
    //restituisce true se il dispositivo è Manuale, false se a Ciclo Prefissato
    virtual bool isM() = 0;

    //mostra la produzione/consumo energetico di uno specifico dispositivo, dato il nome
    //std::string showStatus(std::string& n);
};

#endif //DEVICE_H