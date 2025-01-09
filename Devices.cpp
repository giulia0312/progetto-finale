#include "Devices.h"

#include <iostream>

Devices::Devices(){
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

M Devices::findM(std::string name){
    try{
        if(isValid(name) && isM(name)){
            for(M m : manualDevices){
                if(m.getName() == name)
                    return m;
            }
        }
    }
    catch(const std::invalid_argument& e){
        std::cerr << e.what();
    }
}

CP Devices::findCP(std::string name){
    try{
        if(isValid(name) && !isM(name)){
            for(CP m : cpDevices){
                if(m.getName() == name)
                    return m;
            }
        }
    }
    catch(const std::invalid_argument& e){
        std::cerr << e.what();
    }
}

void Devices::removeActiveDevice(std::string& name){
    if(isM(name)){
        for(int i = 0; i < manualDevices.size(); i++){
            if((manualDevices.at(i)).getName() == name)
                manualDevices.erase(manualDevices.begin() + i);
        }
    }
    else{
        for(int i = 0; i < cpDevices.size(); i++){
            if((cpDevices.at(i)).getName() == name)
                cpDevices.erase(cpDevices.begin() + i);
        }
    }
}

std::string Devices::resetTimers(){
    for(M m : manualDevices){
        m.removeTimer();
    }
    return "Tutti i timer dei dispositivi sono stati rimossi!";
}