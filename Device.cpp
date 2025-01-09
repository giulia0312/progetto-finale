#include "Device.h"

#include <iostream>

Device::Device(Id id, const std::string& n){
    name = n;
    isOn = false;
}

std::string Device::getName(){
    return name;
}
std::string Device::getID(){
    return ID;
}
float Device::getPower(){
    return power;
}

void Device::setStartTime(Time t){
    startTime = t;
}

void Device::turnOn(){
    isOn = true;
}
void Device::turnOff(){
    isOn = false;
}
bool Device::is_on(){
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
        throw std::invalid_argument("Il nome del dispositivo non esiste.");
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