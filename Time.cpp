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
    char str[5];
    std::strcpy (str, orario.c_str()); //str contiene una copia di orario in versione C-string
    p1 = str.substr(0, 2);
    p2 = str.substr(3, 2);       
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

//overload dell'operator +
Time Time::operator+(Time& orario) { //sarebbe da mettere const Time& orario se l'oggetto passato come parametro non vogliamo vanga modificato all'interno dell'operatore, ovvero sia di solo lettura.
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
Time Time::operator-(Time& orario) {
    //sottrarre i minuti totali da entrambi gli orari
    int totalMinutes1 = this->toInt(); // Minuti totali dell'orario corrente (this)
    int totalMinutes2 = orario.toInt(); // Minuti totali dell'orario passato come parametro

    int difference = totalMinutes1 - totalMinutes2;

    // Se la differenza è negativa, aggiungiamo 24 ore (1440 minuti)
    if (difference < 0) {
        difference += 24 * 60;
    }

    // Calcolo delle nuove ore e minuti
    int newOra = totalDifference / 60;     // Nuove ore
    int newMinuti = totalDifference % 60;  // Nuovi minuti

    // Restituiamo il risultato come un nuovo oggetto Time
    return Time(newOra, newMinuti);
}


//controlla se il formato Time è di tipo hh:mm
bool checkFormat(std::string orario){
    std::string part1, part2;
    int h, m;
    if(orario.length()==5){
        char str[5];
        std::strcpy (str, orario.c_str()); //str contiene una copia di orario in versione C-string
        if (isdigit(str[0]) && isdigit(str[1]) && str[2]==':' && isdigit(str[3]) && isdigit(str[4])){
            p1 = str.substr(0, 2);
            p2 = str.substr(3, 2);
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

