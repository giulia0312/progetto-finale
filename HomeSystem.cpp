#include "HomeSystem.h"

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <vector>

using namespace std;

// ** CLASSE EXCEPTION **, se necessaria per lanciare qualche eccezione particolare

// ** CLASSE HOMESYSTEM **

/*Inizializzazione del Costruttore, si mette il limite massimo di potenza che si può assorbire rete, 
fornito in fase di inizializzazione del sistema, pari a 3,5 kW*/
HomeSystem::HomeSystem(const float maxPower)
    : POWER{maxPower} 
    
{
    //Costruzione di tutti i dispositivi
    devices.push_back(Device(Device::Id::AS, "Asciugatrice"));                          //Asciugatrice
    devices.push_back(Device(Device::Id::FV, "Fotovoltaico"));                          //Impianto fotovoltaico
    devices.push_back(Device(Device::Id::FR, "Frigorifero"));                           //Frigorifero
    devices.push_back(Device(Device::Id::LT, "Lavatrice"));                             //Lavatrice
    devices.push_back(Device(Device::Id::LS, "Lavastoviglie"));                         //Lavastoviglie
    devices.push_back(Device(Device::Id::FM, "Microonde"));                             //Forno a microonde
    devices.push_back(Device(Device::Id::TS, "Pompa di calore con termostato"));        //Pompa di calora + Termostato
    devices.push_back(Device(Device::Id::SB, "Scaldabagno"));                           //Scaldabagno
    devices.push_back(Device(Device::Id::TP, "Tapparelle"));                            //Tapparelle
    devices.push_back(Device(Device::Id::TV, "Televisore"));                            //Televisore

    currentPower = 0;
}

string HomeSystem::setOn(string name){
    try{
        ostringstream output;
        Device device = find(name);
        if(device.is_on()){
            return "Il dispositivo " + device.getName() + " è già acceso!";
        }
        device.turnOn();
        currentPower += device.getPower();
        activeDevices.push_back(device);
        output << currentTime.getCurrentTime() << "Il dispositivo " << device.getName() << " è acceso"; //ora e minuto dentro formato ???????
        //Check if there's Power Overload
        if(powerOverload()){ 
            device.turnOff();
            currentPower -= device.getPower();
            output << "\n" + currentTime.getCurrentTime() << "Il dispositivo " + device.getName() + " è stato spento";
            removeActiveDevice(device);
        }
        return output.str();
    }
    catch(const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string HomeSystem::setOff(string name){
    try{
        Device device = find(name);
        if(!device.is_on()){
            return "Il dispositivo " + device.getName() + " è già spento!";
        }
        device.turnOff();
        currentPower -= device.getPower();
        removeActiveDevice(device); //removes a from activeDevices
        return currentTime.getCurrentTime() + "Il dispositivo " + device.getName() + " è spento";
    }
    catch(const exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}
                        
string HomeSystem::show(){
    ostringstream output;
    float energyAbsorbed = 0.0;
    float eneryConsumed = 0.0;

    for(Device device : devices){
        output << "Dispositivo: " << device.getName() + " ";
        output << "Stato: "  << (device.is_on() ? "Attivo" : "Inattivo") << " ";
        output << "Potenza: " << to_string(device.getPower()) << " kW";
        if(getTotalPower() < 0)
            eneryConsumed += getTotalPower();
        else
            energyAbsorbed += getTotalPower();
        }
    output << "\nIl sistema ha prodotto fino ad adesso: " << to_string(energyAbsorbed) << " kW";
    output << "\nIl sistema ha consumato fino ad adesso: " << to_string(eneryConsumed) << " kW\n";

    return output.str();
}                    
            
string HomeSystem::show(string name){
    try{
        Device device = find(name);
        ostringstream output;
        output << "Dispositivo: " << device.getName() << " ";
        output << "Stato: " << (device.is_on() ? "Active" : "Inactive") << " ";
        output << "Potenza: " << device.getPower() << " kW";
        return output.str();
    }
    catch(const exception& e) {
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string setTime(Time goToTime){  //?????????????

}

string HomeSystem::setDeviceSchedule(string name, Time startTime, Time stopTime){ //DA CONTROLLARE LA FUNZIONE, NON SONO SICURA
    try {
        Device device = find(name);         // Trova il dispositivo per riferimento
        device.setStartTime(startTime);     // Imposta l'orario di accensione

        std::ostringstream output;
        output << "L'orario di inizio impostato per il dispositivo \"" << device.getName() << "\" è alle " << startTime.getTime(); 

        if (device.isM()) {     // Controlla se è un dispositivo manuale
            device.setStopTime(stopTime);
            output << " e lo stop time è alle  " << stopTime.getTime(); //funzione getter del tempo senza richiedere dei parametri
        } else {
            return "Errore: Il dispositivo inserito non è tra quelli Manual!";
        }
        return output.str();
    }
    catch (const invalid_argument& e) {
        return "Dispositivo non trovato! Inserire il nome corretto" + string(e.what());
    }

}

string HomeSystem::remove(string name){
    try {
            Device device = find(name);
            device.removeTimer();
                return "Timer rimosso da " + device.getName();
    }
    catch (const exception& e) {
        return "Dispositivo non trovato! Inserire il nome corretto";
    }
}

string HomeSystem::resetTime(){
    currentTime.reset();
    for(Device device : devices){
            device.turnOff();
            device.resetTotalPower();
    }
    return "L'ora del sistema è stata riportata a 00:00, e tutti i dispositivi sono stati riportati al loro stato iniziale";
}

string HomeSystem::resetTimers(){
    for(Device device : devices){
        device.removeTimer();
    }
    return "Tutti i timer dei dispositivi sono stati rimossi!";
}

string HomeSystem::resetAll(){ 
    resetTime();
    resetTimers();

    return "Tutti i dispositivi sono stati resettati!";
}

//resetta Time
void HomeSystem::reset(){
    currentTime.setH(0);
    currentTime.setMin(0);
}

// **FUNZIONI AUSILIARIE**
//Returns the device if i put the name as input
Device HomeSystem::find(string name){     //ritorna un oggetto di tipo device
    for(Device device : devices){
        if(device.getName() == name){
            return device;
        }
    }
    throw runtime_error("Dispositivo non trovato");
}

//Calculates the Total Power
float HomeSystem::getTotalPower(){
    float totalPower = 0.0;
    for (Device device : devices) {
        if (device.is_on()) {
            totalPower += device.getPower();
        }
    }
    return totalPower;
}

bool HomeSystem::powerOverload(){
    return fabs(currentPower) > POWER; //true if there's overload, false if there isn't
}

void HomeSystem::removeActiveDevice(Device device) {
    for (size_t i = 0; i < activeDevices.size(); ++i) {
        if (activeDevices[i].getName() == device.getName()) {
            activeDevices.erase(activeDevices.begin() + i);
            return;
        }
    }
}
