#include <iostream>
#include <cassert>
#include <cmath>
#include "mdp.hpp"
#include "mdp_parfait.hpp"

using namespace std;

void test_default_constructor() {
    cout << "  Test: Default constructor... ";
    MDP_parfait<int, int> mdp;
    assert(mdp.get_n_etat() == 0);
    assert(mdp.get_m_action() == 0);
    cout << "PASSED\n";
}

void test_matrix_initialization() {
    cout << "  Test: Matrix initialization... ";
    MDP_parfait<int, int> mdp;
    
    mdp.set_n_etat(2);
    mdp.set_m_action(3);
    
    int states[] = {0, 1};
    int actions[] = {0, 1, 2};
    mdp.set_e(states);
    mdp.set_a(actions);
    
    mdp.init_matrices();
    
    // All values should be 0 after initialization
    for (int s = 0; s < 2; s++) {
        for (int a = 0; a < 3; a++) {
            for (int sp = 0; sp < 2; sp++) {
                assert(mdp.get_P(s, a, sp) == 0.0);
                assert(mdp.get_R(s, a, sp) == 0.0);
            }
        }
    }
    
    cout << "PASSED\n";
}

void test_set_get_P_R() {
    cout << "  Test: Set/Get P and R... ";
    MDP_parfait<int, int> mdp;
    
    mdp.set_n_etat(2);
    mdp.set_m_action(2);
    
    int states[] = {0, 1};
    int actions[] = {0, 1};
    mdp.set_e(states);
    mdp.set_a(actions);
    
    mdp.init_matrices();
    
    // Set some values
    mdp.set_P(0, 0, 1, 0.7);
    mdp.set_P(0, 0, 0, 0.3);
    mdp.set_R(0, 0, 1, 5.0);
    mdp.set_R(0, 0, 0, 2.0);
    
    // Verify
    assert(fabs(mdp.get_P(0, 0, 1) - 0.7) < 0.001);
    assert(fabs(mdp.get_P(0, 0, 0) - 0.3) < 0.001);
    assert(fabs(mdp.get_R(0, 0, 1) - 5.0) < 0.001);
    assert(fabs(mdp.get_R(0, 0, 0) - 2.0) < 0.001);
    
    cout << "PASSED\n";
}

void test_index_function() {
    cout << "  Test: Index function... ";
    MDP_parfait<int, int> mdp;
    
    mdp.set_n_etat(2);
    mdp.set_m_action(3);
    
    // index(is, ia) = is * m_action + ia
    assert(mdp.get_index(0, 0) == 0);
    assert(mdp.get_index(0, 1) == 1);
    assert(mdp.get_index(0, 2) == 2);
    assert(mdp.get_index(1, 0) == 3);
    assert(mdp.get_index(1, 1) == 4);
    assert(mdp.get_index(1, 2) == 5);
    
    cout << "PASSED\n";
}

void test_copy_constructor() {
    cout << "  Test: Copy constructor... ";
    MDP_parfait<int, int> mdp1;
    
    mdp1.set_n_etat(2);
    mdp1.set_m_action(2);
    
    int states[] = {0, 1};
    int actions[] = {0, 1};
    mdp1.set_e(states);
    mdp1.set_a(actions);
    
    mdp1.init_matrices();
    mdp1.set_P(0, 0, 1, 0.9);
    mdp1.set_R(0, 0, 1, 10.0);
    
    MDP_parfait<int, int> mdp2(mdp1);
    
    assert(mdp2.get_n_etat() == 2);
    assert(fabs(mdp2.get_P(0, 0, 1) - 0.9) < 0.001);
    assert(fabs(mdp2.get_R(0, 0, 1) - 10.0) < 0.001);
    
    cout << "PASSED\n";
}

void test_assignment_operator() {
    cout << "  Test: Assignment operator... ";
    MDP_parfait<int, int> mdp1, mdp2;
    
    mdp1.set_n_etat(2);
    mdp1.set_m_action(2);
    
    int states[] = {0, 1};
    int actions[] = {0, 1};
    mdp1.set_e(states);
    mdp1.set_a(actions);
    
    mdp1.init_matrices();
    mdp1.set_P(1, 1, 0, 0.5);
    mdp1.set_R(1, 1, 0, -3.0);
    
    mdp2 = mdp1;
    
    assert(mdp2.get_n_etat() == 2);
    assert(fabs(mdp2.get_P(1, 1, 0) - 0.5) < 0.001);
    assert(fabs(mdp2.get_R(1, 1, 0) - (-3.0)) < 0.001);
    
    cout << "PASSED\n";
}

void test_robot_example_values() {
    cout << "  Test: Robot example P/R values... ";
    MDP_parfait<int, int> mdp;
    
    mdp.set_n_etat(2);
    mdp.set_m_action(3);
    
    int states[] = {0, 1};
    int actions[] = {0, 1, 2};
    mdp.set_e(states);
    mdp.set_a(actions);
    
    mdp.init_matrices();
    
    // Set robot example probabilities
    mdp.set_P(0, 0, 0, 0.1);  // P(low | low, search)
    mdp.set_P(0, 0, 1, 0.9);  // P(high | low, search) - emergency
    mdp.set_P(1, 0, 0, 0.9);  // P(low | high, search)
    mdp.set_P(1, 0, 1, 0.1);  // P(high | high, search)
    mdp.set_P(1, 1, 1, 1.0);  // P(high | high, wait)
    mdp.set_P(0, 1, 0, 1.0);  // P(low | low, wait)
    mdp.set_P(0, 2, 1, 1.0);  // P(high | low, recharge)
    
    // Verify probabilities sum to 1 for each (state, action)
    double sum00 = mdp.get_P(0, 0, 0) + mdp.get_P(0, 0, 1);
    double sum10 = mdp.get_P(1, 0, 0) + mdp.get_P(1, 0, 1);
    
    assert(fabs(sum00 - 1.0) < 0.001);
    assert(fabs(sum10 - 1.0) < 0.001);
    
    cout << "PASSED\n";
}

int main() {
    cout << "\n==========================================\n";
    cout << "     MDP_parfait Class Unit Tests        \n";
    cout << "==========================================\n\n";
    
    test_default_constructor();
    test_matrix_initialization();
    test_set_get_P_R();
    test_index_function();
    test_copy_constructor();
    test_assignment_operator();
    test_robot_example_values();
    
    cout << "\n==========================================\n";
    cout << "     All MDP_parfait tests PASSED!       \n";
    cout << "==========================================\n\n";
    
    return 0;
}
