#include <cmath>
#include <iostream>
#include <cstdlib>
#include <ctime>

#include "mdp.hpp"
#include "mdp_parfait.hpp"

using namespace std;

// Robot Garbage Collector Example
// 
// States: 0 = "low battery", 1 = "high battery"
// Actions: 0 = "search", 1 = "wait", 2 = "recharge"
//
// Transition probabilities and rewards are defined according to the project specification

// Build array of possible states
void tableau_etat(int &n_etat, int *&e) {
    n_etat = 2;
    e = new int[n_etat];
    e[0] = 0;  // low battery
    e[1] = 1;  // high battery
}

// Build array of possible actions
void tableau_action(int &m_action, int *&a) {
    m_action = 3;
    a = new int[m_action];
    a[0] = 0;  // search
    a[1] = 1;  // wait
    a[2] = 2;  // recharge
}

// Initialize transition probability matrix P
// P(s' | s, a) - probability of reaching state s' from state s with action a
void init_P(MDP_parfait<int, int> &mdp) {
    // P(low | low, search) = 0.1
    mdp.set_P(0, 0, 0, 0.1);
    // P(high | low, search) = 0.9 (robot runs out and needs emergency recharge)
    mdp.set_P(0, 0, 1, 0.9);
    
    // P(low | high, search) = 0.9 (battery drains while searching)
    mdp.set_P(1, 0, 0, 0.9);
    // P(high | high, search) = 0.1
    mdp.set_P(1, 0, 1, 0.1);
    
    // P(high | high, wait) = 1.0
    mdp.set_P(1, 1, 1, 1.0);
    // P(low | low, wait) = 1.0
    mdp.set_P(0, 1, 0, 1.0);
    
    // P(high | low, recharge) = 1.0
    mdp.set_P(0, 2, 1, 1.0);
}

// Initialize reward matrix R
// R(s' | s, a) - reward for reaching state s' from state s with action a
void init_R(MDP_parfait<int, int> &mdp) {
    // R(low | low, search) = 2 (found garbage but battery is critical)
    mdp.set_R(0, 0, 0, 2.0);
    // R(high | low, search) = -3 (emergency recharge penalty)
    mdp.set_R(0, 0, 1, -3.0);
    
    // R(low | high, search) = 2 (found garbage)
    mdp.set_R(1, 0, 0, 2.0);
    // R(high | high, search) = 2 (found garbage)
    mdp.set_R(1, 0, 1, 2.0);
    
    // R(high | high, wait) = 1 (small reward for waiting)
    mdp.set_R(1, 1, 1, 1.0);
    // R(low | low, wait) = 1 (small reward for waiting)
    mdp.set_R(0, 1, 0, 1.0);
    
    // R(high | low, recharge) = 0 (no reward for recharging)
    mdp.set_R(0, 2, 1, 0.0);
}

// Reset function: randomly choose initial state
int robot_reset(int n_etat, int *e) {
    return e[rand() % n_etat];
}

// Get possible actions for a given state
// Returns the number of possible actions and fills the actions array
int robot_possible_action(int etat, int *&actions) {
    if (etat == 0) {
        // Low battery: can search, wait, or recharge
        actions = new int[3];
        actions[0] = 0;  // search
        actions[1] = 1;  // wait
        actions[2] = 2;  // recharge
        return 3;
    } else {
        // High battery: can search or wait (no need to recharge)
        actions = new int[2];
        actions[0] = 0;  // search
        actions[1] = 1;  // wait
        return 2;
    }
}

// Environment function: given current state and action, returns next state and reward
int robot_environnement(int current_state, int action, double &reward, int &next_state) {
    double prob = (double)rand() / RAND_MAX;

    if (current_state == 0 && action == 0) {
        // Low battery + search
        next_state = (prob <= 0.1) ? 0 : 1;
        reward = (next_state == 0) ? 2.0 : -3.0;
    } else if (current_state == 1 && action == 0) {
        // High battery + search
        next_state = (prob <= 0.9) ? 0 : 1;
        reward = 2.0;
    } else if (action == 1) {
        // Wait action
        next_state = current_state;
        reward = 1.0;
    } else if (current_state == 0 && action == 2) {
        // Low battery + recharge
        next_state = 1;
        reward = 0.0;
    } else {
        // Default case
        next_state = current_state;
        reward = 0.0;
    }
    
    return next_state;
}

// Check if terminal state is reached (time limit)
bool robot_is_terminal(int etat, int n) {
    (void)etat;  // Unused, terminal condition is based on time
    return n > 30;
}

// Create and configure the robot MDP
MDP_parfait<int, int>* create_robot_mdp() {
    MDP_parfait<int, int>* mdp = new MDP_parfait<int, int>();
    
    // Set up states
    int n_etat;
    int *etats = nullptr;
    tableau_etat(n_etat, etats);
    mdp->set_n_etat(n_etat);
    mdp->set_e(etats);
    delete[] etats;
    
    // Set up actions
    int m_action;
    int *actions = nullptr;
    tableau_action(m_action, actions);
    mdp->set_m_action(m_action);
    mdp->set_a(actions);
    delete[] actions;
    
    // Initialize P and R matrices
    mdp->init_matrices();
    init_P(*mdp);
    init_R(*mdp);
    
    // Set function pointers
    mdp->set_reset(robot_reset);
    mdp->set_possible_action(robot_possible_action);
    mdp->set_environnement(robot_environnement);
    mdp->set_is_terminal(robot_is_terminal);
    
    return mdp;
}

// Get action name for display
const char* get_action_name(int action) {
    switch (action) {
        case 0: return "SEARCH";
        case 1: return "WAIT";
        case 2: return "RECHARGE";
        default: return "UNKNOWN";
    }
}

// Get state name for display
const char* get_state_name(int state) {
    return (state == 0) ? "LOW" : "HIGH";
}
