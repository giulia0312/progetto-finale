//AUTRICE: Tamburrano Giulia, 2101755

#ifndef M_H
#define M_H

#include "Device.h"

//classe derivata che gestisce i dispositivi Manuali
class M : public Device{
    public:
    M(Id id, const std::string& n);

    std::string setTimer(Time t_start, Time t_stop);

    //restituisce false
    bool isM() const override;
};

#endif