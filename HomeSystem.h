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

      const float POWER;                  //Potenza del sistema di 3,5 kW
      float currentPower;                 //Variabile che considera la potenza usata ogni volta che si attiva un elettrodomestico
      Time currentTime;                   //Variabile che considera il tempo attuale

      M findM(std::string name);
      CP findCP(std::string name);
      float getTotalPower();
      bool powerOverload();
      void removeActiveM(M m);
      void removeActiveCP(CP cp);
      
      public:

            //Costruttore
            HomeSystem(const float power);

            std::vector<M> activeManual;
            std::vector<CP> activeCP;

            // gruppo di dispositivi inizialmente tutti spenti
            //Devices();

            //Funzione che accende il dispositivo, sia CP che M
            std::string setOn(std::string name); 

            //Funzione che spegne il dispositivo, sia Cp che M
            std::string setOff(std::string name);
                        
            /*Funzione che mostra la lista di tutti i dispositivi, attivi e inattivi, con la produzione/consumo 
            di energia di ogni dispositivo dalle ore 00:00 al momento di invio del comando*/
            std::string show();                      
            
            //Funzione che mostra la produzione/consumo di energia di un dispositivo specifico
            std::string show(std::string name);

            //Funzione che va a una specifica ora del giorno
            std::string setTime(Time goToTime);

            //Funzione che imposta l'orario di accensione e spegnimento solo per i dispositivi M
            std::string setDeviceSchedule(std::string name, Time start, Time stop);
            
            //Funzione che rimuove il timer associato a un dispositivo
            std::string remove(std::string name);

            /*Funzione che resetta il tempo del sistema, riportando il tempo alle ore 00:00, riporta tutti i dispositivi 
            alle condizioni iniziali.Qualunque timer aggiunto dopo l'avvio del sistema sono mantenuti*/
            std::string resetTime();

            //Funzione che rimuove i timer da tutti i dispositivi, tutti i dispositivi rimangono nel loro stato attuale, acceso o spento
            std::string resetTimers();

            /*Funzione che riporta il sistema alle condizioni iniziali, il tempo è impostato alle ore 00:00 e tutti i timer sono rimossi. 
            Tutti i dispositivi vengono spenti*/
            std::string resetAll();

            //Funzione che calcola la potenza totale
            float HomeSystem::getTotalPower();

            //Funzione che calcola se c'è overload della potenza
            bool HomeSystem::checkPowerOverload();

            //Funzione che rimuove un dispositvo M dalla lista dei dispositivi M attivi, una volta spento
            void HomeSystem::removeActiveM(M m);

            //Funzione che rimuove un dispositivo CP dalla lista dei dispositivi CP attivi, una volta spento
            void HomeSystem::removeActiveCP(CP cp);
            
            //Funzione che mostra lo stato di un dispositivo
            string HomeSystem::showStatus(string name);
            
            //Funzione che, dato il nome, cerca e resistuisce un dispositivo M
            M findM(std::string name);

            //Funzione che, dato il nome, cerca e resistuisce un dispositivo CP
            CP findCP(std::string name);

            /*PER CLASSE DEVICE MI SERVIREBBE IMPLEMETNATAT QUESTA FUNZIONE removeTimer()
            che mi rimuove tutti i timer associati a un dispositivo
             class Device {
             Time startTime;
            Time stopTime;
             bool hasStartTime = false;
            bool hasStopTime = false;

            public:
             void removeTimer() {
                  hasStartTime = false;
                   hasStopTime = false;
            }
            così posso usarlo per remove

            e una funzione ShowStatus() che ritorna il nome di un Device, se è attivo o no, e la potenza
};
*/
};

#endif //HOMESYSTEM_H
