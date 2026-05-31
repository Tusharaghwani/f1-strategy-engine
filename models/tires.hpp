#ifndef TIRES_HPP
#define TIRES_HPP

#include <string>
#include <cmath>

enum class Compound {
    SOFT,
    MEDIUM,
    HARD
};

struct Tire {
    Compound compound;
    int age_laps;

    Tire(Compound chosen_compound) : compound(chosen_compound), age_laps(0) {}

    double get_lap_time() const {
        double base_time = 0.0;
        double deg_factor = 0.0;

        switch (compound) {
            case Compound::SOFT:
                base_time = 80.0;
                deg_factor = 0.1;
                break;
            case Compound::MEDIUM:
                base_time = 81.0;
                deg_factor = 0.05;
                break;
            case Compound::HARD:
                base_time = 82.0;
                deg_factor = 0.02;
                break;
        }
        
        return base_time + (deg_factor * std::pow(age_laps, 1.5));
    }
};

#endif
