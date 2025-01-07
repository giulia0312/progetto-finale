#ifndef TIME_H
#define TIME_H

#include <string> //per std::string

class Time {
private:
    int ora;                     // Ore attuali
    int minuti;                  // Minuti attuali
    std::string currentTime;     // Orario corrente in formato stringa

    // Verifica se l'orario fornito è nel futuro rispetto a quello corrente
    bool isFutureTime(int h, int min) const;

public:
    // Costruttore
    Time();
    Time(int h, int m);
    Time(std::string orario);
    
    // Restituisce l'orario in formato stringa [HH:MM]
    std::string print(int h, int min) const;

    // Restituisce l'orario corrente in formato stringa
    std::string getCurrentTime() const;

    // Reimposta l'orario a 00:00
    void reset();

    //trasforma le ore e i minuti in una somma di minuti
    int toInt();
};

    // Verifica la validità dell'orario (range 00:00 - 23:59)
    bool checkTime(int h, int min);

    //controlla se il formato Time è di tipo hh:mm
    bool checkFormat(std::string orario);

#endif //TIME_H
