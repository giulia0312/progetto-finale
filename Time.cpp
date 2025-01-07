#include "Time.h"
#include <string>
#include <iostream>
#include <sstream>

// Costruttore
Time::Time() : ora(0), minuti(0) {
    currentTime = print(ora, minuti);
}

// Verifica la validità dell'orario
bool Time::checkTime(int h, int min) const {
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

//controlla se il formato Time è di tipo hh:mm
bool checkFormat(std::string orario){
    std::string part1, part2;
     int h, m;
    if(orario.lenght()==5){
        char orario[]=orario;
        if (isdigit(orario[0]) && isdigit(orario[1]) && isdigit(orario[3]) && isdigit(orario[4])){
            p1 = orario.substr(0, 2);
            p2 = orario.substr(3, 2);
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

