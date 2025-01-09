#ifndef DEVICES_H
#define DEVICES_H

#include "M.h"
#include "CP.h"

#include <vector>
#include <tuple>

class Devices{
    std::vector<M> manualDevices;
    std::vector<CP> cpDevices;

    public:
    std::vector<M> activeManual;
    std::vector<CP> activeCP;

    // gruppo di dispositivi inizialmente tutti spenti
    Devices();

    //cerca e resistuisce un dispositivo Manuale, dato il nome
    M findM(std::string name);
    //cerca e resistuisce un dispositivo a Ciclo Prefissato, dato il nome
    CP findCP(std::string name);

    //Removes a Device from the list of Active Devices, once turned off
    void removeActiveDevice(std::string& name);

    //Removes timers of all devices, all devices remain in their current state, on or off
    std::string resetTimers();
};

#endif //DEVICES_H

/*
 std::tuple<CP, M, M, CP, CP, CP, M, M, CP, CP> devices = {
        CP(Device::Id::AS, "Asciugatrice"),
        M(Device::Id::FV, "Fotovoltaico"),
        M(Device::Id::FR, "Frigorifero"),
        CP(Device::Id::LT, "Lavatrice"),
        CP(Device::Id::LS, "Lavastoviglie"),
        CP(Device::Id::FM, "Microonde"),
        M(Device::Id::TS, "Pompa di calore con termostato"),
        M(Device::Id::SB, "Scaldabagno"),
        CP(Device::Id::TP, "Tapparelle"),
        CP(Device::Id::TV, "Televisore")
    };



 CP dryer = CP(Device::Id::AS, "Asciugatrice"),
        M photovoltaic = M(Device::Id::FV, "Fotovoltaico"),
        M fridge = M(Device::Id::FR, "Frigorifero"),
        CP washingMachine = CP(Device::Id::LT, "Lavatrice"),
        CP dishWasher = CP(Device::Id::LS, "Lavastoviglie"),
        CP microwave = CP(Device::Id::FM, "Microonde"),
        M thermostat = M(Device::Id::TS, "Pompa di calore con termostato"),
        M heater = M(Device::Id::SB, "Scaldabagno"),
        CP blinds = CP(Device::Id::TP, "Tapparelle"),
        CP television = CP(Device::Id::TV, "Televisore")
*/