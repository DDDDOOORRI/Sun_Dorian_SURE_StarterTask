#ifndef FSM_HPP
#define FSM_HPP

#include <iostream>
#include <string>

struct Cues {
    bool knees_behind_toes; 
    double knee_angle;      
};

class SquatProject {
private:
    std::string state;
    int successfulReps;
    bool violationOccurred; // Tracks if they messed up at any point in the current rep

public:
    SquatProject() {
        state = "STANDING";
        successfulReps = 0;
        violationOccurred = false;
    }

    std::string getCurrentState() {
    return state;
    }

    //checking the states by cues

    void updateLogic(Cues cues) {
 
        if (!cues.knees_behind_toes && state != "STANDING") {
            state = "WARNING_KNEES_FORWARD";
            violationOccurred = true; 
        }

        // state changes
        if (state == "STANDING") {
            if (cues.knee_angle < 170) { 
                state = "DESCENDING";
                violationOccurred = false; // reset
            }
        } 
        else if (state == "DESCENDING" || state == "WARNING_KNEES_FORWARD") {
            // Check for the 90-degree goal from wikiHow
            if (cues.knee_angle <= 95) {
                state = "GOAL_DEPTH";
            }
        }
        else if (state == "GOAL_DEPTH") {
            // Moving back up
            if (cues.knee_angle > 160) {
                if (!violationOccurred) {
                    state = "SUCCESS"; // Explicit Success State!
                    successfulReps++;
                } else {
                    state = "STANDING"; // Reset without count if they failed safety
                    std::cout << ">> REP REJECTED: Knee alignment was poor." << std::endl;
                }
            }
        }
        else if (state == "SUCCESS") {
            // Briefly show success then reset to standing
            state = "STANDING";
        }
    }

    void printReport() {
        std::cout << "STATE: " << state << " | TOTAL REPS: " << successfulReps << std::endl;
        if (state == "SUCCESS") std::cout << "********** NICE FORM! **********" << std::endl;
    }
};

#endif