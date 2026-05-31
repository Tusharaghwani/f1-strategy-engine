#include "models/state.hpp"
#include "engine/mcts.hpp"
#include <iostream>
#include <iomanip>

std::string action_to_string(Action action) {
    switch (action) {
        case Action::STAY_OUT: return "STAY_OUT";
        case Action::PIT_SOFT: return "PIT_SOFT";
        case Action::PIT_MEDIUM: return "PIT_MEDIUM";
        case Action::PIT_HARD: return "PIT_HARD";
    }
    return "UNKNOWN";
}

int main() {
    int total_laps = 50;
    StrategyEngine engine(total_laps);

    RaceState current_state(Compound::MEDIUM);

    std::cout << "Starting race simulation (" << total_laps << " laps)...\n\n";

    while (current_state.current_lap < total_laps) {
        Action best_move = engine.find_best_action(current_state, 1000); 
        
        if (best_move == Action::STAY_OUT) {
            current_state.stay_out();
        } else {
            std::cout << "Lap " << current_state.current_lap << " -> " << action_to_string(best_move) << "\n";
            if (best_move == Action::PIT_SOFT) current_state.pit(Compound::SOFT);
            if (best_move == Action::PIT_MEDIUM) current_state.pit(Compound::MEDIUM);
            if (best_move == Action::PIT_HARD) current_state.pit(Compound::HARD);
        }
    }

    std::cout << "\n--- RACE RESULTS ---\n";
    std::cout << "Total Race Time: " << std::fixed << std::setprecision(2) << current_state.total_time << " seconds\n";
    std::cout << "Total Pit Stops: " << current_state.pit_stops << "\n";
    std::cout << "Strategy Legal? " << (current_state.used_two_compounds ? "YES" : "NO") << "\n";

    return 0;
}
