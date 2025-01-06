#include "Time.h"
#include <string>
#include <iostream>
#include <sstream>

// Costruttori
Time::Time() : ora(0), minuti(0) {
    currentTime = formato(ora, minuti);
}

Time::Time(std::string str){
     std::string part1, part2;
     int h, m;
    if(str.lenght()==5){
        char str[]=str;
        if (isdigit(str[0]) && isdigit(str[1]) && isdigit(str[3]) && isdigit(str[4])){
            p1 = str.substr(0, 2);
            p2= str.substr(3, 2);
            std::stringstream ss1(p1);
            std::stringstream ss2(p2);
            ss1 >> h;
            ss2 >> m;
            checkTime(h,m);
        }
        else
            std::cout << "Formato orario errato" << std::endl;
    }
    else
        std::cout << "La stringa non ha la lunghezza corretta" << std::endl;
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

// Restituisce l'orario in formatto stringa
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

//bozza di bozza dell'ipotetico setTime

// Imposta un nuovo orario e simula il programma giornaliero
void Time::setTime(int h, int min) {

    if (!checkTime(h, min)) {
        throw std::invalid_argument("Orario non valido");
    }
    if (!isFutureTime(h, min)) {
        throw std::invalid_argument("L'orario deve essere nel futuro");
    }

    // Simula il passaggio del tempo e aggiorna l'orario
    simulateDay(h, min);        //non è stata implementata

    // Aggiorna l'orario corrente
    ora = h;
    minuti = min;
    currentTime = formato(ora, minuti);
}


std::string part1, part2;
     int h, m;
    if(str.lenght()==5){
        char str[]=str;
        if (isdigit(str[0]) && isdigit(str[1]) && isdigit(str[3]) && isdigit(str[4])){
            p1 = str.substr(0, 2);
            p2= str.substr(3, 2);
            std::stringstream ss1(p1);
            std::stringstream ss2(p2);
            ss1 >> h;
            ss2 >> m;
            checkTime(h,m);
        }
        else
            std::cout << "Formato orario errato" << std::endl;
    }
    else
        std::cout << "La stringa non ha la lunghezza corretta" << std::endl;
}

