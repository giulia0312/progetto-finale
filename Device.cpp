#include "Device.h"

#include <iostream>
#include <stdexcept>

Device::Device(Id id, const std::string& n){
    name = n;
    isOn = false;
}

std::string Device::getName() const{
    return name;
}
std::string Device::getID() const{
    return ID;
}
float Device::getPower() const{
    return power;
}
Time Device::getStartTime() const{
    return startTime;
}
Time Device::getStopTime() const{
    return stopTime;
}
Time Device::getTimerStart() const{
    return timerStart;
}
Time Device::getTimerStop() const{
    return timerStop;
}

void Device::setStartTime(Time t){
    startTime = t;
}
void Device::setStopTime(Time t){
    stopTime = t;
}
std::string Device::setTimerStart(Time t){
    timerStart = t;
    startTime = t;

    return "Impostato un timer di accensione per il dispositivo '" + getName() + "' alle " + t.print();
}

void Device::removeTimer(){
    timerStart.reset();
    timerStop.reset();

    if(is_on()){
        stopTime = Time(23, 59);
    }
    else{
        startTime = Time(0, 0);
        stopTime = Time(0, 0);
    }
}

void Device::turnOn(Time t){
    isOn = true;
    setStartTime(t);
}
void Device::turnOff(Time t){
    isOn = false;
    setStopTime(t);
}
bool Device::is_on() const{
    return isOn;
}

bool isValid(std::string& name){
    if(
        name == "Lavatrice" || name == "Lavastoviglie" || name == "Tapparelle" ||
        name == "Microonde" || name == "Asciugatrice" || name == "Televisore" ||
        name == "Fotovoltaico" || name == "Termostato" || name == "Scaldabagno" ||
        name == "Frigorifero"
    )
        return true;
    else{
        throw std::invalid_argument("Il nome del dispositivo non esiste.\n");
        return false;
    }
}
bool isM(std::string& name){
    try{
        if(isValid(name)){
        if(
            name == "Fotovoltaico" || name == "Termostato" ||
            name == "Scaldabagno" || name == "Frigorifero"
        )
            return true;
        else if(
            name == "Lavatrice" || name == "Lavastoviglie" || name == "Tapparelle" ||
            name == "Microonde" || name == "Asciugatrice" || name == "Televisore"
        )
            return false;
        }   
    }
    catch(std::invalid_argument& e){
        std::cerr << e.what();
    }
}