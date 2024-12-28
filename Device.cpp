#include "Device.h"

//COSTRUTTORI
Device::Device(Id id, const std::string& n){
    name = n;
}

//GETTER e SETTER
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

//BOOL
void Device::on(){
    isOn = true;
}
void Device::off(){
    isOn = false;
}
bool Device::is_on(){
    return isOn;
}
