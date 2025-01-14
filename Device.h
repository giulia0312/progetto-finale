//AUTRICE: Tamburrano Giulia, 2101755

#ifndef DEVICE_H
#define DEVICE_H

#include "MyTime.h"

#include <string>

// classe base astratta che gestisce i dispositivi generici
class Device{
    bool isOn;
    
    protected:
    Time startTime = Time(0, 0);
    Time stopTime = Time(0, 0);
    Time timerStart;
    Time timerStop;
    std::string name;
    std::string ID;
    float power;    //potenza prodotta/consumata in un'ora (kWh)
    float actualPower;  //potenza prodotta/consumata da un dispositivo fino al momento corrente

    public:
    // lista dei possibili ID per i dispositivi
    enum class Id {FV, TS, SB, FR, LT, LS, TP, FM, AS, TV};

    Device() = delete;  //costruttore di default disabilitato
    // Costruttore dispositivo generico che richiede ID e nome del dispositivo
    Device(Id id, const std::string& n);

    std::string getName() const;
    std::string getID() const;
    float getPower() const;
    float getActualPower() const;
    Time getStartTime() const;
    Time getStopTime() const;
    Time getTimerStart() const;
    Time getTimerStop() const;

    virtual void setStartTime(Time t);
    void setStopTime(Time t);
    virtual std::string setTimerStart(Time t);

    //aggiunge la potenza consumata/prodotta in un minuto dal dispositivo
    void addActualPower();
    //riporta la potenza consumata in tutta la giornata a zero
    void resetActualPower();

    //resetta il timer del dispositivo
    virtual void removeTimer();

    // imposta il dispositivo su "acceso", dato l'orario corrente
    void turnOn(Time t);
    // imposta il dispositivo su "spento", dato l'orario corrente
    void turnOff(Time t);

    // controlla se il dispositivo è acceso o spento
    bool is_on() const;
    // restituisce true se il dispositivo è Manuale, false se a Ciclo Prefissato
    virtual bool isM() const = 0;
};

//restituisce true se il nome del dispositivo esiste
bool isValid(std::string& name);
//restituisce true se il nome del dispoitivo corrisponde a uno Manuale
bool isM(std::string& name);

#endif // DEVICE_H