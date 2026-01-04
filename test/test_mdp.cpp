#include <iostream>
#include <cassert>
#include "mdp.hpp"

using namespace std;

// Test functions for MDP class

// Simple reset function for testing
int test_reset(int n, int* e) {
    return e[0];
}

// Simple possible_action for testing
int test_possible_action(int state, int*& actions) {
    (void)state;
    actions = new int[2];
    actions[0] = 0;
    actions[1] = 1;
    return 2;
}

// Simple environment for testing
int test_environnement(int state, int action, double& reward, int& next) {
    (void)action;
    reward = 1.0;
    next = state;
    return next;
}

// Simple terminal check
bool test_is_terminal(int state, int n) {
    (void)state;
    return n > 10;
}

void test_default_constructor() {
    cout << "  Test: Default constructor... ";
    MDP<int, int> mdp;
    assert(mdp.get_n_etat() == 0);
    assert(mdp.get_m_action() == 0);
    assert(mdp.get_e() == nullptr);
    assert(mdp.get_a() == nullptr);
    cout << "PASSED\n";
}

void test_setters_getters() {
    cout << "  Test: Setters and getters... ";
    MDP<int, int> mdp;
    
    mdp.set_n_etat(3);
    assert(mdp.get_n_etat() == 3);
    
    mdp.set_m_action(2);
    assert(mdp.get_m_action() == 2);
    
    int states[] = {0, 1, 2};
    mdp.set_e(states);
    assert(mdp.get_e() != nullptr);
    
    int actions[] = {0, 1};
    mdp.set_a(actions);
    assert(mdp.get_a() != nullptr);
    
    cout << "PASSED\n";
}

void test_operators() {
    cout << "  Test: Operator[] and operator()... ";
    MDP<int, int> mdp;
    
    mdp.set_n_etat(2);
    mdp.set_m_action(2);
    
    int states[] = {10, 20};
    int actions[] = {100, 200};
    
    mdp.set_e(states);
    mdp.set_a(actions);
    
    assert(mdp[0] == 10);
    assert(mdp[1] == 20);
    assert(mdp(0) == 100);
    assert(mdp(1) == 200);
    
    cout << "PASSED\n";
}

void test_copy_constructor() {
    cout << "  Test: Copy constructor... ";
    MDP<int, int> mdp1;
    
    mdp1.set_n_etat(2);
    mdp1.set_m_action(2);
    
    int states[] = {0, 1};
    int actions[] = {0, 1};
    
    mdp1.set_e(states);
    mdp1.set_a(actions);
    
    MDP<int, int> mdp2(mdp1);
    
    assert(mdp2.get_n_etat() == 2);
    assert(mdp2.get_m_action() == 2);
    assert(mdp2[0] == 0);
    assert(mdp2[1] == 1);
    
    cout << "PASSED\n";
}

void test_assignment_operator() {
    cout << "  Test: Assignment operator... ";
    MDP<int, int> mdp1, mdp2;
    
    mdp1.set_n_etat(2);
    mdp1.set_m_action(2);
    
    int states[] = {5, 10};
    int actions[] = {50, 100};
    
    mdp1.set_e(states);
    mdp1.set_a(actions);
    
    mdp2 = mdp1;
    
    assert(mdp2.get_n_etat() == 2);
    assert(mdp2[0] == 5);
    assert(mdp2(1) == 100);
    
    cout << "PASSED\n";
}

void test_function_pointers() {
    cout << "  Test: Function pointers... ";
    MDP<int, int> mdp;
    
    mdp.set_n_etat(2);
    mdp.set_m_action(2);
    
    int states[] = {0, 1};
    int actions[] = {0, 1};
    mdp.set_e(states);
    mdp.set_a(actions);
    
    mdp.set_reset(test_reset);
    mdp.set_possible_action(test_possible_action);
    mdp.set_environnement(test_environnement);
    mdp.set_is_terminal(test_is_terminal);
    
    // Test reset
    int initial = mdp.get_reset(2);
    assert(initial == 0);
    
    // Test is_terminal
    assert(mdp.get_is_terminal(0, 5) == false);
    assert(mdp.get_is_terminal(0, 15) == true);
    
    cout << "PASSED\n";
}

int main() {
    cout << "\n========================================\n";
    cout << "        MDP Class Unit Tests           \n";
    cout << "========================================\n\n";
    
    test_default_constructor();
    test_setters_getters();
    test_operators();
    test_copy_constructor();
    test_assignment_operator();
    test_function_pointers();
    
    cout << "\n========================================\n";
    cout << "       All MDP tests PASSED!           \n";
    cout << "========================================\n\n";
    
    return 0;
}
