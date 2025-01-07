#include "Time.h"
#include <string>
#include <iostream>
#include <sstream>

// Costruttore
Time::Time() : ora(0), minuti(0) {
    currentTime = print(ora, minuti);
}

Time::Time(int h, int m){
    ora=h;
    minuti=m;
}

Time::Time(std::string orario){
    int h,m;
    std::string part1, part2;
    char cstr[5];
    std::strcpy (cstr, orario.c_str()); //cstr contiene una copia di orario in versione C-string
    p1 = cstr.substr(0, 2);
    p2 = cstr.substr(3, 2);       
    std::stringstream ss1(p1);
    std::stringstream ss2(p2);
    ss1 >> h;
    ss2 >> m;
    ora=h;
    minuti=m;    
}

// Verifica la validità dell'orario
bool checkTime(int h, int min) {
    return (h >= 0 && h < 24) && (min >= 0 && min < 60); // basta un false perchè dia errore
}

// Verifica se l'orario è nel futuro
bool Time::isFutureTime(int h, int min) const {
    if (h > ora || (h == ora && min > minuti)) {
        return true;
    }
    return false;
}

// Restituisce l'orario in formato stringa
//Sintassi dell'operatore ternario:condizione ? valore_se_true : valore_se_false;
std::string Time::print(int h, int min) const {
    std::string hour = (h < 10 ? "0" : "") + std::to_string(h);
    std::string minute = (min < 10 ? "0" : "") + std::to_string(min);
    return "[" + hour + ":" + minute + "]";
}

// Restituisce l'orario attuale
std::string Time::getCurrentTime() const {
    return "[" + currentTime + "]" + " L'orario attuale è " + currentTime;
}

//resetta Time
void Time::reset(){
    ora=0; 
    minuti=0;
    currentTime = formato(ora, minuti);
}

//dati ora e minuto trasformo il tutto in una somma di minuti
int Time::toInt(){
    return ora*60 + minuti;    
}

//controlla se il formato Time è di tipo hh:mm
bool checkFormat(std::string orario){
    std::string part1, part2;
    int h, m;
    if(orario.length()==5){
        char cstr[5];
        std::strcpy (cstr, orario.c_str()); //cstr contiene una copia di orario in versione C-string
        if (isdigit(cstr[0]) && isdigit(cstr[1]) && cstr[2]==':' && isdigit(cstr[3]) && isdigit(cstr[4])){
            p1 = cstr.substr(0, 2);
            p2 = cstr.substr(3, 2);
            std::stringstream ss1(p1);
            std::stringstream ss2(p2);
            ss1 >> h;
            ss2 >> m;
            checkTime(h,m);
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

