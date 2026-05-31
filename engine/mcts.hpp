#ifndef MCTS_HPP
#define MCTS_HPP

#include "../models/state.hpp"
#include <vector>
#include <random>
#include <limits>

enum class Action {
    STAY_OUT,
    PIT_SOFT,
    PIT_MEDIUM,
    PIT_HARD
};

class StrategyEngine {
private:
    std::mt19937 rng;

public:
    int total_laps;

    StrategyEngine(int laps) : total_laps(laps) {
        std::random_device rd;
        rng = std::mt19937(rd());
    }

    RaceState apply_action(RaceState state, Action action) {
        switch (action) {
            case Action::STAY_OUT:
                state.stay_out();
                break;
            case Action::PIT_SOFT:
                state.pit(Compound::SOFT);
                break;
            case Action::PIT_MEDIUM:
                state.pit(Compound::MEDIUM);
                break;
            case Action::PIT_HARD:
                state.pit(Compound::HARD);
                break;
        }
        return state;
    }

    double random_rollout(RaceState state) {
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        while (state.current_lap < total_laps) {
            double rand_val = dist(rng);
            bool should_pit = false;
            
            if (state.current_tire.age_laps > 25) {
                should_pit = true;
            } else if (rand_val < 0.05) {
                should_pit = true;
            }

            if (should_pit) {
                double tire_val = dist(rng);
                if (tire_val < 0.33) state.pit(Compound::SOFT);
                else if (tire_val < 0.66) state.pit(Compound::MEDIUM);
                else state.pit(Compound::HARD);
            } else {
                state.stay_out();
            }
        }

        if (!state.used_two_compounds) {
            state.total_time += 10000.0; 
        }

        return state.total_time;
    }

    Action find_best_action(RaceState current_state, int num_simulations = 1000) {
        std::vector<Action> possible_actions = {
            Action::STAY_OUT, 
            Action::PIT_SOFT, 
            Action::PIT_MEDIUM, 
            Action::PIT_HARD
        };

        if (current_state.current_tire.age_laps < 5) {
            possible_actions = { Action::STAY_OUT };
        }

        Action best_action = Action::STAY_OUT;
        double best_avg_time = std::numeric_limits<double>::max();

        for (Action action : possible_actions) {
            RaceState next_state = apply_action(current_state, action);
            double total_simulated_time = 0.0;

            for (int i = 0; i < num_simulations; i++) {
                total_simulated_time += random_rollout(next_state);
            }

            double avg_time = total_simulated_time / num_simulations;

            if (avg_time < best_avg_time) {
                best_avg_time = avg_time;
                best_action = action;
            }
        }

        return best_action;
    }
};

#endif
