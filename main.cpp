#include "HomeSystem.h"

#include <iostream>
#include <ios>
//#include <ifstream>


int main(){
    HomeSystem hs(3.5);
    std::cout << "Questo programma gestisce il tuo sistema domotico. \n";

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
            //salva la seconda, la terza (ed eventualmente la quarta) parola del comando
            ifstream i = input;
            char c;
            int wordCount = 0;
            std::string word;
            std::string deviceName;
            std::string word3;
            std::string word4;
            while(i.get(c)){
                if(c == ' '){
                    if(wordCount == 1)
                        deviceName = word;
                    else if(wordCount == 2)
                        word3 = word;
                    else if(wordCount == 3)
                        word4 = word;
                    word.clear();
                    wordCount++;
                }
                else if(c == '\n')  //fine ciclo
                    break;
                else{
                    word += c;  //continua a formare la parola
                }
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
