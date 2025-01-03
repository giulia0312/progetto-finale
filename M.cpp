#include "M.h"

#include <stdexcept>

// COSTRUTTORI
M::M(Id id, const std::string& n) : Device(id, n) {
    if(id == Id::FV){   //Impianto fotovoltaico
        ID = "FV";
        energy = 1.5;
    }
    else if(id == Id::TS){  //Pompa di calore + Termostato
        ID = "TS";
        energy = -2.0;
    }
    else if(id == Id::SB){  //Scaldabagno
        ID = "SB";
        energy = -1.0;
    }
    else if(id == Id::FR){  //Frigorifero
        ID = "FR";
        energy = -0.4;
    }
    else
        throw std::invalid_argument("Il dispositivo non è disponibile.");
}


void M::setStopTime(Clock t)
{
    stopTime = t;
}

void removeTimer(){
    //resetta startTime e stopTime
}

bool isM(){
    return true;
}