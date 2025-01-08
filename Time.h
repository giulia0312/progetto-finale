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

    Time(std::string t);
    
    void setH(int _h);
    void setMin(int _min);

    // Restituisce l'orario in formato stringa [HH:MM]
    std::string print(int h, int min) const;

    // Restituisce l'orario corrente in formato stringa
    std::string getCurrentTime() const;
};

    //controlla se il formato Time è di tipo hh:mm
    bool checkFormat(std::string orario);

    // Verifica la validità dell'orario (range 00:00 - 23:59)
    bool checkTime(int h, int m);

#endif //TIME_H
