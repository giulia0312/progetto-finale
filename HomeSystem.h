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

      std::vector<Device> devices;
      std::vector<Device> activeDevices;
      const float POWER;                  //potenza del sistema di 3,5 kW
      float currentPower;                 //tiene conto della potenza usata ogni volta che si attiva un elettrodomestico
      Time currentTime;                   //Tiene conto del tempo attuale 

      Device find(std::string name);
      float getTotalPower();
      bool powerOverload();
      void removeActiveDevice(Device device);


      public:
            //Costruttore
            HomeSystem(const float power);

            //Accende il dispositivo, sia CP che M
            std::string setOn(std::string name); 

            //Spegne il dispositivo, sia Cp che M
            std::string setOff(std::string name);
                        
            //Shows the list of all the devices, active and inactive, with the production/energy consumption of each from 00:00 to the moment of sending the command
            std::string show();                      
            
            //Shows production/energy consumption of a specific device
            std::string show(std::string name);

            //Funzione che va a una specifica ora del giorno
            std::string setTime(Time goToTime);

            //Imposta l'orario di accensione e spegnimento solo per i dispositivi M
            std::string setDeviceSchedule(std::string name, Time start, Time stop);
            
            //Removes the timer associated to the device
            std::string remove(std::string name);

            //Reset time of the system, returning it to the time 00:00, returns all devices to initial conditions. Any timers added after system startup are preserved
            std::string resetTime();

            //Removes timers of all devices, all devices remain in their current state, on or off
            std::string resetTimers();

            //Brings back the system to the initial conditions, the time is set to 00:00 and all timers are removed. All devices are turned off
            std::string resetAll();

            //Calculates the Total Power
            float HomeSystem::getTotalPower();

            //Checks if there's Power Overload
            bool HomeSystem::checkPowerOverload();

            //Removes a Device from the list of Active Devices, once turned off
            void HomeSystem::removeActiveDevice(Device device);
            
            //Mostra lo stato di un dispositivo
            string HomeSystem::showStatus(string name);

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
