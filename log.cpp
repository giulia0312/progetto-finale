#include "HomeSystem.h"
#include <iostream>
#include <sstream>
#include <fstream>  //aggiunta la libreria per lavorare con i file

// FUNZIONI AUSILIARIE
std::vector<std::string> wordSeparator(std::string in){
    std::istringstream stream(in);  //flusso da stringa
    std::vector<std::string> v; //per contenere le parole lette
    std::string word;
    while (stream >> word){  //usa ws come delimitatore
        v.push_back(word);
    }

    return v;
}


void logInteraction(std::ofstream &logFile, const std::string &message) {
    std::cout << message << std::endl;  //mostra nel terminale
    logFile << message << std::endl;    //salva nel file di log
}

int main() {
    HomeSystem hs(3.5);
    std::ofstream logFile("log.txt");  //apertura del file di log

    //verifica che il file si apra correttamente
    if (!logFile.is_open()) {
        std::cerr << "Errore nell'apertura del file di log.\n";
        return 1;
    }

    logInteraction(logFile, "Questo programma gestisce il tuo sistema domotico.\n");

    std::string input;
    while(true){
        logInteraction(logFile, "Menù dei comandi:\n");
        logInteraction(logFile, "exit\n");
        logInteraction(logFile, "set ${DEVICENAME} on\n");
        logInteraction(logFile, "set ${DEVICENAME} off\n");
        logInteraction(logFile, "set ${DEVICENAME} ${START}\n");
        logInteraction(logFile, "set ${DEVICENAME} ${START} ${STOP}\n");
        logInteraction(logFile, "rm ${DEVICENAME}\n");
        logInteraction(logFile, "show\n");
        logInteraction(logFile, "show ${DEVICENAME}\n");
        logInteraction(logFile, "set time ${TIME}\n");
        logInteraction(logFile, "reset time\n");

        // apertura flusso entrata
        std::cin >> input;
        
        // Salva l'input dell'utente nel log
        logFile << input <<std::endl;

        // controllo del comando
        if (input == "exit") {
            logInteraction(logFile, "Exit Program.\n");
            break;
        }
        else if (input.compare(0, 3, "set") == 0) {
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;
            std::string command3;
            std::string command4;

            if (words.at(0) == "set" && words.size() > 2 && words.size() < 5) {
                deviceName = words.at(1);
                if (isValid(deviceName)) {
                    Device d = hs.find(deviceName);
                    command3 = words.at(2); // salva la terza parola del comando
                    if (command3 == "on") {
                        hs.setOn(deviceName);
                        logInteraction(logFile, "Acceso dispositivo: " + deviceName);
                    }
                    else if (command3 == "off") {
                        hs.setOff(deviceName);
                        logInteraction(logFile, "Spento dispositivo: " + deviceName);
                    }
                    else if (checkFormat(command3)) {
                        if (words.size() == 3) {   // start
                            // d.setStartTime(START);
                        }
                        else {   // start + stop
                            command4 = words.at(3); // salva la quarta parola del comando
                            if (checkFormat(command4)) {
                                // d.setStartTime(START);
                                // d.setStopTime(STOP);
                            }
                        }
                    }
                    else {
                        logInteraction(logFile, "Il comando non esiste...");
                    }
                }
                else {
                    logInteraction(logFile, "Il dispositivo non esiste...");
                }
            }
        }
        else if (input.compare(0, 2, "rm") == 0) {
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;

            if (words.at(0) == "rm" && words.size() == 2) {
                deviceName = words.at(1);
                if (isValid(deviceName)) {
                    hs.remove(deviceName);
                    logInteraction(logFile, "Dispositivo rimosso: " + deviceName);
                }
                else {
                    logInteraction(logFile, "Il dispositivo non esiste...");
                }
            }
        }
        else if (input.compare(0, 4, "show") == 0) {
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;

            if (words.at(0) == "show" && words.size() > 0 && words.size() < 3) {
                if (words.size() == 1) {  // show
                    hs.show();
                    logInteraction(logFile, "Mostrati tutti i dispositivi.");
                }
                else {   // show devicename
                    deviceName = words.at(1);
                    if (isValid(deviceName)) {
                        hs.show(deviceName);
                        logInteraction(logFile, "Mostrato dispositivo: " + deviceName);
                    }
                    else {
                        logInteraction(logFile, "Il dispositivo non esiste...");
                    }
                }
            }
        }
        else if (input.compare(0, 8, "set time") == 0) {
            std::vector<std::string> words = wordSeparator(input);

            if (words.at(1) == "time" && words.size() == 3) {
                Time time(words.at(2));
                hs.setTime(time);
                logInteraction(logFile, "Orario impostato: " + words.at(2));
            }
        }
        else if (input == "reset time") {
            std::vector<std::string> words = wordSeparator(input);

            if (words.size() == 2) {
                hs.reset();
                logInteraction(logFile, "Orario resettato.");
            }
        }
        else {
            logInteraction(logFile, "Comando inesistente.");
        }
    }

    logFile.close();  // Chiudi il file di log al termine del programma
    return 0;
}





#include <iostream>
#include <string>
#include <fstream> 

void logInteraction(std::ofstream &logFile, const std::string &message) {
    std::cout << message << std::endl;  // Mostra nel terminale
    logFile << message << std::endl;    // Salva nel file di log
}

int main(){
std::ofstream logFile("log.txt");  // Apertura del file di log

    // Verifica che il file si apra correttamente
    if (!logFile.is_open()) {
        std::cerr << "Errore nell'apertura del file di log!" << std::endl;
        return 1;
    }
    
    logInteraction(logFile, "Come ti chiami? \n");
    
    std::string s;
    std::cin >> s;
    logInteraction(logFile, s);
   
logFile.close();
    return 0;
}
