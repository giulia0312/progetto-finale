#include "Device.h"

Device::Device(Id id, const std::string& n){
    name = n;
}

std::string Device::getName(){
    return name;
}
std::string Device::getID(){
    return ID;
}
float Device::getPower(){
    return energy;
}

std::string Device::setStartTime(Time t){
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
    return false;
}
