#include "HomeSystem.h"        
#include "Device.h"
#include "CP.h"
#include "M.h"
#include "Time.h"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <vector>

// ** CLASSE HOMESYSTEM **

/*Inizializzazione del Costruttore, si mette il limite massimo di potenza che si può asssorbire
rete, fornito in fase di inizializzazione del sistema, pari a 3,5 kW*/
HomeSystem::HomeSystem(const float maxPower)
    : POWER(maxPower), currentPower(0)  
    
{
    std::vector<M> manualDevices;
    std::vector<CP> cpDevices;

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

std::string HomeSystem::setOn(std::string& name){
    try{
        std::ostringstream output;
        if (isValid(name)){ //findM
        // Cerca nei dispositivi M
        for (M& m : manualDevices){
            if (m.getName() == name){
                if (m.is_on()) {
                    return "Il dispositivo '" + m.getName() + "' è già acceso!\n";
                }
                m.turnOn(currentTime);
                activeM.push_back(m);
                currentPower += m.getPower();

                if (powerOverload()){
                    m.turnOff(currentTime); 
                    currentPower -= m.getPower();
                    output << "[" << currentTime.print() << "] Il dispositivo '" + m.getName() + "' si è spento, perché è stata raggiunta la potenza massima.\n";
                    activeM.pop_back();
                }
                return "Il dispositivo '" + name + "' si è acceso.\n";
            }
        }
        // Cerca nei dispositivi CP
        for (CP& cp : cpDevices){
            if (cp.getName() == name){
                if (cp.is_on()){
                    return "Il dispositivo '" + cp.getName() + "' è già acceso!\n";
                }
                cp.turnOn(currentTime);
                activeCP.push_back(cp);
                currentPower += cp.getPower(); 
                /*if(currentTime > cp.getStartTime() + cp.getCycleDuration()){
                    cp.turnOff(currentTime);
                    activeCP.pop_back();
                    return "Il dispositivo " + cp.getName() + " si è spento perché è terminato il suo ciclo.\n";
                }*/
                if (powerOverload()){
                    cp.turnOff(currentTime); 
                    currentPower -= cp.getPower();
                    output << "[" << currentTime.print() << "] Il dispositivo '" + cp.getName() + "' si è spento, perché è stata raggiunta la potenza massima.\n";
                    activeCP.pop_back();
                }
                return "Il dispositivo '" + name + "' si è acceso.\n";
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
            std::ostringstream output;
            if (m.getName() == name){
                if(!m.is_on()){
                return "Il dispositivo '" + m.getName() + "' è già spento!\n";
            }
            m.turnOff(currentTime);
            currentPower -= m.getPower();
            removeActiveM(m); //removes a from activeDevices
            return "[" + currentTime.print() + "] Il dispositivo '" + m.getName() + "' si è spento.\n";
            }
        }
        // Cerca nei dispositivi CP
        for (CP& cp : activeCP){
            std::ostringstream output;
            if (cp.getName() == name){
                if (!cp.is_on()){
                return "Il dispositivo '" + cp.getName() + "' è già spento!\n";
                }
            cp.turnOff(currentTime);
            currentPower -= cp.getPower();
            removeActiveCP(cp); //removes a from activeDevices
            return "[" + currentTime.print() + "] Il dispositivo '" + cp.getName() + "' si è spento.\n";
            }  
        }   
        }  
    }
    catch (const std::exception& e){
        return "Dispositivo non trovato! Inserire il nome corretto.\n";
    }
}
                        
std::string HomeSystem::show(){

    //DALLE 00:00 ALL'INVIO DEL PROGRAMMA

    std::ostringstream output;
    /*float energyProduced = 0.0;
    float energyConsumed = 0.0;*/

    output << "Dispositivi Manuali: \n"; 
    for (M& m : manualDevices){
        float energyProducedM = 0.0;
        float energyConsumedM = 0.0;
        if(m.getStartTime() < currentTime){
            if (m.getPower() < 0 && m.is_on()){
                energyConsumedM += (m.getPower()*(currentTime - m.getStartTime()).toInt()) / 60;
                output << "- Il dispositivo: '" << m.getName() + "' ha consumato " << energyConsumedM << " kWh.\n";
            }
            else if (m.is_on()){
                energyProducedM += m.getPower()*(currentTime - m.getStartTime()).toInt() / 60;
                output << "- Il dispositivo: '" << m.getName() + "' ha prodotto " << energyProducedM << " kWh.\n";
            }
        }
    }

    output << "\nDispositivi a Ciclo Programmato: \n";
    for (CP& cp : cpDevices){
        float energyProducedCP = 0.0;
        float energyConsumedCP = 0.0;
        output << "- Il dispositivo: '" << cp.getName() + "' ha consumato ";
        if (cp.is_on()){
                if((cp.getStartTime() + cp.getCycleDuration()) < currentTime){
                    energyConsumedCP += (cp.getPower()*(cp.getCycleDuration()).toInt()) / 60;
                    output << "- Il dispositivo: '" << cp.getName() + "' ha consumato " << energyConsumedCP << " kWh.\n";
                }
                else{
                    energyConsumedCP += (cp.getPower()*(currentTime - cp.getStartTime()).toInt()) / 60;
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
            // Cerca nei dispositivi M
            std::ostringstream output;
            for (M& m : manualDevices){
                if(m.getName() == name){
                    output << "Dispositivo: " << m.getName() << " | ";
                    output << "Stato: " << (m.is_on() ? "Attivo" : "Inattivo") << " | ";
                    output << "Potenza: " << m.getPower() << " kW\n";
                    return output.str();
                }
            }
            // Cerca nei dispositivi CP
            for (CP& cp : cpDevices){
                std::ostringstream output;
                if(cp.getName() == name){
                    output << "Dispositivo: " << cp.getName() << " | ";
                    output << "Stato: " << (cp.is_on() ? "Attivo" : "Inattivo") << " | ";
                    output << "Potenza: " << cp.getPower() << " kW\n";
                    return output.str();
                }
            }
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
        output << currentTime.getPresentTime();

        while(currentTime < futureTime){
            for(int i = 0; i < manualDevices.size(); i++){
                if((manualDevices.at(i)).getStartTime() == currentTime){
                    manualDevices.at(i).setOn(currentTime);
                    /*output << currentTime.getPresentTime() << std::endl;
                    output << "[" << currentTime.print() << "]";
                    output << "Il dispositivo '" << manualDevices.at(i).getName() << "' si è acceso.\n";*/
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
                int totalMinutes = currentTime.toInt()+1;
                int newOra = totalMinutes / 60;     //nuove ore
                int newMinuti = totalMinutes % 60;  //nuovi minuti
                currentTime = Time(newOra, newMinuti);
            }

            output << "[" << futureTime.print() << "] L'orario attuale è " << futureTime.print() << ".\n";
            currentTime = futureTime;

            return output.str();
        } 
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}

std::string HomeSystem::setDeviceSchedule(std::string& name, Time startTime, Time stopTime){
    try{
        if(isValid(name)){
            std::ostringstream output;
            //Cerca nei dispositivi M
            for (M& m : manualDevices){
                if (m.getName() == name){
                    m.setStartTime(startTime);
                    output << "Orario di inizio impostato per il dispositivo manuale " << m.getName() << " è alle ore " << startTime.print() << ".\n";
                    m.setStopTime(stopTime);
                    output << "Orario di spegnimento impostato per il dispositivo manuale " << m.getName() << " è alle ore " << stopTime.print() << ".\n";
                }
            } 
        } 
    }
    catch (const std::invalid_argument& e){
        return e.what();
    }
}

std::string HomeSystem::remove(std::string& name){
    try{
        if(isValid(name)){
            for (M& m : manualDevices){
                if (m.getName() == name){
                    m.removeTimer();
                    return "Timer rimosso dal dispositivo manuale " + m.getName() + ".\n";
                }
            }
            for (CP& cp : cpDevices){
                if (cp.getName() == name){
                    cp.removeTimer();
                    return "Timer rimosso dal dispositivo manuale " + cp.getName() + ".\n";
                }
            }
        } 
    }
    catch (const std::invalid_argument& e){
        return "Dispositivo non trovato! Inserire il nome corretto.\n";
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

    return "Orario resettato a 00:00 e tutti i dispositivi sono stati spenti.\n";
}

std::string HomeSystem::resetTimers(){
    for (M& m : manualDevices){
        m.removeTimer();
    }
    for (CP& cp : cpDevices){
        cp.removeTimer();
    }

    return "Tutti i timer sono stati rimossi.\n";
}

std::string HomeSystem::resetAll(){ 
    resetTime();
    resetTimers();

    return "Tutti i dispositivi sono stati resettati!\n";
}


// **FUNZIONI AUSILIARIE**

//Funzione che se metto un nome come input, ritorna il dispositivo manuale
M& HomeSystem::findM(std::string& name){ //M& chiedo se cambia qualcosa
    try{
        if (isValid(name) && isM(name)){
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

//Funzione che se metto un nome come input, ritorna il dispositivo cp
CP& HomeSystem::findCP(std::string& name){ 
    try{
        if (isValid(name) && !isM(name)){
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

//Funzione che calcola la potenza totale
float HomeSystem::getTotalPower(){
    float totalPower = 0.0;
    for (M m : activeM){
        if (m.is_on()){
            totalPower += m.getPower();
        }
    }
    for (CP cp : activeCP){
        if (cp.is_on()){
            totalPower += cp.getPower();
        }
    }

    return totalPower;
}

//Funzione che restituisce il currentTime
Time HomeSystem::getCurrentTime(){
    return currentTime;
}

//Funzione che calcola se c'è un overload della potenza, vero se c'è overload, falso se non c'è
bool HomeSystem::powerOverload(){
    return fabs(currentPower) > POWER; //
}
