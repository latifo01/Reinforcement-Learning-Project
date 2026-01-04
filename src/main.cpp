#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

#include "mdp.hpp"
#include "mdp_parfait.hpp"
#include "ProgDym.hpp"

using namespace std;

// External declarations from mdp_parfait_exemple.cpp
extern MDP_parfait<int, int>* create_robot_mdp();
extern const char* get_action_name(int action);
extern const char* get_state_name(int state);

// Run simulation with policy and print step-by-step
void run_simulation(MDP_parfait<int, int>* mdp, ProgDym<int, int>& prog, 
                   bool use_policy, int max_steps, bool verbose) {
    double cumulative_reward = 0.0;
    int current_state = mdp->get_reset(mdp->get_n_etat());
    
    if (verbose) {
        cout << "\n--- Simulation (" << (use_policy ? "Optimal Policy" : "Random Policy") << ") ---\n";
        cout << "Initial state: " << get_state_name(current_state) << "\n\n";
    }
    
    for (int t = 0; t < max_steps; t++) {
        if (mdp->get_is_terminal(current_state, t)) {
            if (verbose) {
                cout << "Terminal state reached at step " << t << "\n";
            }
            break;
        }
        
        int action;
        if (use_policy) {
            // Get action from optimal policy
            action = prog.appliquer_politique(current_state);
        } else {
            // Random action from possible actions
            int* possible_actions = nullptr;
            int n_actions = mdp->get_possible_action(current_state, possible_actions);
            action = possible_actions[rand() % n_actions];
            delete[] possible_actions;
        }
        
        // Apply environment
        double reward;
        int next_state;
        mdp->get_environnement(current_state, action, reward, next_state);
        
        if (verbose && t < 10) {  // Show first 10 steps
            cout << "Step " << setw(2) << t << ": "
                 << "State=" << setw(4) << get_state_name(current_state)
                 << " -> Action=" << setw(8) << get_action_name(action)
                 << " -> NextState=" << setw(4) << get_state_name(next_state)
                 << " (Reward: " << setw(5) << reward << ")\n";
        }
        
        cumulative_reward += reward;
        current_state = next_state;
    }
    
    if (verbose) {
        cout << "\nTotal cumulative reward: " << cumulative_reward << "\n";
    }
}

int main() {
    // Initialize random seed
    srand(static_cast<unsigned>(time(nullptr)));
    
    cout << "==============================================\n";
    cout << "  Reinforcement Learning - MDP Robot Example  \n";
    cout << "==============================================\n\n";
    
    // Create the robot MDP
    cout << "[1] Creating Robot Garbage Collector MDP...\n";
    MDP_parfait<int, int>* mdp = create_robot_mdp();
    cout << "    States: " << mdp->get_n_etat() << " (LOW=0, HIGH=1)\n";
    cout << "    Actions: " << mdp->get_m_action() << " (SEARCH=0, WAIT=1, RECHARGE=2)\n\n";
    
    // Create ProgDym solver
    double gamma = 0.9;
    cout << "[2] Initializing Dynamic Programming solver...\n";
    cout << "    Discount factor (gamma): " << gamma << "\n\n";
    ProgDym<int, int> solver(mdp, gamma);
    
    // Run value iteration
    cout << "[3] Running Value Iteration algorithm...\n";
    solver.resolution();
    
    // Display results
    cout << "\n[4] Results:\n";
    cout << "    Optimal Value Function:\n";
    for (int s = 0; s < mdp->get_n_etat(); s++) {
        cout << "      V(" << get_state_name(s) << ") = " << solver.get_V(s) << "\n";
    }
    
    cout << "\n    Optimal Policy:\n";
    for (int s = 0; s < mdp->get_n_etat(); s++) {
        int action = solver.get_politique(s);
        cout << "      " << get_state_name(s) << " -> " << get_action_name(action) << "\n";
    }
    
    // Run simulations
    cout << "\n[5] Running simulations...\n";
    
    const int NUM_SIMULATIONS = 100;
    const int MAX_STEPS = 100;
    
    double total_policy_reward = 0.0;
    double total_random_reward = 0.0;
    
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        // Policy simulation
        int current_state = mdp->get_reset(mdp->get_n_etat());
        double policy_reward = 0.0;
        for (int t = 0; t < MAX_STEPS && !mdp->get_is_terminal(current_state, t); t++) {
            int action = solver.appliquer_politique(current_state);
            double reward;
            int next_state;
            mdp->get_environnement(current_state, action, reward, next_state);
            policy_reward += reward;
            current_state = next_state;
        }
        total_policy_reward += policy_reward;
        
        // Random simulation
        current_state = mdp->get_reset(mdp->get_n_etat());
        double random_reward = 0.0;
        for (int t = 0; t < MAX_STEPS && !mdp->get_is_terminal(current_state, t); t++) {
            int* possible = nullptr;
            int n = mdp->get_possible_action(current_state, possible);
            int action = possible[rand() % n];
            delete[] possible;
            double reward;
            int next_state;
            mdp->get_environnement(current_state, action, reward, next_state);
            random_reward += reward;
            current_state = next_state;
        }
        total_random_reward += random_reward;
    }
    
    cout << "\n[6] Comparison Results (average over " << NUM_SIMULATIONS << " simulations):\n";
    cout << "    Optimal Policy: " << fixed << setprecision(2) 
         << (total_policy_reward / NUM_SIMULATIONS) << " average reward\n";
    cout << "    Random Policy:  " << fixed << setprecision(2) 
         << (total_random_reward / NUM_SIMULATIONS) << " average reward\n";
    cout << "    Improvement:    " << fixed << setprecision(1)
         << ((total_policy_reward - total_random_reward) / total_random_reward * 100) << "%\n";
    
    // Show one detailed simulation
    cout << "\n[7] Detailed simulation example:\n";
    run_simulation(mdp, solver, true, 15, true);
    
    // Clean up
    delete mdp;
    
    cout << "\n==============================================\n";
    cout << "              Simulation Complete             \n";
    cout << "==============================================\n";
    
    return 0;
}
