#include "CP.h"

#include <stdexcept>

CP::CP(Id id, const std::string& n) : Device(id, n) {
    if(id == Id::LT){  //Lavatrice
        ID = "LT";
        power = -2.0;
        cycleDuration = Time(1, 50);
    }
    else if(id == Id::LS){  //Lavastoviglie
        ID = "LS";
        power = -1.5;
        cycleDuration = Time(3, 15);
    }
    else if(id == Id::TP){  //Tapparelle elettriche
        ID = "TP";
        power = -0.3;
        cycleDuration = Time(0, 1);
    }
    else if(id == Id::FM){    //Forno a Microonde
        ID = "FM";
        power = -0.8;
        cycleDuration = Time(0, 2);
    }
    else if(id == Id::AS){  //Asciugatrice
        ID = "AS";
        power = -0.5;
        cycleDuration = Time(1, 0);
    }
    else if(id == Id::TV){    //Televisore
        ID = "TV";
        power = -0.2;
        cycleDuration = Time(1, 0);
    }
    else
        throw std::invalid_argument("Il dispositivo non è disponibile.");
}

Time CP::getCycleDuration(){
    return cycleDuration;
}

void CP::setStartTime(Time t){
    startTime = t;
    stopTime = t + cycleDuration;
}

void CP::removeTimer(){
    startTime.reset();
    stopTime.reset();
}

bool CP::isM(){
    return false;
}