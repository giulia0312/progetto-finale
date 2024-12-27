Time.cpp


#include "Time.h"
#include <string>

// Costruttore
Time::Time() : ora(0), minuti(0) {
    currentTime = formato(ora, minuti);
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
std::string Time::formato(int h, int min) const {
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







Time.h



#ifndef TIME_H
#define TIME_H

#include <string> //per std::string

class Time {
private:
    int ora;                     // Ore attuali
    int minuti;                  // Minuti attuali
    std::string currentTime;     // Orario corrente in formato stringa

    // Verifica la validità dell'orario (range 00:00 - 23:59)
    bool checkTime(int h, int min) const;

    // Verifica se l'orario fornito è nel futuro rispetto a quello corrente
    bool isFutureTime(int h, int min) const;

    // Restituisce l'orario in formato stringa [HH:MM]
    std::string formato(int h, int min) const;

public:
    // Costruttore
    Time();

    // Restituisce l'orario corrente in formato stringa
    std::string getCurrentTime() const;
    // Reimposta l'orario a 00:00
    void reset();
};

#endif //TIME_H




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
