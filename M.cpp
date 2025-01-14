//AUTRICE: Tamburrano Giulia, 2101755

#include "M.h"

#include <stdexcept>

M::M(Id id, const std::string& n) : Device(id, n) {
    if(id == Id::FV){   //Impianto fotovoltaico
        ID = "FV";
        power = 1.5;
    }
    else if(id == Id::TS){  //Pompa di calore con termostato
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
        throw std::invalid_argument("Il dispositivo non è disponibile.\n");
}

std::string M::setTimer(Time t_start, Time t_stop){
    if(!is_on()){
        timerStart = t_start;
        timerStop = t_stop;

        startTime = t_start;
        stopTime = t_stop;

        return "Impostato un timer per il dispositivo '" + getName() + "' dalle " + t_start.print() + " alle " + t_stop.print() + "\n";
    }
    else{
        timerStop = t_stop;
        stopTime = t_stop;

        return "Il dispositivo '" + getName() + "' è già stato acceso alle " + startTime.print() + ". Impostato l'orario di spegnimento alle " + t_stop.print() + "\n";
    }

    
}

bool M::isM() const{
    return true;
}