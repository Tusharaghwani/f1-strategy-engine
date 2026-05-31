#ifndef STATE_HPP
#define STATE_HPP

#include "tires.hpp"

struct RaceState {
    int current_lap;
    Tire current_tire;
    double total_time;
    int pit_stops;
    bool used_two_compounds;
    Compound starting_compound;

    RaceState(Compound chosen_compound) : current_tire(chosen_compound) {
        current_lap = 0;
        total_time = 0.0;
        pit_stops = 0;
        starting_compound = chosen_compound;
        used_two_compounds = false;
    }

    void stay_out() {
        total_time += current_tire.get_lap_time(); 
        current_lap += 1;
        current_tire.age_laps += 1; 
    }

    void pit(Compound new_compound) {
        total_time += current_tire.get_lap_time();
        total_time += 25.0; 
        current_lap += 1;
        pit_stops += 1;
        
        if (new_compound != starting_compound) {
            used_two_compounds = true;
        }
        
        current_tire = Tire(new_compound);
    }
};

#endif
