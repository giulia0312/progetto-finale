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
