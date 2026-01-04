#ifndef PROGDYM_HPP
#define PROGDYM_HPP

#include "mdp.hpp"
#include "mdp_parfait.hpp"
#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// Dynamic Programming class for solving MDPs
// Implements Value Iteration algorithm to find optimal policy

template <class S, class A> class ProgDym {
private:
    double gamma;              // Discount factor
    int *tableau_politique;    // Policy: state index -> action index
    double *V;                 // Value function: state index -> value
    MDP_parfait<S,A> *mdp;     // Pointer to the perfect MDP model

public:
    // Constructors and destructor
    ProgDym();
    ProgDym(const ProgDym<S,A> &p);
    ProgDym(MDP_parfait<S,A> *mdp, double gamma = 0.9);
    ~ProgDym();

    // Accessors
    double get_gamma() const { return gamma; }
    void set_gamma(double g) { gamma = g; }
    double get_V(int is) const { return V[is]; }
    int get_politique(int is) const { return tableau_politique[is]; }

    // Apply policy: given a state, return the action from the policy
    A appliquer_politique(S etat);
    
    // Compute policy from value function V using argmax formula
    void calculer_politique();
    
    // Value Iteration algorithm to compute optimal value function
    void resolution();
    
    // Test the policy by running simulation
    double tester_politique(int max_steps = 100);
    
    // Test random policy for comparison
    double tester_random(int max_steps = 100);
};

// Default constructor
template <class S, class A> 
ProgDym<S,A>::ProgDym() {
    gamma = 0.9;
    tableau_politique = nullptr;
    V = nullptr;
    mdp = nullptr;
}

// Copy constructor
template <class S, class A> 
ProgDym<S,A>::ProgDym(const ProgDym<S,A> &p) {
    gamma = p.gamma;
    mdp = p.mdp;
    
    tableau_politique = nullptr;
    V = nullptr;
    
    if (mdp != nullptr) {
        int n = mdp->get_n_etat();
        tableau_politique = new int[n];
        V = new double[n];
        for (int i = 0; i < n; i++) {
            tableau_politique[i] = p.tableau_politique[i];
            V[i] = p.V[i];
        }
    }
}

// Constructor with MDP pointer
template <class S, class A> 
ProgDym<S,A>::ProgDym(MDP_parfait<S,A> *mdp, double gamma) {
    this->gamma = gamma;
    this->mdp = mdp;
    
    int n = mdp->get_n_etat();
    tableau_politique = new int[n];
    V = new double[n];
    
    for (int i = 0; i < n; i++) {
        tableau_politique[i] = 0;
        V[i] = 0.0;
    }
}

// Destructor
template <class S, class A> 
ProgDym<S,A>::~ProgDym() {
    if (tableau_politique != nullptr) {
        delete[] tableau_politique;
        tableau_politique = nullptr;
    }
    if (V != nullptr) {
        delete[] V;
        V = nullptr;
    }
}

// Apply policy: returns the action corresponding to the given state
template <class S, class A>
A ProgDym<S, A>::appliquer_politique(S etat) {
    // Find the index of the state
    int n = mdp->get_n_etat();
    int index_etat = -1;
    
    for (int i = 0; i < n; i++) {
        if ((*mdp)[i] == etat) {
            index_etat = i;
            break;
        }
    }
    
    if (index_etat < 0) {
        return (*mdp)(0); // Return first action if state not found
    }
    
    // Return the action from the policy
    int action_index = tableau_politique[index_etat];
    return (*mdp)(action_index);
}

// Compute policy from value function using argmax formula:
// mu(s) = argmax_a [ sum_s' (R(s'|s,a) + gamma * V(s')) * P(s'|s,a) ]
template <class S, class A>
void ProgDym<S, A>::calculer_politique() {
    int n_etat = mdp->get_n_etat();
    int m_action = mdp->get_m_action();

    for (int s = 0; s < n_etat; s++) {
        double max_value = -numeric_limits<double>::infinity();
        int best_action = 0;

        for (int a = 0; a < m_action; a++) {
            double sum = 0.0;
            for (int sp = 0; sp < n_etat; sp++) {
                double r = mdp->get_R(s, a, sp);
                double p = mdp->get_P(s, a, sp);
                sum += (r + gamma * V[sp]) * p;
            }

            if (sum > max_value) {
                max_value = sum;
                best_action = a;
            }
        }

        tableau_politique[s] = best_action;
    }
}

// Value Iteration algorithm:
// V(s) = max_a [ sum_s' P(s'|s,a) * (R(s'|s,a) + gamma * V(s')) ]
template <class S, class A>
void ProgDym<S, A>::resolution() {
    int n_etat = mdp->get_n_etat();
    int m_action = mdp->get_m_action();
    double epsilon = 1e-6;
    bool converged;
    int max_iterations = 1000;
    int iter = 0;

    do {
        converged = true;
        iter++;
        
        for (int s = 0; s < n_etat; s++) {
            double max_value = -numeric_limits<double>::infinity();

            for (int a = 0; a < m_action; a++) {
                double sum = 0.0;
                for (int sp = 0; sp < n_etat; sp++) {
                    double p = mdp->get_P(s, a, sp);
                    double r = mdp->get_R(s, a, sp);
                    sum += p * (r + gamma * V[sp]);
                }

                if (sum > max_value) {
                    max_value = sum;
                }
            }

            if (fabs(V[s] - max_value) > epsilon) {
                converged = false;
            }

            V[s] = max_value;
        }
    } while (!converged && iter < max_iterations);

    // Compute optimal policy after convergence
    calculer_politique();
}

// Test the computed policy
template <class S, class A>
double ProgDym<S, A>::tester_politique(int max_steps) {
    double cumulative_reward = 0.0;
    S current_state = mdp->get_reset(mdp->get_n_etat());
    
    for (int t = 0; t < max_steps; t++) {
        if (mdp->get_is_terminal(current_state, t)) {
            break;
        }
        
        // Get action from policy
        A action = appliquer_politique(current_state);
        
        // Apply environment
        double reward;
        S next_state;
        mdp->get_environnement(current_state, action, reward, next_state);
        
        cumulative_reward += reward;
        current_state = next_state;
    }
    
    return cumulative_reward;
}

// Test random policy for comparison
template <class S, class A>
double ProgDym<S, A>::tester_random(int max_steps) {
    double cumulative_reward = 0.0;
    S current_state = mdp->get_reset(mdp->get_n_etat());
    
    for (int t = 0; t < max_steps; t++) {
        if (mdp->get_is_terminal(current_state, t)) {
            break;
        }
        
        // Get random action from possible actions
        A* possible_actions = nullptr;
        int n_actions = mdp->get_possible_action(current_state, possible_actions);
        
        if (n_actions > 0 && possible_actions != nullptr) {
            A action = possible_actions[rand() % n_actions];
            delete[] possible_actions;
            
            // Apply environment
            double reward;
            S next_state;
            mdp->get_environnement(current_state, action, reward, next_state);
            
            cumulative_reward += reward;
            current_state = next_state;
        }
    }
    
    return cumulative_reward;
}

#endif
