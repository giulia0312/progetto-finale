#ifndef HOMESYSTEM_H
#define HOMESYSTEM_H

#include "Device.h"
#include "CP.h"
#include "M.h"
#include "Time.h"

#include <vector>
#include <string>


// ** EXCEPTION CLASS **, se ce n'è bisogno


class HomeSystem {
      std::vector<M> manualDevices;
      std::vector<CP> cpDevices;
      std::vector<M> activeM;
      std::vector<CP> activeCP;

      const float POWER;            //Potenza del sistema di 3,5 kW
      float currentPower;                 //Variabile che considera la potenza usata ogni volta che si attiva un elettrodomestico
      Time currentTime;                   //Variabile che considera il tempo attuale
      //!!!FUTURE TIME SERVE??
      Time futureTime;                    //Variabile che considera il tempo a cui voglio andare

      float getTotalPower();
      bool powerOverload();
      
      public:
            HomeSystem(const float maxPower);

            Time getCurrentTime();

            //Accende il dispositivo, sia CP che M
            std::string setOn(std::string& name); 

            //Spegne il dispositivo, sia CP che M
            std::string setOff(std::string& name);

            //Mostra la lista di tutti i dispositivi con la produzione/consumo di energia
            //di ognuno dalle 00:00 all'invio del comando.
            //Inoltre mostra la produzione/consumo totale del sistema.
            std::string show();                      
            
            //Mostra la produzione/consumo di energia di un dispositivo, dato il nome
            std::string show(std::string& name);

            //Fa avanzare il tempo, a passi di un minuto, fino a futureTime
            std::string setTime(Time futureTime);

            //Imposta l'orario di accensione e spegnimento solo per i dispositivi M
            std::string setDeviceSchedule(M& mDevice, Time startTimer, Time stopTimer);
            
            //Rimuove il timer associato a un dispositivo
            std::string remove(std::string& name);

            //Resetta il tempo del sistema (a 00:00), riporta tutti i dispositivi alle condizioni
            //iniziali. Eventuali timer vengono mantenuti.
            std::string resetTime();

            //Rimuove i timer da tutti i dispositivi, tutti i dispositivi rimangono nel 
            //loro stato attuale, acceso o spento
            std::string resetTimers();

            //Riporta il sistema alle condizioni iniziali, il tempo è resettato e 
            //tutti i timer sono rimossi.Tutti i dispositivi vengono spenti.
            std::string resetAll();

            //cerca e resistuisce un dispositivo M, dato il nome
            M& findM(std::string& name);

            //Cerca e resistuisce un dispositivo CP, dato il nome
            CP& findCP(std::string& name);

            //Calcola la potenza totale
            float HomeSystem::getTotalPower();  //CONTROLLA!!! SONO PUBBLICHE O PRIVATE???

            //Calcola se c'è overload della potenza
            bool HomeSystem::checkPowerOverload();

            //Mostra lo stato di un dispositivo
            std::string HomeSystem::showStatus(std::string& name);
};

#endif //HOMESYSTEM_H
