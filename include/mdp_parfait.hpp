#ifndef MDPPARFAIT_HPP
#define MDPPARFAIT_HPP

#include "mdp.hpp"
#include <iostream>
#include <cmath>

using namespace std;

// Perfect MDP (MDP Parfait) - MDP with known transition probabilities and rewards
// Inherits from MDP and adds P (transition probabilities) and R (rewards) matrices

template <class S, class A> class MDP_parfait : public MDP<S,A> {
protected:
    // P[index(s,a)][s'] = P(s' | s, a) - transition probability
    double **P;  
    // R[index(s,a)][s'] = R(s' | s, a) - reward
    double **R; 

    // Computes linear index from (state, action) pair
    int index(int is, int ia) const {
        return is * this->m_action + ia;
    }

public:
    // Constructors and destructor
    MDP_parfait();
    MDP_parfait(const MDP_parfait &mdp);    
    ~MDP_parfait();

    // Accessors for P and R matrices
    double get_P(int is, int ia, int is_next) const;
    void set_P(int is, int ia, int is_next, double value);
    double get_R(int is, int ia, int is_next) const;
    void set_R(int is, int ia, int is_next, double value);
    
    // Initialize P and R matrices (allocates memory)
    void init_matrices();
  
    // Get index for (state, action) pair
    int get_index(int is, int ia) const {
        return index(is, ia);
    }

    // Assignment operator
    MDP_parfait& operator=(const MDP_parfait &mdp);
};

// Default constructor
template <class S, class A> 
MDP_parfait<S,A>::MDP_parfait() : MDP<S,A>() {
    P = nullptr;
    R = nullptr;
}

// Copy constructor
template <class S, class A> 
MDP_parfait<S,A>::MDP_parfait(const MDP_parfait &mdp) : MDP<S,A>(mdp) {
    P = nullptr;
    R = nullptr;
    
    int n = this->get_n_etat();
    int m = this->get_m_action();
    int size = n * m;
    
    if (mdp.P != nullptr && n > 0 && m > 0) {
        P = new double*[size];
        for (int i = 0; i < size; i++) {
            P[i] = new double[n];
            for (int j = 0; j < n; j++) {
                P[i][j] = mdp.P[i][j];
            }
        }
    }
    
    if (mdp.R != nullptr && n > 0 && m > 0) {
        R = new double*[size];
        for (int i = 0; i < size; i++) {
            R[i] = new double[n];
            for (int j = 0; j < n; j++) {
                R[i][j] = mdp.R[i][j];
            }
        }
    }
}

// Destructor
template <class S, class A> 
MDP_parfait<S,A>::~MDP_parfait() {
    int n = this->get_n_etat();
    int m = this->get_m_action();
    int size = n * m;
    
    if (P != nullptr) {
        for (int i = 0; i < size; i++) {
            delete[] P[i];
        }
        delete[] P;
        P = nullptr;
    }
    
    if (R != nullptr) {
        for (int i = 0; i < size; i++) {
            delete[] R[i];
        }
        delete[] R;
        R = nullptr;
    }
}

// Initialize P and R matrices with zeros
template <class S, class A>
void MDP_parfait<S,A>::init_matrices() {
    int n = this->get_n_etat();
    int m = this->get_m_action();
    int size = n * m;
    
    // Clean up existing matrices
    if (P != nullptr) {
        for (int i = 0; i < size; i++) {
            delete[] P[i];
        }
        delete[] P;
    }
    if (R != nullptr) {
        for (int i = 0; i < size; i++) {
            delete[] R[i];
        }
        delete[] R;
    }
    
    // Allocate and initialize
    P = new double*[size];
    R = new double*[size];
    for (int i = 0; i < size; i++) {
        P[i] = new double[n];
        R[i] = new double[n];
        for (int j = 0; j < n; j++) {
            P[i][j] = 0.0;
            R[i][j] = 0.0;
        }
    }
}

// Accessors
template <class S, class A> 
double MDP_parfait<S,A>::get_P(int is, int ia, int is_next) const {
    return P[index(is, ia)][is_next];
}

template <class S, class A> 
void MDP_parfait<S,A>::set_P(int is, int ia, int is_next, double value) {
    P[index(is, ia)][is_next] = value;
}

template <class S, class A> 
double MDP_parfait<S,A>::get_R(int is, int ia, int is_next) const {
    return R[index(is, ia)][is_next];
}

template <class S, class A> 
void MDP_parfait<S,A>::set_R(int is, int ia, int is_next, double value) {
    R[index(is, ia)][is_next] = value;
}

// Assignment operator
template <class S, class A> 
MDP_parfait<S,A>& MDP_parfait<S,A>::operator=(const MDP_parfait &mdp) {
    if (this != &mdp) {
        // Call parent assignment
        MDP<S,A>::operator=(mdp);
        
        int n = this->get_n_etat();
        int m = this->get_m_action();
        int size = n * m;
        
        // Clean up existing matrices
        if (P != nullptr) {
            for (int i = 0; i < size; i++) {
                delete[] P[i];
            }
            delete[] P;
        }
        if (R != nullptr) {
            for (int i = 0; i < size; i++) {
                delete[] R[i];
            }
            delete[] R;
        }
        
        P = nullptr;
        R = nullptr;
        
        // Copy P matrix
        if (mdp.P != nullptr && n > 0 && m > 0) {
            P = new double*[size];
            for (int i = 0; i < size; i++) {
                P[i] = new double[n];
                for (int j = 0; j < n; j++) {
                    P[i][j] = mdp.P[i][j];
                }
            }
        }
        
        // Copy R matrix
        if (mdp.R != nullptr && n > 0 && m > 0) {
            R = new double*[size];
            for (int i = 0; i < size; i++) {
                R[i] = new double[n];
                for (int j = 0; j < n; j++) {
                    R[i][j] = mdp.R[i][j];
                }
            }
        }
    }
    return *this;
}

#endif