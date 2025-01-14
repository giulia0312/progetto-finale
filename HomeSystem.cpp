//AUTRICE: Natti Valentina, 2100618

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
//Limite massimo di potenza che si può assorbire dalla rete, fornito in fase di inizializzazione del sistema, pari a 3,5 kW
//Potenza attuale inizializzata a 0
//Tempo attuale inizializzato a 0
HomeSystem::HomeSystem(const float maxPower)
    : POWER{maxPower}, currentPower{0}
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

    currentTime = Time(0, 0);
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
                        return "[" + currentTime.print() + "] Non è stato possibile accendere il dispositivo '" + m.getName() + "' perché è stata raggiunta la potenza massima...\n";
                    }
                    else
                        m.setStartTime(currentTime);    //imposta l'orario effettivo di accensione
                    return "[" + currentTime.print() + "] A Il dispositivo '" + name + "' si è acceso\n";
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
                        return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è spento, perché è stata raggiunta la potenza massima...\n";
                    }else
                        cp.setStartTime(currentTime);    //imposta l'orario effettivo di accensione
                    return "[" + currentTime.print() + "] B Il dispositivo '" + name + "' si è acceso\n";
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
                    if (!m.is_on()){
                        return "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' è già spento!\n";
                    }
                    m.turnOff(currentTime);
                    currentPower -= m.getPower();
                    removeActiveM(m);
                    m.setStopTime(currentTime);    //imposta l'orario effettivo di spegnimento
                    return "[" + currentTime.print() + "] C Il dispositivo '" + m.getName() + "' si è spento\n";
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
                    cp.setStopTime(currentTime);    //imposta l'orario effettivo di spegnimento
                    return "[" + currentTime.print() + "] D Il dispositivo '" + cp.getName() + "' si è spento\n";
                }  
            }   
        }  
    }
    catch (const std::exception& e){
        return e.what();
    }
}

std::string HomeSystem::setDeviceSchedule(M& m, Time startTimer, Time stopTimer){
    if (startTimer.isFutureTime(stopTimer)){
        return "[" + currentTime.print() + "] " + m.setTimer(startTimer, stopTimer);
    }
    else
        return "Orari non validi.\n";
}

std::string HomeSystem::remove(std::string& name){
    try{
        // Cerca nei dispositivi M
        if (isValid(name)){
            for (M& m : manualDevices){
                if (m.getName() == name){
                    m.removeTimer();
                    return "[" + currentTime.print() + "] Rimosso il timer dal dispositivo " + m.getName() + "\n";
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : cpDevices){
                if (cp.getName() == name){
                    cp.removeTimer();
                    return "[" + currentTime.print() + "] Rimosso il timer dal dispositivo " + cp.getName() + "\n";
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
 
    // Cerca nei dispositivi M
    for (M& m : manualDevices){
        if (m.getStartTime() == m.getStopTime() || m.getStartTime() < m.getStopTime() && m.getStopTime() < currentTime){  //Si è già spento
            if (m.getPower() < 0){
                float e = (m.getPower()*(m.getStopTime() - m.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha consumato " << e << " kWh\n";
            }
            else{    //Il fotovoltaico ha power > 0
                float e = m.getPower()*(m.getStopTime() - m.getStartTime()).toInt() / 60;
                energyProduced += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha prodotto " << e << " kWh\n";
            }
        }
        else{   //Si deve ancora spegnere
            if (m.getPower() < 0){
                float e = (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                energyConsumed += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha consumato " << e << " kWh\n";
            }
            else{    //Il fotovoltaico ha power > 0
                float e = m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                energyProduced += e;
                output1 << " - Il dispositivo: '" << m.getName() << "' ha prodotto " << e << " kWh\n";
            }
        }
    }
    // Cerca nei dispositivi CP
    for (CP& cp : cpDevices){
        if (cp.getStartTime() == cp.getStopTime()){  //Ancora valori di default a 00:00
            float e = (cp.getPower()*(cp.getStopTime() - cp.getStartTime()).toInt()) / 60;
            energyConsumed += e;
            output1 << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh\n";
        }
        else if (cp.getStartTime() < cp.getStopTime() && cp.getStopTime() < currentTime){  //Si è già spento
            float e = (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
            energyConsumed += e;
            output1 << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh\n";
        }
        else if (cp.getStartTime() < currentTime && currentTime < cp.getStopTime()){   //Si deve ancora spegnere
            float e = (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
            energyConsumed += e;
            output1 << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh\n";
        }
    }
       
    output << "[" << currentTime.print() << "] Attualmente il sistema ha prodotto " << std::to_string(energyProduced) << " kWh ";
    output << "e consumato " << std::to_string(energyConsumed) << " kWh. Nello specifico: \n";

    output << output1.str();
    return output.str();
}                    
            
std::string HomeSystem::show(std::string& name){
    try{
        if (isValid(name)){
            std::ostringstream output;
            output << "[" << currentTime.print() << "] ";

            // Cerca nei dispositivi M
            for (M& m : manualDevices){
                if (m.getName() == name){
                    if (m.getStartTime() == m.getStopTime() || m.getStartTime() < m.getStopTime() && m.getStopTime() < currentTime){
                        if (m.getPower() < 0){
                            float e = (m.getPower()*(m.getStopTime() - m.getStartTime()).toInt()) / 60;
                            output << "Il dispositivo: '" << m.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh\n";
                        }
                        else{    //Il fotovoltaico ha power > 0
                            float e = m.getPower()*(m.getStopTime() - m.getStartTime()).toInt() / 60;
                            output << "Il dispositivo: '" << m.getName() << "' ha attualmente prodotto " << std::to_string(e) << " kWh\n";
                        }
                    }
                    else{
                        if (m.getPower() < 0){
                            float e = (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                            output << "Il dispositivo: '" << m.getName() << "' ha attualmente consumato " << std::to_string(e) << " kWh\n";
                        }
                        else{    //Il fotovoltaico ha power > 0
                            float e = m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                            output <<  "Il dispositivo: '" << m.getName() << "' ha attualmente prodotto " << std::to_string(e) << " kWh\n";
                        }
                    }
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : cpDevices){
                if (cp.getName() == name){
                    if (cp.getStartTime() == cp.getStopTime()){  //Ancora valori di default a 00:00
                        float e = (cp.getPower()*(cp.getStopTime() - cp.getStartTime()).toInt()) / 60;
                        output << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh\n";
                    }
                    else if (cp.getStartTime() < cp.getStopTime() && cp.getStopTime() < currentTime){  //Si è già spento
                        float e = (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
                        output << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh\n";
                    }
                    else if (cp.getStartTime() < currentTime && currentTime < cp.getStopTime()){   //Si deve ancora spegnere
                        float e = (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
                        output << " - Il dispositivo: '" << cp.getName() << "' ha consumato " << e << " kWh\n";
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
        //Controlla che non sia mezzanotte: se sì, aumenta di un minuto
        Time midnight(0,0);
        if (currentTime == midnight)
            currentTime = midnight + Time(0, 1);

        if (currentTime.isFutureTime(futureTime)){   //Fa anche il checkFormat
            std::ostringstream output;

            while (currentTime < futureTime || currentTime == futureTime){
                // Cerca nei dispositivi M
                for (M& m : manualDevices){
                    if (m.getStartTime() == currentTime){
                        output << "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' si è acceso\n"; 
                    }
                    else if (m.getTimerStart() == currentTime){
                        std::string name = m.getName();
                        output << setOn(name);
                    }

                    if (m.getStopTime() == currentTime){
                        output << "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' si è spento\n"; 
                    }
                    else if (m.getTimerStop() == currentTime){
                        std::string name = m.getName();
                        output << setOff(name);
                    }
                }
                // Cerca nei dispositivi CP
                for (CP& cp : cpDevices){ 
                    if (cp.getStartTime() == currentTime){
                        output << "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è acceso\n"; 
                    }
                    else if (cp.getTimerStart() == currentTime){
                        std::string name = cp.getName();
                        output << setOn(name);
                    }

                    if (cp.getStopTime() == currentTime){
                        output << "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è spento\n"; 
                    }
                    else if (cp.getTimerStop() == currentTime){
                        std::string name = cp.getName();
                        output << setOff(name);
                    }    
                }
                currentTime = currentTime + Time(0, 1);
            }
            currentTime = currentTime - Time(0, 1);

            output << currentTime.getPresentTime(); //L'orario attuale è...

            return output.str();
        }
        else{
            return "Impossibile impostare un orario passato.\n";
        }
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}

std::string HomeSystem::resetTime(){
    std::ostringstream output;
    output << currentTime.reset();    //Orario attuale è 00:00

    // Cerca nei dispositivi M
    for (M& m : activeM){
        m.turnOff(currentTime);
        output << "[" << currentTime.print() << "] Il dispositivo '" << m.getName() << "' si è spento\n";
    }
    // Cerca nei dispositivi CP
    for (CP& cp : activeCP){
        cp.turnOff(currentTime);
        output << "[" << currentTime.print() << "] Il dispositivo '" << cp.getName() << "' si è spento\n";
    }

    for (M& m : activeM){
        removeActiveM(m);
    }
    for (CP& cp : activeCP){
        removeActiveCP(cp);
    }

    return output.str();
}

std::string HomeSystem::resetTimers(){
    std::ostringstream output;
    // Cerca nei dispositivi M
    for (M& m : manualDevices){
        m.removeTimer();
        output << "[" + currentTime.print() << "] Rimosso il timer dal dispositivo '" << m.getName() << "'\n";
    }
    // Cerca nei dispositivi CP
    for (CP& cp : cpDevices){
        cp.removeTimer();
        output << "[" + currentTime.print() << "] Rimosso il timer dal dispositivo '" << cp.getName() << "'\n";
    }

    return output.str();
}

std::string HomeSystem::resetAll(){ 
    std::ostringstream output;
    output << resetTime();      //Orario a 00:00 e tutti i dispositivi spenti
    output << resetTimers();    //Rimossi i timer di tutti i dispositivi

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
            for (CP& cp : cpDevices){
                if (cp.getName() == name)
                    return cp;
            }
        }
    }
    catch (const std::invalid_argument& e){
        std::cerr << e.what();
    }
}

float HomeSystem::getTotalPower(){
    float totalPower = 0.0;
    // Cerca nei dispositivi M
    for (M& m : activeM){
        if (m.is_on()){
            totalPower += m.getPower();
        }
    }
    // Cerca nei dispositivi CP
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
    for (int i = 0; i < activeCP.size(); ++i){
        if (activeCP[i].getName() == cp.getName()){
            activeCP.erase(activeCP.begin() + i);
            return;
        }
    }
}

bool HomeSystem::powerOverload() const{
    return fabs(currentPower) > POWER;
}

Time HomeSystem::getCurrentTime() const{
    return currentTime;
}
