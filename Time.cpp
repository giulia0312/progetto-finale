#include "Time.h"
#include <string>
#include <iostream>
#include <sstream>
#include <stdexcept>

//ostruttori
Time::Time() : ora(0), minuti(0) {
    presentTime = print();
}


Time::Time(int h, int m){
    ora=h;
    minuti=m;
}


Time::Time(std::string orario){
    int h,m;
    std::string p1, p2;
    p1 = orario.substr(0, 2);
    p2 = orario.substr(3, 2);       
    std::stringstream ss1(p1);
    std::stringstream ss2(p2);
    ss1 >> h;
    ss2 >> m;
    ora=h;
    minuti=m;    
}


void Time::setH(int _h){
    if(_h>=0 && _h<24)
        ora=_h;  
}


void Time::setMin(int _min){
   if(_min>=0 && _min<60)
    minuti=_min;
}


bool Time::isFutureTime(int h, int min) const {
    try{
    	checkT(h, min);
    }
    catch(const std::invalid_argument e){
    	e.what();
    }
    	
    int futureTime = h * 60 + min;
    int presentTime = ora * 60 + minuti;

    return futureTime > presentTime;
}

bool Time::checkTime(){
    if((ora >= 0 && ora < 24) && (minuti >= 0 && minuti < 60))
        return true;
    else
        throw std::invalid_argument("Tempo non valido");
}


//restituisce l'orario in formato stringa HH:MM
//sintassi dell'operatore ternario:condizione ? valore_se_true : valore_se_false;
std::string Time::print() const {
    std::string hour = (ora < 10 ? "0" : "") + std::to_string(ora);
    std::string minute = (minuti < 10 ? "0" : "") + std::to_string(minuti);
    return hour + ":" + minute;
}


//restituisce l'orario attuale  [HH:MM] L'orario attuale è HH:MM
std::string Time::getPresentTime() const {
    return "[" + print() + "] L'orario attuale è " + print();
}


//resetta Time
std::string Time::reset(){
    ora=0; 
    minuti=0;
    return getPresentTime();
}


//dati ora e minuto trasformo il tutto in una somma di minuti
int Time::toInt(){
    return ora*60 + minuti;    
}


//overload dell'operator +
Time Time::operator+(Time& orario) { 
    if(orario.ora>=0 && orario.ora<24 && orario.minuti>=0 && orario.minuti<60){
        //somma deii minuti
        int totalMinutes = this->toInt() + orario.toInt();
        
        //calcolo delle nuove ore e minuti
        int newOra = totalMinutes / 60;    //nuove ore
        int newMinuti = totalMinutes % 60; //nuovi minuti
        
        if (newOra >= 24) {
            newOra = 0;
            newMinuti = 0;
        }

        //restituisce un nuovo oggetto Time come risultato
        return Time(newOra, newMinuti);
    }
        
    else
        throw std::invalid_argument("Tempo non valido");
}


//overload dell'operator -
Time Time::operator-(Time& orario) {
    if(orario.ora>=0 && orario.ora<24 && orario.minuti>=0 && orario.minuti<60){
        
        //sottrarre i minuti totali da entrambi gli orari
        int totalMinutes1 = this->toInt();        //minuti totali dell'orario corrente (this)
        int totalMinutes2 = orario.toInt();       //minuti totali dell'orario passato come parametro
    
        int difference = totalMinutes1 - totalMinutes2;
        if (difference < 0) {
            difference += 24 * 60;              //aggiungo 24 ore nel caso in cui la differenza fosse negativa
        }
        
        //calcolo delle nuove ore e minuti
        int newOra = difference / 60;           //nuove ore
        int newMinuti = difference % 60;        //nuovi minuti
    
        //restituiamo il risultato come un nuovo oggetto Time
        return Time(newOra, newMinuti);
    }
        
    else
        throw std::invalid_argument("Tempo non valido");
}


//overload dell'operator <
bool Time::operator<(Time& orario){
    if(orario.ora>=0 && orario.ora<24 && orario.minuti>=0 && orario.minuti<60){
        //sottrarre i minuti totali da entrambi gli orari
        int totalMinutes1 = this->toInt();         //minuti totali dell'orario corrente (this)
        int totalMinutes2 = orario.toInt();        //minuti totali dell'orario passato come parametro
    
        int difference = totalMinutes1 - totalMinutes2;
        if (difference < 0) {
              return true;
        }
        
        return false;
    }
        
    else
        throw std::invalid_argument("Tempo non valido");
}


/*Time Time::operator++(){
    if(orario.ora>=0 && orario.ora<24 && orario.minuti>=0 && orario.minuti<60){
        int totalMinutes = toInt()+1;
        int newOra = totalMinutes / 60;     //nuove ore
        int newMinuti = totalMinutes % 60;  //nuovi minuti
        return Time(newOra, newMinuti);
    }
    else
        throw std::invalid_argument("Tempo non valido");
}
*/

bool Time::operator==(Time& orario){
    if(orario.ora>=0 && orario.ora<24 && orario.minuti>=0 && orario.minuti<60){
        if(ora==orario.ora && minuti==orario.minuti)
            return true;
        return false;
    }
    else
        throw std::invalid_argument("Tempo non valido");
}

//verifica la validità dell'orario
bool checkT(int h, int min) {
    if((h >= 0 && h < 24) && (min >= 0 && min < 60)){ //basta un false perchè dia errore
    	return true;
    }
    else
        throw std::invalid_argument("Tempo non valido");
}

//controlla se il formato Time è di tipo hh:mm
bool checkFormat(std::string orario){
    std::string p1, p2;
    int h, m;
    //controllo che le stringa sia in formato HH:MM con H ed M come numeri
    if (orario.length() == 5 && orario.at(2) == ':') {
        if (isdigit(orario.at(0)) && isdigit(orario.at(1)) && isdigit(orario.at(3)) && isdigit(orario.at(4))) {
            p1 = orario.substr(0, 2);        //salvo in p1 l'ora
            p2 = orario.substr(3, 2);        //salvo in p2 i minuti
            //cast di ore e minuti
            std::stringstream ss1(p1);
            std::stringstream ss2(p2);
            ss1 >> h;
            ss2 >> m;
            
            if (!checkT(h,m)) {
                std::cout << "Orario non valido!" << std::endl;
                return false;
            }
            return true;
        }
            
        else{
            std::cout << "Formato orario errato" << std::endl;
            return false;
        }
        
    }
        
    else{
        std::cout << "La stringa non ha la lunghezza corretta" << std::endl;
        return false;
    }
}
