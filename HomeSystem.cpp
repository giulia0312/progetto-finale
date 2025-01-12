#include "HomeSystem.h"
#include "CP.h"
#include "M.h"
#include "Time.h"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <vector>

/*Inizializzazione del Costruttore, si mette il limite massimo di potenza che si può asssorbire
rete, fornito in fase di inizializzazione del sistema, pari a 3,5 kW*/
HomeSystem::HomeSystem(const float maxPower)
    : POWER{maxPower}, currentPower{0}, currentTime{0, 0}
{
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
        CP(Device::Id::TP, "Tapparelle elettriche"),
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
                        activeM.pop_back();
                        //!!!!CONTROLLA: perché in questo caso non va a buon fine l'accensione
                        return "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' si è spento, perché è stata raggiunta la potenza massima.\n";
                    }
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
                        activeCP.pop_back();
                        return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è spento, perché è stata raggiunta la potenza massima.\n";
                    }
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
    return "[" + currentTime.print() + "]" + m.setTimer(startTimer, stopTimer);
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
    output << "[" << currentTime.print() << "]";

    float energyProduced = 0.0;
    float energyConsumed = 0.0;

    output << "Dispositivi Manuali: \n"; 
    for (M& m : manualDevices){
        if(m.getStopTime() < currentTime){  //si è già spento
            if (m.getPower() < 0){
                float e = (m.getPower()*(m.getStopTime() - m.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output << " - Il dispositivo: '" << m.getName() << "' ha consumato " << e << " kWh.\n";
            }
            else{    //il fotovoltaico ha power > 0
                float e = m.getPower()*(m.getStopTime() - m.getStartTime()).toInt() / 60;
                energyProduced += e;
                output << " - Il dispositivo: '" << m.getName() << "' ha prodotto " << e << " kWh.\n";
            }
        }
        else{   //si deve ancora spegnere
            if (m.getPower() < 0){
                float e = (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output << " - Il dispositivo: '" << m.getName() << "' ha consumato " << e << " kWh.\n";
            }
            else{    //il fotovoltaico ha power > 0
                float e = m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                energyProduced += e;
                output << " - Il dispositivo: '" << m.getName() << "' ha prodotto " << e << " kWh.\n";
            }
        }
    }

    output << "\nDispositivi a Ciclo Programmato: \n";
    for (CP& cp : cpDevices){
        if (cp.is_on()){
            if((cp.getStartTime() + cp.getCycleDuration()) < currentTime){
                float e = (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
                energyConsumed += e;
                output << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh.\n";
            }
            else{
                float e = (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh.\n";
            }
        }
    }
       
    output << "[" << currentTime.print() << "] Attualmente il sistema ha prodotto " << std::to_string(energyProduced) << " kWh ";
    output << "e consumato " << std::to_string(energyConsumed) << " kWh. Nello specifico: \n";

    return output.str();
}                    
            
std::string HomeSystem::show(std::string& name){
    try{
        if(isValid(name)){
            std::ostringstream output;
            output << "[" << currentTime.print() << "]";

            // Cerca nei dispositivi M
            for (M& m : manualDevices){
                if(m.getName() == name){
                    if(m.getStopTime() < currentTime){
                        if (m.getPower() < 0){
                            float e = (m.getPower()*(m.getStopTime() - m.getStartTime()).toInt()) / 60;
                            output << " - Il dispositivo: '" << m.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                        }
                        else{    //il fotovoltaico ha power > 0
                            float e = m.getPower()*(m.getStopTime() - m.getStartTime()).toInt() / 60;
                            output << " - Il dispositivo: '" << m.getName() << "' ha attualmente prodotto " << std::to_string(e) << " kWh.\n";
                        }
                    }
                    else{
                        if (m.getPower() < 0){
                            float e = (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                            output << " - Il dispositivo: '" << m.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                        }
                        else{    //il fotovoltaico ha power > 0
                            float e = m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                            output <<  " - Il dispositivo: '" << m.getName() << "' ha attualmente prodotto " << std::to_string(e) << " kWh.\n";
                        }
                    }
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : cpDevices){
                std::ostringstream output;
                if(cp.getName() == name){
                    if(cp.getStopTime() < currentTime){
                        float e = (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
                        output << " - Il dispositivo: '" << cp.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
                    }
                    else{
                        float e = (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
                        output << " - Il dispositivo: '" << cp.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh.\n";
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

std::string HomeSystem::setTime(Time futureTime){ 
    try{
        if(futureTime.checkTime()){
            std::ostringstream output;
            output << currentTime.getPresentTime(); //l'orario attuale è...

            while(currentTime < futureTime){
                for(int i = 0; i < manualDevices.size(); i++){
                    if((manualDevices.at(i)).getStartTime() == currentTime){
                        std::string name = (manualDevices.at(i)).getName();
                        output << setOn(name);
                    }
                    if((cpDevices.at(i)).getStartTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << cpDevices.at(i).getName() << "' si è acceso.\n";
                    }
                    if((manualDevices.at(i)).getStopTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << manualDevices.at(i).getName() << "' si è spento.\n";
                    }
                    if((cpDevices.at(i)).getStopTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << cpDevices.at(i).getName() << "' si è spento.\n";
                    }
                }
                for (int j = manualDevices.size(); j < cpDevices.size(); j++){ 
                    if((manualDevices.at(j)).getStartTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << manualDevices.at(j).getName() << "' si è acceso.\n";
                    }
                    if((cpDevices.at(j)).getStartTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << cpDevices.at(j).getName() << "' si è acceso.\n";
                    }
                    if((manualDevices.at(j)).getStopTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << manualDevices.at(j).getName() << "' si è spento.\n";
                    }
                    if((cpDevices.at(j)).getStopTime() == currentTime){
                        output << currentTime.getPresentTime() << std::endl;
                        output << "[" << currentTime.print() << "]";
                        output << "Il dispositivo '" << cpDevices.at(j).getName() << "' si è spento.\n";
                    }    
                }
                    //incrementa il tempo di 1 minuto
                    int totalMinutes = currentTime.toInt()+1;
                    int newOra = totalMinutes / 60;     //nuove ore
                    int newMinuti = totalMinutes % 60;  //nuovi minuti
                    currentTime = Time(newOra, newMinuti);
                }

                output << "[" << futureTime.print() << "] L'orario attuale è " << futureTime.print() << "\n";
                currentTime = futureTime;

                return output.str();
        } 
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}

std::string HomeSystem::resetTime(){
    currentTime.reset();

    for (M& m : activeM){
        m.turnOff(currentTime);
    }
    for (CP& cp : activeCP){
        cp.turnOff(currentTime);
    }

    for(M& m : activeM){
        removeActiveM(m);
    }
    for(CP& cp : activeCP){
        removeActiveCP(cp);
    }

    /*O IMPLEMENTATO COSì OPPURE PENSAVO A UNA ROBA DEL GENERE

    while (!activeM.empty()) {
        M& m = activeM.back();         // Prendi l'ultimo dispositivo attivo
        m.turnOff(currentTime);        // Spegnilo
        removeActiveM(m);              // Rimuovilo dal vettore
    }

    while (!activeCP.empty()) {
        CP& cp = activeCP.back();      // Prendi l'ultimo dispositivo attivo
        cp.turnOff(currentTime);       // Spegnilo
        removeActiveCP(cp);            // Rimuovilo dal vettore
    }

    return "[" + currentTime.print() + "] L'orario è stato resettato a 00:00, e tutti i dispositivi sono stati spenti.\n";
}*/

    return currentTime.getPresentTime();    //l'orario attuale è 00:00
}

std::string HomeSystem::resetTimers(){
    std::ostringstream output;
    for (M& m : manualDevices){
        m.removeTimer();
        output << "[" + currentTime.print() << "] Rimosso il timer dal dispositivo " << m.getName() << ".\n";
    }
    for (CP& cp : cpDevices){
        cp.removeTimer();
        cp.removeTimer();
        output << "[" + currentTime.print() << "] Rimosso il timer dal dispositivo " << cp.getName() << ".\n";
    }

    return output.str();
}

std::string HomeSystem::resetAll(){ 
    std::ostringstream output;
    output << resetTime();  //orario a 00:00 e tutti i dispositivi spenti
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
    for (size_t i = 0; i < activeM.size(); ++i){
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