#include "M.h"

#include <stdexcept>

M::M(Id id, const std::string& n) : Device(id, n) {
    if(id == Id::FV){   //Impianto fotovoltaico
        ID = "FV";
        power = 1.5;
    }
    else if(id == Id::TS){  //Pompa di calore + Termostato
        ID = "TS";
        power = -2.0;
    }
    else if(id == Id::SB){  //Scaldabagno
        ID = "SB";
        power = -1.0;
    }
    else if(id == Id::FR){  //Frigorifero
        ID = "FR";
        power = -0.4;
    }
    else
        throw std::invalid_argument("Il dispositivo non è disponibile.");
}

void M::setStopTime(Time t){
    stopTime = t;
}

void M::removeTimer(){
    //resetta startTime e stopTime
}

bool M::isM(){
    return true;
}