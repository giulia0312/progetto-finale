#include "HomeSystem.h"         //Errore perché manca CLASSE DEVICE, effettivamente senza quella non va un gazzo
#include "CP.h"
#include "M.h"
#include "Time.h"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>

using namespace std;

//** CLASSE EXCEPTION **, se necessaria per lanciare qualche eccezione particolare

//** CLASSE HOMESYSTEM **

/*Inizializzazione del Costruttore, si mette il limite massimo di potenza che si può asssorbire
rete, fornito in fase di inizializzazione del sistema, pari a 3,5 kW*/
HomeSystem::HomeSystem(const float maxPower)
    : POWER{maxPower} 
{
    //costruisco tutti i dispositivi
    devices.push_back(CP::CP(Device::Id LT, "Lavatrice"));    //Lavatrice
    devices.push_back(CP::CP(Device::Id LS, "Lavastoviglie"));    //Lavastoviglie
    devices.push_back(CP::CP(Device::Id TP, "Tapparelle"));    //Tapparelle
    devices.push_back(CP::CP(Device::Id FM, "Microonde"));    //Forno a microonde
    devices.push_back(CP::CP(Device::Id AS, "Asciugatrice"));    //Asciugatrice
    devices.push_back(CP::CP(Device::Id TV, "Televisore"));    //Televisore
    devices.push_back(M::M(Device::Id FV, "Fotovoltaico"));    //Impianto fotovoltaico
    devices.push_back(M::M(Device::Id TS, "Termostato"));    //Pompa di calora + Termostato
    devices.push_back(M::M(Device::Id SB, "Scaldabagno"));    //Scaldabagno
    devices.push_back(M::M(Device::Id FR, "Frigorifero"));    //Frigorifero
    
    currentPower = 0;
}

string HomeSystem::setOn(string name){
    try{
        ostringstream output;
        Device device = find(name);
        if(device.isActive()){
            return "The Device " + device.getName() + " is already On!";
        }
        device.turnOn(currentTime);
        currentPower += device.getPower();
        activeDevices.push_back(device);
        output << currentTime.formato() << " Device " << device.getName() << " is On";
        //Check if there's Power Overload
        if(powerOverload()){
            device.turnOff(currentTime);
            currentPower -= device.getPower();
            output << "\n" + currentTime.formato() << " Device " + device.getName() + " is Turned Off";
            removeActiveDevice(device);
        }
        return output.str();
    }
    catch(const exception& e){
        return "Device Not Found! Please Check the Name";
    }
}

string HomeSystem::setOff(string name){
    try{
        Device device = find(name);
        if(!device.isActive()){
            return "The Device " + device.getName() + " is already Off!";
        }
        device.turnOff(currentTime);
        currentPower -= device.getPower();
        removeActiveDevice(device); //removes a from activeDevices
        return currentTime.toString() + " Device " + device.getName() + " is Off";
    }
    catch(const exception& e){
        return "Device Not Found! Please Check the Name";
    }
}
                        
string HomeSystem::show(){
    string out;
    float energyAbsorbed = 0.0;
    float eneryConsumed = 0.0;
    for(Device device : devices){
        out += device.showStatus() << "\n"; //Adds the device's status
        if(device.getTotalPower() < 0)
            eneryConsumed += device.getTotalPower();
        else
            energyAbsorbed += device.getTotalPower();
        }

    out += "The System has produced till now: " + to_string(energyAbsorbed) + " kW\n";
    out += "The System has consumed till now: " + to_string(eneryConsumed) + " kW\n";
}                    
            
string HomeSystem::show(string name){
    try{
        Device device = find(name);
        return device.showStatus();
    }
    catch(const std::exception& e) {
        return "Device Not Found! Please Check the Name";
    }
}

string setTime(Time goToTime){ //??

}

string HomeSystem::setDeviceSchedule(string name, Time startTime, Time stopTime){ //MOLTO UNA BOZZA, SOLO IDEA
    try {
        // Trova il dispositivo per riferimento
        Device device = find(name);

        // Imposta l'orario di accensione
        device.setStartTime(startTime);

        std::ostringstream output;
        output << "Start time set for Device \"" << device.getName() << "\" at " << startTime.toString();

        // Se è fornito un orario di spegnimento, verifica il tipo del dispositivo
        if (stopTime.has_value()) {
            if (isM(device)) { // Controlla se è un dispositivo manuale
                device.setStopTime(stopTime.value());
                output << " and Stop time at " << stopTime.value().toString();
            } else {
                return "Error: Stop time is only available for manual devices!";
            }
        }

        return output.str();
    } catch (const std::exception& e) {
        return "Error: Device \"" + name + "\" not found! Please check the name.";
    }
}

string HomeSystem::remove(string name){
    try {
            Device device = find(name);
            device.removeTimer();
                return "Timer removed from " + device.getName();
    }
    catch (const std::exception& e) {
        return "Device Not Found! Please Check the Name";
    }
}

string HomeSystem::resetTime(){
    currentTime.reset();
    for(Device device : devices){
        //DA FARE
    }
}

string HomeSystem::resetTimers(){
    for(Device device : devices){
        device.removeTimer();
    }
    return "Removed All the Devices' Timers";
}

string HomeSystem::resetAll(){   
        currentTime.reset();
    for (Device device : devices) {
        device.get().turnOff();
    }
    return "All devices have been reset!";
}

//**FUNZIONI AUSILIARIE**
//Returns the device if i put the name as input
Device HomeSystem::find(string name){     //ritorna un oggeto di tipo device
    for(Device device : devices){
        if(device.getName() == name){
            return device;
        }
    }
    throw runtime_error("Device not found!");
}

//Calculates the Total Power
float HomeSystem::getTotalPower(){
    float totalPower = 0.0;
    for (Device device : devices) {
        if (device.isActive()) {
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


/*bool HomeSystem::isM(const Device& a){
    return dynamic_cast<const ManualDevice*>(&a) != nullptr; //non so come sia scritto nella classe Manual, da true se a è un oggetto manual, sennò false
}
/*bool HomeSystem::isM(const Device& a) const {
    return a.getType() == Device::DeviceType::Manual;
}*/
