//AUTRICE: Izzo Giada, 2101807

#include "HomeSystem.h"
#include <iostream>
#include <sstream>
#include <fstream>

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
    std::cout << message;  //mostra nel terminale
    logFile << message;    //salva nel file di log
}

int main() {
    HomeSystem hs(3.5);
    //apertura del file di log in modalità std::ofstream::trunc,
    //ovvero sovrascrive il file se esiste già
    std::ofstream logFile("log1.txt", std::ofstream::trunc);

    //verifica che il file si apra correttamente
    if (!logFile.is_open()) {
        std::cerr << "Errore nell'apertura del file di log.\n";
        return 1;
    }

    logInteraction(logFile, "\n** Questo programma gestisce il tuo sistema domotico **\n\n");
    //da cambiare stampa
    logInteraction(logFile, "Dispositivi della casa domotica:\n");
    logInteraction(logFile, "- Manuali: Fotovoltaico, Termostato, Scaldabagno, Frigorifero\n");
    logInteraction(logFile, "- a Ciclo Prefissato: Lavatrice, Lavastoviglie, Tapparelle, Microonde, Asciugatrice, Televisore\n");

    std::string input;
    while(true){
        logInteraction(logFile, "\nMenù dei comandi:\n");
        logInteraction(logFile, "   exit\n");
        logInteraction(logFile, "   set ${DEVICENAME} on\n");
        logInteraction(logFile, "   set ${DEVICENAME} off\n");
        logInteraction(logFile, "   set ${DEVICENAME} ${START}\n");
        logInteraction(logFile, "   set ${DEVICENAME} ${START} ${STOP}\n");
        logInteraction(logFile, "   rm ${DEVICENAME}\n");
        logInteraction(logFile, "   show\n");
        logInteraction(logFile, "   show ${DEVICENAME}\n");
        logInteraction(logFile, "   set time ${TIME}\n");
        logInteraction(logFile, "   reset time\n");
        logInteraction(logFile, "   reset timers\n");
        logInteraction(logFile, "   reset all\n\n");

        //apertura flusso entrata (legge tutta la linea, inclusi ws)
        std::getline(std::cin, input);

        //salva l'input dell'utente nel file di log, con ">>" per evidenziare l'input rispetto all'output
        logFile << ">> " << input << std::endl;

        try{
            //controllo del comando
            if (input == "exit") {
                logInteraction(logFile, "\nUscita dal programma. \nArrivederci :)\n\n");
                break;
            }
            
            else if (input.compare(0, 8, "set time") == 0){
                std::vector<std::string> words = wordSeparator(input);

                if (words.at(1) == "time" && words.size() == 3 && checkFormat(words.at(2))){
                    Time time(words.at(2));
                    std::string s = (hs.getCurrentTime()).getPresentTime() + hs.setTime(time);
                    logInteraction(logFile, s);
                }
                else{
                    logInteraction(logFile, "Il comando non esiste...\n");
                }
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
                            M& m = hs.findM(deviceName);
                            command3 = words.at(2); //salva la terza parola del comando
                            if(words.size() == 3 && command3 == "on"){
                                std::string s = (hs.getCurrentTime()).getPresentTime() + hs.setOn(deviceName);
                                logInteraction(logFile, s);
                            }
                            else if(words.size() == 3 && command3 == "off"){
                                std::string s = (hs.getCurrentTime()).getPresentTime() + hs.setOff(deviceName);
                                logInteraction(logFile, s);
                            }
                            else if(checkFormat(command3)){
                                if(words.size() == 3){   //start
                                    std::string s = (hs.getCurrentTime()).getPresentTime();
                                    s += "[" + (hs.getCurrentTime()).print() + "] ";
                                    s += m.setTimerStart(command3);
                                    logInteraction(logFile, s);
                                }
                                else{   //start + stop : imposta il timer
                                    command4 = words.at(3); //salva la quarta parola del comando
                                    if(checkFormat(command4)){
                                        Time start_t(command3);
                                        Time stop_t(command4);
                                        std::string s = (hs.getCurrentTime()).getPresentTime() + hs.setDeviceSchedule(m, start_t, stop_t);
                                        logInteraction(logFile, s);
                                    }
                                }
                            }
                            else
                                logInteraction(logFile, "Il comando non esiste...\n");
                        }
                        else {   //se il dispositivo è a Ciclo Prefissato
                            CP& cp = hs.findCP(deviceName);
                            command3 = words.at(2); //salva la terza parola del comando
                            if(command3 == "on"){
                                std::string s = (hs.getCurrentTime()).getPresentTime() + hs.setOn(deviceName);
                                logInteraction(logFile, s);
                            }
                            else if(command3 == "off"){
                                std::string s = (hs.getCurrentTime()).getPresentTime() + hs.setOff(deviceName);
                                logInteraction(logFile, s);
                            }
                            else if(checkFormat(command3)){
                                if(words.size() == 3){   //start
                                    std::string s = (hs.getCurrentTime()).getPresentTime();
                                    s += "[" + (hs.getCurrentTime()).print() + "] ";
                                    s += cp.setTimerStart(command3);
                                    logInteraction(logFile, s);
                                }
                                else{   //start + stop
                                    logInteraction(logFile, "Non è possibile impostare l'orario di spegnimento per dispositivi a Ciclo Prefissato.\n");
                                }
                            }
                            else
                                logInteraction(logFile, "Il comando non esiste...\n");
                        }
                    }
                    else
                        logInteraction(logFile, "Il dispositivo non esiste...\n");
                }
                else
                    logInteraction(logFile, "Il comando non esiste...\n");
            }
            
            else if (input.compare(0, 2, "rm") == 0) {
                std::vector<std::string> words = wordSeparator(input);
                std::string deviceName;

                if (words.at(0) == "rm" && words.size() == 2) {
                    deviceName = words.at(1);
                    if (isValid(deviceName)) {
                        std::string s = (hs.getCurrentTime()).getPresentTime() + hs.remove(deviceName);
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
                        std::string s = (hs.getCurrentTime()).getPresentTime() + hs.show();
                        logInteraction(logFile, s);
                    }
                    else {   // show devicename
                        deviceName = words.at(1);
                        if (isValid(deviceName)) {
                            std::string s = (hs.getCurrentTime()).getPresentTime() + hs.show(deviceName);
                            logInteraction(logFile, s);
                        }
                        else {
                            logInteraction(logFile, "Il dispositivo non esiste...\n");
                        }
                    }
                }
            }
            
            else if (input.compare(0, 5, "reset") == 0){
                std::vector<std::string> words = wordSeparator(input);
                std::string command2 = words.at(1);

                if(words.size() == 2){
                    if(command2 == "time"){
                        std::string s = (hs.getCurrentTime()).getPresentTime() + hs.resetTime();
                        logInteraction(logFile, s);
                    }
                    else if(command2 == "timers"){
                        std::string s = (hs.getCurrentTime()).getPresentTime() + hs.resetTimers();
                        logInteraction(logFile, s);
                    }
                    else if(command2 == "all"){
                        std::string s = (hs.getCurrentTime()).getPresentTime() + hs.resetAll();
                        logInteraction(logFile, s);
                    }
                }
            }
                
            else{
                logInteraction(logFile, "Comando inesistente.\n");
            }
        }
        catch(const std::exception& e){
            logInteraction(logFile, e.what());
        }
        
    }

    logFile.close();  // Chiudi il file di log al termine del programma
    return 0;
}
