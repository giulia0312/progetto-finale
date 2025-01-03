#include "CP.h"

#include <stdexcept>

CP::CP(Id id, const std::string& n) : Device(id, n) {
    if(id == Id::LT){  //Lavatrice
        ID = "LT";
        energy = -2.0;
        cycleDuration = Clock(1, 50);
    }
    else if(id == Id::LS){  //Lavastoviglie
        ID = "LS";
        energy = -1.5;
        cycleDuration = Clock(3, 15);
    }
    else if(id == Id::TP){  //Tapparelle elettriche
        ID = "TP";
        energy = -0.3;
        cycleDuration = Clock(0, 1);
    }
    else if(id == Id::FM){    //Forno a Microonde
        ID = "FM";
        energy = -0.8;
        cycleDuration = Clock(0, 2);
    }
    else if(id == Id::AS){  //Asciugatrice
        ID = "AS";
        energy = -0.5;
        cycleDuration = Clock(1, 0);
    }
    else if(id == Id::TV){    //Televisore
        ID = "TV";
        energy = -0.2;
        cycleDuration = Clock(1, 0);
    }
    else
        throw std::invalid_argument("Il dispositivo non è disponibile.");
}

void removeTimer(){
    //resetta startTime
}

bool isM(){
    return false;
}