#include "HomeSystem.h"
#include "CP.h"
#include "M.h"
#include "MyTime.h"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <vector>

//Inizializzazione del Costruttore:
//Limite massimo di potenza che si può assorbirerete, fornito in fase di inizializzazione del sistema, pari a 3,5 kW
//Potenza attuale inizializzata a 0
//Tempo attuale inizializzato a 0
HomeSystem::HomeSystem(const float maxPower)
    : POWER{maxPower}, currentPower{0}, currentTime{0, 0}
{
    manualDevices = {
        M(Device::Id::FV, "Fotovoltaico"),
        M(Device::Id::FR, "Frigorifero"),
        M(Device::Id::TS, "Termostato"),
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

Time HomeSystem::getCurrentTime(){
    return currentTime;
}

std::string HomeSystem::setOn(std::string& name){
    try{
        if (isValid(name)){
            // Cerca nei dispositivi M
            for (M& m : manualDevices){
                if (m.getName() == name){
                    if (m.is_on()){
                        return "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' è già acceso!\n";
                    }
                    m.turnOn(currentTime);
                    activeM.push_back(m);
                    currentPower += m.getPower();

                    if (powerOverload()){
                        m.turnOff(currentTime); 
                        currentPower -= m.getPower();
                        removeActiveM(m);
                        return "[" + currentTime.print() + "] Non è stato possibile accendere il dispositivo '" + m.getName() + "' perché è stata raggiunta la potenza massima.\n";
                    }
                    else
                        m.setStartTime(currentTime);
                    return "[" + currentTime.print() + "] Il dispositivo '" + name + "' si è acceso.\n";
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : cpDevices){
                if (cp.getName() == name){
                    if (cp.is_on()){
                        return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' è già acceso!\n";
                    }
                    cp.turnOn(currentTime);
                    activeCP.push_back(cp);
                    currentPower += cp.getPower();

                    if (powerOverload()){
                        cp.turnOff(currentTime); 
                        currentPower -= cp.getPower();
                        removeActiveCP(cp);
                        return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è spento, perché è stata raggiunta la potenza massima.\n";
                    }else
                        cp.setStartTime(currentTime);
                    return "[" + currentTime.print() + "] Il dispositivo '" + name + "' si è acceso.\n";
                }
            }
        }
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}

std::string HomeSystem::setOff(std::string& name){
    try{
        if (isValid(name)){
            // Cerca nei dispositivi M
            for (M& m : activeM){
                if (m.getName() == name){
                    if(!m.is_on()){
                        return "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' è già spento!\n";
                    }
                    m.turnOff(currentTime);
                    currentPower -= m.getPower();
                    removeActiveM(m);
                    m.setStopTime(currentTime);
                    return "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' si è spento.\n";
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : activeCP){
                if (cp.getName() == name){
                    if (!cp.is_on()){
                        return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' è già spento!\n";
                    }
                    cp.turnOff(currentTime);
                    currentPower -= cp.getPower();
                    removeActiveCP(cp);
                    cp.setStopTime(currentTime);
                    return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è spento.\n";
                }  
            }   
        }  
    }
    catch (const std::exception& e){
        return e.what();
    }
}

std::string HomeSystem::setDeviceSchedule(M& m, Time startTimer, Time stopTimer){
    return "[" + currentTime.print() + "] " + m.setTimer(startTimer, stopTimer);
}

std::string HomeSystem::remove(std::string& name){
    try{
        if(isValid(name)){
            for (M& m : manualDevices){
                if (m.getName() == name){
                    m.removeTimer();
                    return "[" + currentTime.print() + "] Rimosso il timer dal dispositivo " + m.getName() + ".\n";
                }
            }
            for (CP& cp : cpDevices){
                if (cp.getName() == name){
                    cp.removeTimer();
                    return "[" + currentTime.print() + "] Rimosso il timer dal dispositivo " + cp.getName() + ".\n";
                }
            }
        } 
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}
                        
std::string HomeSystem::show(){
    std::ostringstream output;
    std::ostringstream output1;

    float energyProduced = 0.0;
    float energyConsumed = 0.0;
 
    //dipositivi Manuali
    for (M& m : manualDevices){
        if(m.getStopTime() < currentTime){  //si è già spento
            if (m.getPower() < 0){
                float e = (m.getPower()*(m.getStopTime() - m.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha consumato " << e << " kWh.\n";
            }
            else{    //il fotovoltaico ha power > 0
                float e = m.getPower()*(m.getStopTime() - m.getStartTime()).toInt() / 60;
                energyProduced += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha prodotto " << e << " kWh.\n";
            }
        }
        else{   //si deve ancora spegnere
            if (m.getPower() < 0){
                float e = (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha consumato " << e << " kWh.\n";
            }
            else{    //il fotovoltaico ha power > 0
                float e = m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                energyProduced += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha prodotto " << e << " kWh.\n";
            }
        }
    }
    //dispositivi a Ciclo Prefissato
    for (CP& cp : cpDevices){
        if((cp.getStartTime() + cp.getCycleDuration()) < currentTime){
            float e = (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
            energyConsumed += e;
            output1 << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh.\n";
        }
        else{
            float e = (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
            energyConsumed += e;
            output1 << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh.\n";
        }
    }
       
    output << "[" << currentTime.print() << "] Attualmente il sistema ha prodotto " << std::to_string(energyProduced) << " kWh ";
    output << "e consumato " << std::to_string(energyConsumed) << " kWh. Nello specifico: \n";

    output << output1.str();
    return output.str();
}                    
            
std::string HomeSystem::show(std::string& name){
    try{
        if(isValid(name)){
            std::ostringstream output;
            output << "[" << currentTime.print() << "] ";

            // Cerca nei dispositivi M
            for (M& m : manualDevices){
                if(m.getName() == name){
                    if(m.getStopTime() < currentTime){
                        if (m.getPower() < 0){
                            float e = (m.getPower()*(m.getStopTime() - m.getStartTime()).toInt()) / 60;
                            output << "Il dispositivo: '" << m.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                        }
                        else{    //il fotovoltaico ha power > 0
                            float e = m.getPower()*(m.getStopTime() - m.getStartTime()).toInt() / 60;
                            output << "Il dispositivo: '" << m.getName() << "' ha attualmente prodotto " << std::to_string(e) << " kWh.\n";
                        }
                    }
                    else{
                        if (m.getPower() < 0){
                            float e = (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                            output << "Il dispositivo: '" << m.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                        }
                        else{    //il fotovoltaico ha power > 0
                            float e = m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                            output <<  "Il dispositivo: '" << m.getName() << "' ha attualmente prodotto " << std::to_string(e) << " kWh.\n";
                        }
                    }
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : cpDevices){
                if(cp.getName() == name){
                    if(cp.getStopTime() < currentTime){
                        float e = (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
                        output << "Il dispositivo: '" << cp.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                    }
                    else{
                        float e = (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
                        output << "Il dispositivo: '" << cp.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                    }
                }
            }
            return output.str();
        }
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}

/*std::string HomeSystem::setTime(Time futureTime){ 
    try{
        if(currentTime < futureTime){
            std::ostringstream output;

            while(currentTime < futureTime){
                for(int i = 0; i < manualDevices.size(); i++){
                    if((manualDevices.at(i)).getTimerStart() == currentTime){
                        std::string name = (manualDevices.at(i)).getName();
                        output << setOn(name);
                    }
                    if((cpDevices.at(i)).getTimerStart() == currentTime){
                        std::string name = (manualDevices.at(i)).getName();
                        output << setOn(name);
                    }
                    if((manualDevices.at(i)).getTimerStop() == currentTime){
                        std::string name = (manualDevices.at(i)).getName();
                        output << setOff(name);
                    }
                    if((cpDevices.at(i)).getTimerStop() == currentTime){
                        std::string name = (manualDevices.at(i)).getName();
                        output << setOff(name);
                    }
                }
                for (int j = manualDevices.size(); j < cpDevices.size(); j++){ 
                    if((cpDevices.at(j)).getTimerStart() == currentTime){
                        std::string name = (cpDevices.at(j)).getName();
                        output << setOff(name);
                    }
                    if((cpDevices.at(j)).getTimerStop() == currentTime){
                        std::string name = (cpDevices.at(j)).getName();
                        output << setOff(name);
                    }    
                }
                    //incrementa il tempo di 1 minuto
                    int totalMinutes = currentTime.toInt()+1;
                    int newOra = totalMinutes / 60;     //nuove ore
                    int newMinuti = totalMinutes % 60;  //nuovi minuti
                    currentTime = Time(newOra, newMinuti);
                }

                output << currentTime.getPresentTime(); //l'orario attuale è...
                currentTime = futureTime;

                return output.str();
        } 
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }*/
std::string HomeSystem::setTime(Time futureTime) { 
    try {
        /*if (!(currentTime < futureTime)) {
            throw std::invalid_argument("L'orario specificato è precedente o uguale a quello attuale.");
        }*/
        std::ostringstream output;

        while (currentTime < futureTime){
            for (M& m : manualDevices){
                if (m.getStartTime() == currentTime && !m.is_on()){
                    m.turnOn(currentTime);
                    activeM.push_back(m);
                    std::string name = m.getName();
                    output << setOn(name);
                }
                if (m.getStopTime() == currentTime && m.is_on()){
                    m.turnOff(currentTime);
                    removeActiveM(m);
                    std::string name = m.getName();
                    output << setOn(name);
                }
            }

            for (CP& cp : cpDevices){
                if (cp.getStartTime() == currentTime && !cp.is_on()){
                    cp.turnOn(currentTime);
                    activeCP.push_back(cp);
                    std::string name = cp.getName();
                    output << setOn(name);
                }
                if (cp.getStartTime() + cp.getCycleDuration() == currentTime && cp.is_on()){
                    cp.turnOff(currentTime);
                    removeActiveCP(cp);
                    std::string name = cp.getName();
                    output << setOn(name);
                }
            }

            // Incrementa il tempo di 1 minuto
            int totalMinutes = currentTime.toInt() + 1;
            int newOra = totalMinutes / 60;
            int newMinuti = totalMinutes % 60;
            currentTime = Time(newOra, newMinuti);
        }

        output << "[" << futureTime.print() << "] L'orario attuale è stato aggiornato a: " << futureTime.print() << ".\n";
        currentTime = futureTime;

        return output.str();
    } 
    catch (const std::invalid_argument& e) {
        return e.what();
    }
}

std::string HomeSystem::resetTime(){
    currentTime.reset();    //orario a 00:00
    std::ostringstream output;

    for (M& m : activeM){
        m.turnOff(currentTime);
        output << "[" << currentTime.print() << "] Il dispositivo '" << m.getName() << "' si è spento.\n";
    }
    for (CP& cp : activeCP){
        cp.turnOff(currentTime);
        output << "[" << currentTime.print() << "] Il dispositivo '" << cp.getName() << "' si è spento.\n";
    }

    for(M& m : activeM){
        removeActiveM(m);
    }
    for(CP& cp : activeCP){
        removeActiveCP(cp);
    }

    return output.str();   //l'orario attuale è 00:00
}

std::string HomeSystem::resetTimers(){
    std::ostringstream output;
    for (M& m : manualDevices){
        m.removeTimer();
        output << "[" + currentTime.print() << "] Rimosso il timer dal dispositivo " << m.getName() << ".\n";
    }
    for (CP& cp : cpDevices){
        cp.removeTimer();
        output << "[" + currentTime.print() << "] Rimosso il timer dal dispositivo " << cp.getName() << ".\n";
    }

    return output.str();
}

std::string HomeSystem::resetAll(){ 
    std::ostringstream output;
    output << resetTime();      //orario a 00:00 e tutti i dispositivi spenti
    output << resetTimers();    //rimossi i timer di tutti i dispositivi

    return output.str();
}

// ** FUNZIONI AUSILIARIE **
M& HomeSystem::findM(std::string& name){
    try{
        if (isM(name)){ //isM(string) controlla già la validità
            for (M& m : manualDevices){
                if (m.getName() == name)
                    return m;
            }
        }
    }
    catch (const std::exception& e){
        std::cerr << e.what();
    }
}

CP& HomeSystem::findCP(std::string& name){ 
    try{
        if (!isM(name)){
            for(CP& cp : cpDevices){
                if(cp.getName() == name)
                    return cp;
            }
        }
    }
    catch (const std::invalid_argument& e){
        std::cerr << e.what();
    }
}

// ** FUNZIONI PRIVATE **
float HomeSystem::getTotalPower(){
    float totalPower = 0.0;

    for (M& m : activeM){
        if (m.is_on()){
            totalPower += m.getPower();
        }
    }
    for (CP& cp : activeCP){
        if (cp.is_on()){
            totalPower += cp.getPower();
        }
    }

    return totalPower;
}

void HomeSystem::removeActiveM(M& m){
    for (int i = 0; i < activeM.size(); ++i){
        if (activeM[i].getName() == m.getName()){
            activeM.erase(activeM.begin() + i);
            return;
        }
    }
}

void HomeSystem::removeActiveCP(CP& cp){
    for (int i = 0; i < activeCP.size(); ++i){ //CHIEDERE PERCHè size_t
        if (activeCP[i].getName() == cp.getName()){
            activeCP.erase(activeCP.begin() + i);
            return;
        }
    }
}

bool HomeSystem::powerOverload(){
    return fabs(currentPower) > POWER;
}
