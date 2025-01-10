#include "HomeSystem.h"        
#include "Device.h"
#include "CP.h"
#include "M.h"
#include "Time.h"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <vector>

using namespace std;

// ** CLASSE HOMESYSTEM **

/*Inizializzazione del Costruttore, si mette il limite massimo di potenza che si può asssorbire
rete, fornito in fase di inizializzazione del sistema, pari a 3,5 kW*/
HomeSystem::HomeSystem(const float maxPower)
    : POWER(maxPower), currentPower(0)  
    
{
    vector<M> manualDevices;
    vector<CP> cpDevices;

    manualDevices = {
        M(Device::Id::FV, "Fotovoltaico"),
        M(Device::Id::FR, "Frigorifero"),
        M(Device::Id::TS, "Pompa di calore con termostato"),
        M(Device::Id::SB, "Scaldabagno")
    };

    cpDevices = {
        CP(Device::Id::AS, "Asciugatrice"),
        CP(Device::Id::LT, "Lavatrice"),
        CP(Device::Id::LS, "Lavastoviglie"),
        CP(Device::Id::FM, "Microonde"),
        CP(Device::Id::TP, "Tapparelle"),
        CP(Device::Id::TV, "Televisore")
    };
}

string HomeSystem::setOn(string name){
    try{
        // Cerca nei dispositivi M
        for (M m : manualDevices){
            ostringstream output;
            if (m.getName() == name){
                if (m.is_on()) {
                    return "Il dispositivo \"" + m.getName() + "\" è già acceso!";
                }
                m.turnOn(currentTime);
                activeM.push_back(m);
                currentPower += m.getPower();

                if (powerOverload()){
                    m.turnOff();
                    currentPower -= m.getPower();
                    output << "\n" + currentTime.getCurrentTime() << "Il dispositivo " + m.getName() + " è stato spento";
                    removeActiveM(m);
                }
                return "Il dispositivo \"" + name + "\" è stato acceso.";
            }
        }
        // Cerca nei dispositivi CP
        for (CP cp : cpDevices){
            ostringstream output;
            if (cp.getName() == name){
                if (cp.is_on()){
                    return "Il dispositivo \"" + cp.getName() + "\" è già acceso!";
                }
                cp.turnOn(currentTime);
                activeCP.push_back(cp);
                currentPower += cp.getPower();
                if (powerOverload()){
                    cp.turnOff();
                    currentPower -= cp.getPower();
                    output << "\n" + currentTime.getCurrentTime() << "Il dispositivo " + cp.getName() + " è stato spento";
                    activeCP.pop_back(); //serve davvero removeActive, non basta fare pop_back(), domani chiedo
                }
                return "Il dispositivo \"" + name + "\" è stato acceso.";
            }
        }

    }
    catch (const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string HomeSystem::setOff(string name){
    try{
        // Cerca nei dispositivi M
        for (M m : activeM){
            ostringstream output;
            if (m.getName() == name){
                if(!m.is_on()){
                return "Il dispositivo " + m.getName() + " è già spento!";
            }
            m.turnOff();
            currentPower -= m.getPower();
            removeActiveM(m); //removes a from activeDevices
            return currentTime.getCurrentTime() + "Il dispositivo " + m.getName() + " è spento";
            }

        }
        // Cerca nei dispositivi CP
        for (CP cp : activeCP){
            ostringstream output;
            if (cp.getName() == name){
                if (!cp.is_on()){
                return "Il dispositivo " + cp.getName() + " è già spento!";
            }
            cp.turnOff();
            currentPower -= cp.getPower();
            removeActiveCP(cp); //removes a from activeDevices
            return currentTime.getCurrentTime() + "Il dispositivo " + cp.getName() + " è spento";
            }
            
        }
    }
    catch (const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}
                        
string HomeSystem::show(){
    ostringstream output;
    float energyProduced = 0.0;
    float energyConsumed = 0.0;

    output << "Dispositivi Manuali: \n";
    for (M m : manualDevices){
        output << "Dispositivo: " << m.getName() + " ";
        output << "Stato: "  << (m.is_on() ? "Attivo" : "Inattivo") << " ";
        output << "Potenza: " << m.getPower() << " kW";
        
        if (m.getPower() < 0 & m.is_on()){
                    energyConsumed += m.getPower()*; 
            }
            else{
                if (m.is_on()){
                    energyConsumed += device.getPower()*(stopTime - startTime);
                }
            }else{
            if (!device.isM()){//sottraggo currenttime e setontime
                energyAbsorbed += getTotalPower()*(device.getCycleDuration()).toInt();
                }
        }
    }
    output << "Dispositivi a Ciclo Programmato: \n";
    for (CP cp : cpDevices){
        output << "Dispositivo: " << cp.getName() + " ";
        output << "Stato: "  << (cp.is_on() ? "Attivo" : "Inattivo") << " ";
        output << "Potenza: " << cp.getPower() << " kW";            
        
        if (cp.getPower() < 0 & cp.is_on()){ //CHIEDERE DELL'&
            energyConsumed += cp.getPower()*(cp.getCycleDuration()).toInt();
        }
        else{
            energyProduced += cp.getPower();
        }    
    }
       
    output << "\nIl sistema ha prodotto fino ad adesso: " << to_string(energyProduced) << " kW";
    output << "\nIl sistema ha consumato fino ad adesso: " << to_string(energyConsumed) << " kW\n";

    return output.str();
}                    
            
string HomeSystem::show(string name){
    try{
        // Cerca nei dispositivi M
        ostringstream output;
        for (M m : manualDevices){
            if(m.getName() == name){
                output << "Dispositivo: " << m.getName() << " ";
                output << "Stato: " << (m.is_on() ? "Attivo" : "Inattivo") << " ";
                output << "Potenza: " << m.getPower() << " kW";
                /*if (m.hasTimer()) {
                    output << "Timer Start: " << m.getStartTime().toString() << "\n";
                    output << "Timer Stop: " << m.getStopTime().toString() << "\n";
                } else {
                    output << "Timer: Non impostato\n";
                }*/
               return output.str();
            }
        }
        // Cerca nei dispositivi CP
        for (CP cp : cpDevices){
            ostringstream output;
            if(cp.getName() == name){
                output << "Dispositivo: " << cp.getName() << " ";
                output << "Stato: " << (cp.is_on() ? "Attivo" : "Inattivo") << " ";
                output << "Potenza: " << cp.getPower() << " kW";
                /*if (cp.hasTimer()) {
                    output << "Durata Ciclo: " << cp.getCycleDuration().toString() << "\n";
                } else {
                    output << "Timer: Non impostato\n";
                }*/
                return output.str();
            }
        }
    }
    catch (const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string setTime(Time goTime){ //?????????????
 /*Implemento con un while alla fine  ??? */
}

string HomeSystem::setTime(string name, Time startTime, Time stopTime){ //DA CONTROLLARE LA FUNZIONE, NON SONO SICURA
    try{
        Device device = find(name);         // Trova il dispositivo per riferimento
        device.setStartTime(startTime);     // Imposta l'orario di accensione

        std::ostringstream output;
        output << "L'orario di inizio impostato per il dispositivo \"" << device.getName() << "\" è alle " << startTime.getCurrentTime(); 

        if (device.isM()) {     // Controlla se è un dispositivo manuale
            device.setStopTime(stopTime);
            output << " e lo stop time è alle  " << stopTime.getCurrentTime(); //funzione getter del tempo senza richiedere dei parametri
        }
        else {
            return "Errore: Il dispositivo inserito non è tra quelli manual!";
        }
        return output.str();
    }
    catch (const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string HomeSystem::remove(string name){
    try{
        for (M m : manualDevices){
            if (m.getName() == name){
                m.removeTimer();
                return "Timer rimosso dal dispositivo manuale \"" + m.getName() + "\n";
            }
        }
        for (CP cp : cpDevices){
            if (cp.getName() == name){
                cp.removeTimer();
                return "Timer rimosso dal dispositivo manuale \"" + cp.getName() + "\n";
            }
        }
    }
    catch (const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string HomeSystem::resetTime(){
    currentTime.reset();
    for (M m : manualDevices){ //chiedere se va bene il vettore manualDevices, o activemanualDevice
        if (m.is_on()){
            m.turnOff();
        }
    }
    for (CP cp : cpDevices){
        if (cp.is_on()) {
            cp.turnOff();
        }
    }

    return "Orario resettato a 00:00 e tutti i dispositivi sono stati spenti.";
}

string HomeSystem::resetTimers(){
    for (M device : manualDevices){
        device.removeTimer();
    }
    for (CP device : cpDevices){
        device.removeTimer();
    }

    return "Tutti i timer sono stati rimossi.";
}

string HomeSystem::resetAll(){ 
    resetTime();
    resetTimers();

    return "Tutti i dispositivi sono stati resettati!";
}

// **FUNZIONI AUSILIARIE**
//Funzione che se metto un nome come input, ritorna il dispositivo manuale
M HomeSystem::findM(string name){
    try{
        if (isValid(name) && isM(name)){
            for (M m : manualDevices){
                if (m.getName() == name)
                    return m;
            }
        }
    }
    catch (const exception& e){
        cerr << e.what();
    }
}

//Funzione che se metto un nome come input, ritorna il dispositivo cp
CP HomeSystem::findCP(std::string name){
    try{
        if (isValid(name) && !isM(name)){
            for(CP cp : cpDevices){
                if(cp.getName() == name)
                    return cp;
            }
        }
    }
    catch (const invalid_argument& e){
        cerr << e.what();
    }
}

//Funzione che calcola la potenza totale
float HomeSystem::getTotalPower(){
    float totalPower = 0.0;
    for (M m : activeM){
        if (m.is_on()){
            totalPower += m.getPower();
        }
    }
    for (CP cp : activeCP){
        if (cp.is_on()){
            totalPower += cp.getPower();
        }
    }

    return totalPower;
}

//Funzione che calcola se c'è un overload della potenza
bool HomeSystem::powerOverload(){
    return fabs(currentPower) > POWER; //true if there's overload, false if there isn't
}

//Funzione che rimuove un dispositivo manuale dal vettore dei dispositivi manuali attivi
void HomeSystem::removeActiveM(M m){
    for (size_t i = 0; i < activeManual.size(); ++i){
        if (activeManual[i].getName() == m.getName()){
            activeManual.erase(activeManual.begin() + i);
            return;
        }
    }
}

//Funzione che rimuove un dispositivo cp del vettore dei dispositivi cp attivi
void HomeSystem::removeActiveCP(CP cp){
    for (size_t i = 0; i < activeCP.size(); ++i){
        if (activeCP[i].getName() == cp.getName()){
            activeCP.erase(activeCP.begin() + i);
            return;
        }
    }
}

/*
// Imposta un timer di accensione/spegnimento
void HomeSystem::setDeviceTimer(const std::string& deviceName, const std::string& start, const std::string& stop) {
    validateTimeFormat(start);
    if (!stop.empty()) validateTimeFormat(stop);

    for (auto& device : devices) {
        if (device.get().getName() == deviceName) {
            std::cout << "[LOG] Timer set for " << deviceName << " from " << start;
            if (!stop.empty()) std::cout << " to " << stop;
            std::cout << ".\n";
            return;
        }
    }
    throw std::invalid_argument("Device not found: " + deviceName);
}

// Imposta un nuovo orario e simula il programma giornaliero
void Time::setTime(int h, int min) {

    if (!checkTime(h, min)) {
        throw std::invalid_argument("Orario non valido");
    }
    if (!isFutureTime(h, min)) {
        throw std::invalid_argument("L'orario deve essere nel futuro");
    }

    // Simula il passaggio del tempo e aggiorna l'orario
    simulateDay(h, min);        //non è stata implementata

    // Aggiorna l'orario corrente
    ora = h;
    minuti = min;
    currentTime = formato(ora, minuti);
}

*/
