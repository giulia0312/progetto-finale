#include "HomeSystem.h"
#include "CP.h"
#include "M.h"
#include "Time.h"

#include <iostream>

int main(){
  //creazione HomeSystem

  //menu
  
  return 0;
}


/*
#include <iostream>
#include <string>
#include <limits>
#include "HomeSystem.h"  // Assuming the header files are properly set up

using namespace std;

int main() {
    // Initialize the HomeSystem with a max power of 3.5 kW
    HomeSystem homeSystem(3.5);

    // Display the available commands to the user
    string command;
    string deviceName;
    while (true) {
        cout << "\nAvailable commands:" << endl;
        cout << "1. turnOn <device_name>" << endl;
        cout << "2. turnOff <device_name>" << endl;
        cout << "3. show" << endl;
        cout << "4. show <device_name>" << endl;
        cout << "5. setDeviceSchedule <device_name> <start_time> <stop_time>" << endl;
        cout << "6. remove <device_name>" << endl;
        cout << "7. resetAll" << endl;
        cout << "8. exit" << endl;
        cout << "Enter command: ";
        getline(cin, command);

        // Process the command
        if (command == "exit") {
            cout << "Exiting the system..." << endl;
            break;
        }
        else if (command.substr(0, 6) == "turnOn") {
            deviceName = command.substr(7);
            cout << homeSystem.setOn(deviceName) << endl;
        }
        else if (command.substr(0, 7) == "turnOff") {
            deviceName = command.substr(8);
            cout << homeSystem.setOff(deviceName) << endl;
        }
        else if (command == "show") {
            cout << homeSystem.show() << endl;
        }
        else if (command.substr(0, 4) == "show") {
            deviceName = command.substr(5);
            cout << homeSystem.show(deviceName) << endl;
        }
        else if (command.substr(0, 17) == "setDeviceSchedule") {
            size_t firstSpace = command.find(' ', 17);
            size_t secondSpace = command.find(' ', firstSpace + 1);
            deviceName = command.substr(17, firstSpace - 17);
            string startTimeStr = command.substr(firstSpace + 1, secondSpace - firstSpace - 1);
            string stopTimeStr = command.substr(secondSpace + 1);

            // Convert time strings to Time objects (you can implement the conversion logic as per your needs)
            Time startTime(startTimeStr);
            Time stopTime(stopTimeStr);
            
            cout << homeSystem.setDeviceSchedule(deviceName, startTime, stopTime) << endl;
        }
        else if (command.substr(0, 6) == "remove") {
            deviceName = command.substr(7);
            cout << homeSystem.remove(deviceName) << endl;
        }
        else if (command == "resetAll") {
            cout << homeSystem.resetAll() << endl;
        }
        else {
            cout << "Invalid command. Please try again." << endl;
        }
    }

    return 0;
}*/





/*


#include <iostream>
#include <string>
#include <limits>
#include "HomeSystem.h"  // Assuming the header files are properly set up

using namespace std;

int main() {
    // Inizializza il sistema con una potenza massima di 3.5 kW
    HomeSystem homeSystem(3.5);

    // Nome e ID dei dispositivi fittizi (aggiungi i tuoi dispositivi reali qui)
    string devices[] = {
        "Lavatrice", "Lavastoviglie", "Tapparelle", "Microonde", 
        "Asciugatrice", "Televisore", "Fotovoltaico", "Termostato", 
        "Scaldabagno", "Frigorifero"
    };

    // Ciclo principale che mostra i comandi disponibili e raccoglie input dall'utente
    string command;
    int option;
    string deviceName;

    while (true) {
        cout << "\n--- Menu Principale ---" << endl;
        cout << "1. Accendere un dispositivo" << endl;
        cout << "2. Spegnere un dispositivo" << endl;
        cout << "3. Mostra lo stato di tutti i dispositivi" << endl;
        cout << "4. Mostra lo stato di un dispositivo" << endl;
        cout << "5. Impostare la pianificazione di un dispositivo" << endl;
        cout << "6. Rimuovere la pianificazione di un dispositivo" << endl;
        cout << "7. Reset di tutti i dispositivi" << endl;
        cout << "8. Esci" << endl;
        cout << "Scegli un comando (1-8): ";
        cin >> option;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Pulisce il buffer

        if (option == 8) {
            cout << "Uscita dal sistema..." << endl;
            break;
        }
        else if (option == 1) {
            // Comando per accendere un dispositivo
            cout << "Seleziona il dispositivo da accendere:" << endl;
            for (int i = 0; i < 10; ++i) {
                cout << i + 1 << ". " << devices[i] << endl;
            }
            cout << "Scegli il numero del dispositivo (1-10): ";
            cin >> option;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Pulisce il buffer
            if (option >= 1 && option <= 10) {
                deviceName = devices[option - 1];
                cout << homeSystem.setOn(deviceName) << endl;
            } else {
                cout << "Opzione non valida!" << endl;
            }
        }
        else if (option == 2) {
            // Comando per spegnere un dispositivo
            cout << "Seleziona il dispositivo da spegnere:" << endl;
            for (int i = 0; i < 10; ++i) {
                cout << i + 1 << ". " << devices[i] << endl;
            }
            cout << "Scegli il numero del dispositivo (1-10): ";
            cin >> option;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Pulisce il buffer
            if (option >= 1 && option <= 10) {
                deviceName = devices[option - 1];
                cout << homeSystem.setOff(deviceName) << endl;
            } else {
                cout << "Opzione non valida!" << endl;
            }
        }
        else if (option == 3) {
            // Comando per mostrare lo stato di tutti i dispositivi
            cout << homeSystem.show() << endl;
        }
        else if (option == 4) {
            // Comando per mostrare lo stato di un singolo dispositivo
            cout << "Seleziona il dispositivo di cui vuoi vedere lo stato:" << endl;
            for (int i = 0; i < 10; ++i) {
                cout << i + 1 << ". " << devices[i] << endl;
            }
            cout << "Scegli il numero del dispositivo (1-10): ";
            cin >> option;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Pulisce il buffer
            if (option >= 1 && option <= 10) {
                deviceName = devices[option - 1];
                cout << homeSystem.show(deviceName) << endl;
            } else {
                cout << "Opzione non valida!" << endl;
            }
        }
        else if (option == 5) {
            // Comando per impostare la pianificazione di un dispositivo
            cout << "Seleziona il dispositivo da pianificare:" << endl;
            for (int i = 0; i < 10; ++i) {
                cout << i + 1 << ". " << devices[i] << endl;
            }
            cout << "Scegli il numero del dispositivo (1-10): ";
            cin >> option;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Pulisce il buffer
            if (option >= 1 && option <= 10) {
                deviceName = devices[option - 1];
                
                // Qui si aggiunge il codice per impostare gli orari di inizio e fine (usando la classe Time)
                string startTimeStr, stopTimeStr;
                cout << "Inserisci l'orario di inizio (hh:mm): ";
                getline(cin, startTimeStr);
                cout << "Inserisci l'orario di fine (hh:mm): ";
                getline(cin, stopTimeStr);
                
                Time startTime(startTimeStr);  // Assicurati di implementare un costruttore per Time che gestisca l'orario
                Time stopTime(stopTimeStr);    // Assicurati che il tipo Time gestisca bene questo formato
                
                cout << homeSystem.setDeviceSchedule(deviceName, startTime, stopTime) << endl;
            } else {
                cout << "Opzione non valida!" << endl;
            }
        }
        else if (option == 6) {
            // Comando per rimuovere la pianificazione di un dispositivo
            cout << "Seleziona il dispositivo di cui vuoi rimuovere la pianificazione:" << endl;
            for (int i = 0; i < 10; ++i) {
                cout << i + 1 << ". " << devices[i] << endl;
            }
            cout << "Scegli il numero del dispositivo (1-10): ";
            cin >> option;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Pulisce il buffer
            if (option >= 1 && option <= 10) {
                deviceName = devices[option - 1];
                cout << homeSystem.remove(deviceName) << endl;
            } else {
                cout << "Opzione non valida!" << endl;
            }
        }
        else if (option == 7) {
            // Comando per resettare tutti i dispositivi
            cout << homeSystem.resetAll() << endl;
        }
        else {
            cout << "Opzione non valida! Per favore riprova." << endl;
        }
    }

    return 0;
}



*/
