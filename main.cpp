#include "HomeSystem.h"

#include <iostream>
#include <sstream>

//FUNZIONI AUSILIARIE
//restituisce un vettore con le parole della frase data come parametro
std::vector<std::string> wordSeparator(std::string in){
    std::istringstream stream(in);  //flusso da stringa
    std::vector<std::string> v; //per contentere le parole lette

    std::string word;
    while(stream >> word){  //usa ws come delimiter
        v.push_back(word);
    }

    return v;
}

int main(){
    HomeSystem hs(3.5);
    std::cout << "Questo programma gestisce il tuo sistema domotico.\n";

    std::string input;
    while(true){
        //menù
        std::cout << "Menù dei comandi:";
        std::cout << "exit";
        std::cout << "set ${DEVICENAME} on";
        std::cout << "set ${DEVICENAME} off";
        std::cout << "set ${DEVICENAME} ${START}";
        std::cout << "set ${DEVICENAME} ${START} ${STOP}";
        std::cout << "rm ${DEVICENAME}";
        std::cout << "show";
        std::cout << "show ${DEVICENAME}";
        std::cout << "set time ${TIME}";
        std::cout << "reset time";

        //apertura flusso entrata
        std::cin >> input;
        //controllo del comando
        if(input == "exit"){
            std::cout << "Exit Program." << std::endl;
            break;
        }
        else if(input.compare(0, 3, "set")){
            std::vector<std::string> words = wordSeparator(input);
            std::string deviceName;
            std::string command3;
            std::string command4;

            if(words.size() > 2 && words.size() < 5){
                deviceName = words.at(1);
                if(isValid(deviceName)){
                    command3 = words.at(2); //salva la terza parola del comando
                    if(command3 == "on"){
                        hs.setOn(deviceName);
                    }
                    else if(command3 == "off"){
                        hs.setOff(deviceName);
                    }
                    else if(checkFormat(command3)){
                        if(words.size() == 3)   //start
                            //setstarttime
                        else{   //start e stop
                            command4 = words.at(3); //salva la quarta parola del comando
                            if(checkFormat(command4)){
                                //setStartTime e stoptime...
                            }
                        }
                    }
                    else
                        std::cout << "Il comando non esiste...";
                } 
                else
                    std::cout << "Il dispositivo non esiste...";
            }
            else{
                std::cout << "Il comando non esiste...";
            }
        }
        else if(input.compare(0, 2, "rm")){

        }
        else if(input.compare(0, 4, "show")){

        }
        else if(input.compare(0, 8, "set time")){

        }
        else if(input == "reset time"){

        }
        else{

        }
    }

    return 0;
}
