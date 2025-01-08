#include "Time.h"
#include <string>
#include <iostream>
#include <sstream>

//costruttori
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
    p1 = orario.substr(0, 2);
    p2 = orario.substr(3, 2);       
    std::stringstream ss1(p1);
    std::stringstream ss2(p2);
    ss1 >> h;
    ss2 >> m;
    ora=h;
    minuti=m;    
}


Time::Time(std::string orario){
    int h, m;
    std::string p1, p2;
    if (orario.length() == 5 && orario.at(2) == ':') {
        if (isdigit(orario.at(0)) && isdigit(orario.at(1)) && isdigit(orario.at(3)) && isdigit(orario.at(4))) {
            p1 = orario.substr(0, 2);
            p2 = orario.substr(3, 2);       
            std::stringstream ss1(p1);
            std::stringstream ss2(p2);
            ss1 >> h;
            ss2 >> m;
            ora = h;
            minuti = m;    
        }
    }
}



//verifica se l'orario è nel futuro
/*bool Time::isFutureTime(int h, int min) const {
    if (h > ora || (h == ora && min > minuti)) {
        return true;
    }
    return false;
}*/


bool Time::isFutureTime(int h, int min) const {
    int futureTime = h * 60 + min;
    int currentTime = ora * 60 + minuti;

    return futureTime > currentTime;
}


//restituisce l'orario in formato stringa
//sintassi dell'operatore ternario:condizione ? valore_se_true : valore_se_false;
std::string Time::print(int h, int min) const {
    std::string hour = (h < 10 ? "0" : "") + std::to_string(h);
    std::string minute = (min < 10 ? "0" : "") + std::to_string(min);
    return "[" + hour + ":" + minute + "]";
}

//restituisce l'orario attuale
std::string Time::getCurrentTime() const {
    return print(ora, minuti) + " L'orario attuale è " + print(ora, minuti);
}

//resetta Time
void Time::reset(){
    ora=0; 
    minuti=0;
    currentTime = print(ora, minuti);
}

//dati ora e minuto trasformo il tutto in una somma di minuti
int Time::toInt(){
    return ora*60 + minuti;    
}

//overload dell'operator +
Time Time::operator+(const Time& orario) { //sarebbe da mettere const Time& orario se l'oggetto passato come parametro non vogliamo vanga modificato all'interno dell'operatore, ovvero sia di solo lettura.
    // Somma deii minuti
    int totalMinutes = this->toInt() + orario.toInt();
    
    // Calcolo delle nuove ore e minuti
    int newOra = totalMinutes / 60;    // Nuove ore
    int newMinuti = totalMinutes % 60; // Nuovi minuti

    //qui è da capire come gestire la giornata, se arrivo a 25.30 lui mi dà 1.30, però finisco la giornata alle 00.00, per cui volete che restituisca 00.00
    
    // Gestione del caso quando le ore superano 24
    /*if (newOra >= 24) {
        newOra = newOra % 24;  // Le ore devono rimanere tra 0 e 23
    }*/
    
    if (newOra >= 24) {
        newOra = 0;
        newMinuti = 0;
    }
    
    //restituisce un nuovo oggetto Time come risultato
    return Time(newOra, newMinuti);
}

//overload dell'operator -
Time Time::operator-(const Time& orario) {
    //sottrarre i minuti totali da entrambi gli orari
    int totalMinutes1 = this->toInt(); //minuti totali dell'orario corrente (this)
    int totalMinutes2 = orario.toInt(); //minuti totali dell'orario passato come parametro

    int difference = totalMinutes1 - totalMinutes2;
    if (difference < 0) {
        difference += 24 * 60;  //aggiungo 24 ore nel caso in cui la differenza fosse negativa
    }
    
    //calcolo delle nuove ore e minuti
    int newOra = difference / 60;     //nuove ore
    int newMinuti = difference % 60;  //nuovi minuti

    //restituiamo il risultato come un nuovo oggetto Time
    return Time(newOra, newMinuti);
}


//verifica la validità dell'orario
bool checkTime(int h, int min) {
    return (h >= 0 && h < 24) && (min >= 0 && min < 60); //basta un false perchè dia errore
}

//controlla se il formato Time è di tipo hh:mm
bool checkFormat(std::string orario){
    std::string p1, p2;
    int h, m;
    if (orario.length() == 5 && orario.at(2) == ':') {
        if (isdigit(orario.at(0)) && isdigit(orario.at(1)) && isdigit(orario.at(3)) && isdigit(orario.at(4))) {
            p1 = orario.substr(0, 2);
            p2 = orario.substr(3, 2);
            std::stringstream ss1(p1);
            std::stringstream ss2(p2);
            ss1 >> h;
            ss2 >> m;
            if (!checkTime(h,m)) {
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

