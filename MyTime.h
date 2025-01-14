//AUTRICE: Izzo Giada, 2101807

#ifndef MYTIME_H
#define MYTIME_H

#include <string> //per std::string

class Time{
private:
    int ora;                     //ore attuali
    int minuti;                  //minuti attuali
    std::string presentTime;     //orario corrente in formato stringa
    
public:
    //costruttori
    Time();
    Time(int h, int m);
    Time(std::string orario);

    void setH(int _h);
    void setMin(int _min);

    //controlla se le ore e minuti rispettino il range corretto
    bool checkTime();

    //restituisce l'orario in formato stringa HH:MM
    std::string print() const;

    //restituisce l'orario corrente in formato stringa: [HH:MM] L'orario corrente è HH:MM
    std::string getPresentTime() const;

    //reimposta l'orario a 00:00
    std::string reset();

    //trasforma le ore e i minuti in una somma di minuti
    int toInt();

    //verifica se l'orario fornito è nel futuro rispetto a quello corrente
    bool isFutureTime(Time orario);

    //overload delgli operatori +  - < ++ ==
    Time operator+(Time orario);
    Time operator-(Time orario);
    bool operator<(Time orario);
    //Time operator++();
    bool operator==(Time orario);
};//Time

    //verifica la validità dell'orario (range 00:00 - 23:59)
    bool checkT(int h, int min);

    //controlla se il formato Time è di tipo hh:mm
    bool checkFormat(std::string orario);

#endif //MYTIME_H
