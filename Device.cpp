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
double Device::getEnergy(){
    return energy;
}

void Device::setStartTime(Clock t){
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

/*
std::string showStatus(std::string& n){
    std::string s = "Il dispositivo " + n + " ha consumato " + std::to_string(getEnergy());
}
*/