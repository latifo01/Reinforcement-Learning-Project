#ifndef MDP_HPP
#define MDP_HPP

#include <iostream>

using namespace std;

// Markov Decision Process (MDP)
// Template class representing a general MDP with state type S and action type A

template <class S, class A> class MDP {
protected:
    int n_etat;      // Number of possible states
    int m_action;    // Number of possible actions
    S *e;            // Array of possible states
    A *a;            // Array of possible actions
    
    // Function pointers for MDP operations
    S (*reset)(int, S*);                           // Reset: returns initial state
    int (*possible_action)(S, A*&);                // Returns count of possible actions for state
    S (*environnement)(S, A, double&, S&);         // Environment: (state, action) -> (reward, next_state)
    bool (*is_terminal)(S, int);                   // Check if state is terminal

public:
    // Constructors and destructor
    MDP();
    MDP(const MDP &mdp);
    ~MDP();

    // Accessors
    int get_n_etat() const;
    int get_m_action() const;
    S* get_e() const;
    A* get_a() const;
    
    // Mutators
    void set_n_etat(int n_etat);
    void set_m_action(int m_action);
    void set_e(S *e);
    void set_a(A *a);

    // Function pointer accessors - evaluate the function
    S get_reset(int i) {
        return reset(i, e);
    }
    
    int get_possible_action(S s, A*& actions) {
        return possible_action(s, actions);
    }
    
    S get_environnement(S s, A action, double& r, S& s_prime) {
        return environnement(s, action, r, s_prime);
    }
    
    bool get_is_terminal(S s, int n) {
        return is_terminal(s, n);
    }

    // Function pointer mutators
    void set_reset(S (*reset_func)(int, S*)) {
        this->reset = reset_func;
    }
    
    void set_possible_action(int (*pa_func)(S, A*&)) {
        this->possible_action = pa_func;
    }
    
    void set_environnement(S (*env_func)(S, A, double&, S&)) {
        this->environnement = env_func;
    }
    
    void set_is_terminal(bool (*term_func)(S, int)) {
        this->is_terminal = term_func;
    }

    // Operator overloads
    MDP<S, A>& operator=(const MDP &mdp);
    
    // Returns the i-th possible state
    S operator[](int i) const {
        return e[i];
    }
    
    // Returns the i-th possible action
    A operator()(int i) const {
        return a[i];
    }
};

// Default constructor
template <class S, class A> 
MDP<S,A>::MDP() {
    n_etat = 0;
    m_action = 0;
    e = nullptr;
    a = nullptr;
    reset = nullptr;
    possible_action = nullptr;
    environnement = nullptr;
    is_terminal = nullptr;
}

// Copy constructor
template <class S, class A> 
MDP<S,A>::MDP(const MDP &mdp) {
    n_etat = mdp.n_etat;
    m_action = mdp.m_action;
    reset = mdp.reset;
    possible_action = mdp.possible_action;
    environnement = mdp.environnement;
    is_terminal = mdp.is_terminal;

    e = nullptr;
    a = nullptr;
    
    if (mdp.e != nullptr) {
        e = new S[n_etat];
        for (int i = 0; i < n_etat; i++) {
            e[i] = mdp.e[i];
        }
    }
    
    if (mdp.a != nullptr) {
        a = new A[m_action];
        for (int i = 0; i < m_action; i++) {
            a[i] = mdp.a[i];
        }
    }
}

// Destructor
template <class S, class A> 
MDP<S,A>::~MDP() {
    if (e != nullptr) {
        delete[] e;
        e = nullptr;
    }
    if (a != nullptr) {
        delete[] a;
        a = nullptr;
    }
}

// Accessors
template <class S, class A> 
int MDP<S,A>::get_n_etat() const {
    return n_etat;
}

template <class S, class A> 
int MDP<S,A>::get_m_action() const {
    return m_action;
}

template <class S, class A> 
S* MDP<S,A>::get_e() const {
    return e;
}

template <class S, class A> 
A* MDP<S,A>::get_a() const {
    return a;
}

// Mutators
template <class S, class A> 
void MDP<S,A>::set_n_etat(int n_etat) {
    this->n_etat = n_etat;
}

template <class S, class A> 
void MDP<S,A>::set_m_action(int m_action) {
    this->m_action = m_action;
}

template <class S, class A> 
void MDP<S,A>::set_e(S *e) {
    if (this->e != nullptr) {
        delete[] this->e;
    }
    this->e = new S[n_etat];
    for (int i = 0; i < n_etat; i++) {
        this->e[i] = e[i];
    }
}

template <class S, class A> 
void MDP<S,A>::set_a(A *a) {
    if (this->a != nullptr) {
        delete[] this->a;
    }
    this->a = new A[m_action];
    for (int i = 0; i < m_action; i++) {
        this->a[i] = a[i];
    }
}

// Assignment operator
template <class S, class A> 
MDP<S,A>& MDP<S,A>::operator=(const MDP<S,A> &mdp) {
    if (this != &mdp) {
        n_etat = mdp.n_etat;
        m_action = mdp.m_action;
        reset = mdp.reset;
        possible_action = mdp.possible_action;
        environnement = mdp.environnement;
        is_terminal = mdp.is_terminal;
        
        if (e != nullptr) {
            delete[] e;
        }
        if (a != nullptr) {
            delete[] a;
        }
        
        e = nullptr;
        a = nullptr;
        
        if (mdp.e != nullptr) {
            e = new S[n_etat];
            for (int i = 0; i < n_etat; i++) {
                e[i] = mdp.e[i];
            }
        }
        
        if (mdp.a != nullptr) {
            a = new A[m_action];
            for (int i = 0; i < m_action; i++) {
                a[i] = mdp.a[i];
            }
        }
    }
    return *this;
}

#endif