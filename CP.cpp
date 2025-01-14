//AUTRICE: Tamburrano Giulia, 2101755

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
        throw std::invalid_argument("Il dispositivo non è disponibile.\n");
}

Time CP::getCycleDuration() const{
    return cycleDuration;
}

void CP::setStartTime(Time t){
    startTime = t;
    stopTime = t + cycleDuration;
}
std::string CP::setTimerStart(Time t){
    if(!is_on()){
        timerStart = t;
        timerStop = t + cycleDuration;

        startTime = t;
        stopTime = t + cycleDuration;
    }
    else
        return "Il dispositivo '" + getName() + "' è già acceso. Impossibile impostare il timer di accensione.\n";

    return "Impostato un timer di accensione per il dispositivo '" + getName() + "' alle " + t.print() + "\n";
}

void CP::removeTimer(){
    timerStart.reset();
    timerStop.reset();

    if(!is_on()){   //se un CP è acceso, si lascia finire il ciclo in corso
        startTime = Time(0, 0);
        stopTime = Time(0, 0);
    }
}

bool CP::isM() const{
    return false;
}