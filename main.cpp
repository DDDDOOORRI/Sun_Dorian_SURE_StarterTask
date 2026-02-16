#include "fsm.hpp"
#include <fstream>
#include <thread>
#include <iostream>

int main() {
    SquatProject myProject;
    std::string lastState = ""; 
    bool keepRunning = true;

    std::cout << "FSM Logic Engine Active. (Manually update sensor_data.txt to see changes)" << std::endl;
    std::cout << "To stop the program: Press Control + C in this terminal." << std::endl;

    while (keepRunning) {
        std::ifstream file("sensor_data.txt");
        bool kbt;
        double angle;
        char comma;

        if (file >> kbt >> comma >> angle) {
            Cues input = {kbt, angle};
            myProject.updateLogic(input);
            
            // NEW: Only print if the state actually changed or a rep was counted
            // This prevents the infinite 'spam' in your terminal
            if (myProject.getCurrentState() != lastState) {
                myProject.printReport();
                lastState = myProject.getCurrentState();
            }
        }
        file.close();

        // Check every 500ms instead of 1000ms for better responsiveness
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    return 0;
}