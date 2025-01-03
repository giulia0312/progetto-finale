#include "CP.cpp"
#include "M.cpp"

#include <iostream>

int main(){
    M d(Device::Id::FV, "Impianto Fotovoltaico");
    std::cout << d.getName() << std::endl;  //"Impianto Fotovoltaico"
    std::cout << d.getID() << std::endl;    //"FV"
    std::cout << d.getEnergy() << std::endl;    //"1.5"

    d.setStartTime(Clock(7, 30));
    d.turnOn();
    std::cout << d.is_on() << std::endl;    //1
    d.setStopTime(Clock(11, 0));
    d.turnOff();
    std::cout << d.is_on() << std::endl;    //0

    return 0;
}