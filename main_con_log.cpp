//VERSIONE FINALE DEL MAIN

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

void logInteraction(std::ofstream& logFile, const std::string& message) {
    std::cout << message << std::endl;  //mostra nel terminale
    logFile << message << std::endl;    //salva nel file di log
}

void logInteraction(std::ofstream& logFile, const std::string& message) {
    std::cout << message;  // Mostra nel terminale
    logFile << message;    // Salva nel file di log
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

        //apertura flusso entrata
        std::cin >> input;

        //salva l'input dell'utente nel file di log
        logFile << input << std::endl;

        //controllo del comando
        if (input == "exit") {
            logInteraction(logFile, "Exit Program.\n");
            break;
        }

        else if (input.compare(0, 3, "set") == 0){
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;
            std::string command3;
            std::string command4;
            
            if (words.at(0) == "set" && words.size() > 2 && words.size() < 5){
                deviceName = words.at(1);
                if(isValid(deviceName)){    //se il comando è valido
                    if(isM(deviceName)){    //se il dispositivo è Manuale
                        M m = hs.findM(deviceName);
                        command3 = words.at(2); //salva la terza parola del comando
                        if(command3 == "on"){
                            std::string s = hs.setOn(deviceName);
                            logInteraction(logFile, s);
                        }
                        else if(command3 == "off"){
                            std::string s = hs.setOff(deviceName);
                            logInteraction(logFile, s);
                        }
                        else if(checkFormat(command3)){
                            if(words.size() == 3){   //start
                                m.setStartTime(command3);   //??startTime o timerStart??
                            }
                            else{   //start + stop : imposta il timer
                                command4 = words.at(3); //salva la quarta parola del comando
                                if(checkFormat(command4)){
                                    Time start_t(command3);
                                    Time stop_t(command3);
                                    std::string s = hs.setDeviceSchedule(m, start_t, stop_t);
                                    logInteraction(logFile, s);
                                }
                            }
                        }
                        else
                            logInteraction(logFile, "Il comando non esiste...");
                    }
                    else{   //se il dispositivo è a Ciclo Prefissato
                        CP cp = hs.findCP(deviceName);
                        command3 = words.at(2); //salva la terza parola del comando
                        if(command3 == "on"){
                            std::string s = hs.setOn(deviceName);
                            logInteraction(logFile, s);
                        }
                        else if(command3 == "off"){
                            std::string s = hs.setOff(deviceName);
                            logInteraction(logFile, s);
                        }
                        else if(checkFormat(command3)){
                            if(words.size() == 3){   //start
                                cp.setStartTime(command3);
                            }
                            else{   //start + stop
                                logInteraction(logFile, "Non è possibile impostare l'orario di spegnimento per dispositivi a Ciclo Prefissato.");
                            }
                        }
                        else
                            logInteraction(logFile, "Il comando non esiste...");
                    }
                }
                else
                    logInteraction(logFile, "Il dispositivo non esiste...");
            }
            else
                logInteraction(logFile, "Il comando non esiste...");
        }
        
        else if (input.compare(0, 2, "rm") == 0) {
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;

            if (words.at(0) == "rm" && words.size() == 2) {
                deviceName = words.at(1);
                if (isValid(deviceName)) {
                    std::string s = hs.remove(deviceName);
                    logInteraction(logFile, s);
                }
                else {
                    logInteraction(logFile, "Il dispositivo non esiste...\n");
                }
            }
        }
            
        else if (input.compare(0, 4, "show") == 0){
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;

            if (words.at(0) == "show" && words.size() > 0 && words.size() < 3) {
                if (words.size() == 1) {  // show
                    std::string s = hs.show();
                    logInteraction(logFile, s);
                }
                else {   // show devicename
                    deviceName = words.at(1);
                    if (isValid(deviceName)) {
                        std::string s = hs.show(deviceName);
                        logInteraction(logFile, s);
                    }
                    else {
                        logInteraction(logFile, "Il dispositivo non esiste...\n");
                    }
                }
            }
        }
            
        else if (input.compare(0, 8, "set time") == 0){
            std::vector<std::string> words = wordSeparator(input);

            if (words.at(1) == "time" && words.size() == 3) {
                if(checkFormat(words.at(2))){
                    Time time(words.at(2));
                    std::string s = hs.setTime(time);
                    logInteraction(logFile, s);
                }
                else{
                    logInteraction(logFile, "Il comando non esiste...\n");
                }
            }
        }
            
        else if (input == "reset time"){
            std::vector<std::string> words = wordSeparator(input);

            if (words.size() == 2) {
                std::string s = hs.resetTime();
                logInteraction(logFile, s);
            }
        }
            
        else {
            logInteraction(logFile, "Comando inesistente.\n");
        }
    }

    logFile.close();  // Chiudi il file di log al termine del programma
    return 0;
}
