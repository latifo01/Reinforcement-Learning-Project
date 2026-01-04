#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "mdp.hpp"
#include "mdp_parfait.hpp"
#include "ProgDym.hpp"

using namespace std;

// Simple test MDP setup
MDP_parfait<int, int>* create_test_mdp() {
    MDP_parfait<int, int>* mdp = new MDP_parfait<int, int>();
    
    mdp->set_n_etat(2);
    mdp->set_m_action(2);
    
    int states[] = {0, 1};
    int actions[] = {0, 1};
    mdp->set_e(states);
    mdp->set_a(actions);
    
    mdp->init_matrices();
    
    // Simple deterministic transitions
    mdp->set_P(0, 0, 1, 1.0);  // From 0, action 0 -> go to 1
    mdp->set_P(0, 1, 0, 1.0);  // From 0, action 1 -> stay at 0
    mdp->set_P(1, 0, 0, 1.0);  // From 1, action 0 -> go to 0
    mdp->set_P(1, 1, 1, 1.0);  // From 1, action 1 -> stay at 1
    
    // Rewards: high reward for being in state 1
    mdp->set_R(0, 0, 1, 10.0);  // Good reward for going to 1
    mdp->set_R(0, 1, 0, 0.0);
    mdp->set_R(1, 0, 0, -5.0);  // Penalty for leaving 1
    mdp->set_R(1, 1, 1, 5.0);   // Reward for staying at 1
    
    return mdp;
}

void test_default_constructor() {
    cout << "  Test: Default constructor... ";
    ProgDym<int, int> prog;
    assert(prog.get_gamma() == 0.9);
    cout << "PASSED\n";
}

void test_constructor_with_mdp() {
    cout << "  Test: Constructor with MDP... ";
    MDP_parfait<int, int>* mdp = create_test_mdp();
    ProgDym<int, int> prog(mdp, 0.95);
    
    assert(prog.get_gamma() == 0.95);
    assert(prog.get_V(0) == 0.0);
    assert(prog.get_V(1) == 0.0);
    
    delete mdp;
    cout << "PASSED\n";
}

void test_value_iteration() {
    cout << "  Test: Value Iteration convergence... ";
    MDP_parfait<int, int>* mdp = create_test_mdp();
    ProgDym<int, int> prog(mdp, 0.9);
    
    prog.resolution();
    
    // After convergence, V(1) should be higher than V(0) because
    // state 1 has better rewards
    assert(prog.get_V(1) > prog.get_V(0));
    
    delete mdp;
    cout << "PASSED\n";
}

void test_policy_computation() {
    cout << "  Test: Policy computation... ";
    MDP_parfait<int, int>* mdp = create_test_mdp();
    ProgDym<int, int> prog(mdp, 0.9);
    
    prog.resolution();
    
    // From state 0, optimal action should be 0 (go to state 1 for reward)
    assert(prog.get_politique(0) == 0);
    
    // From state 1, optimal action should be 1 (stay for reward)
    assert(prog.get_politique(1) == 1);
    
    delete mdp;
    cout << "PASSED\n";
}

void test_gamma_effect() {
    cout << "  Test: Gamma effect on values... ";
    MDP_parfait<int, int>* mdp1 = create_test_mdp();
    MDP_parfait<int, int>* mdp2 = create_test_mdp();
    
    ProgDym<int, int> prog1(mdp1, 0.5);  // Low gamma
    ProgDym<int, int> prog2(mdp2, 0.99); // High gamma
    
    prog1.resolution();
    prog2.resolution();
    
    // Higher gamma should lead to higher values (more future consideration)
    assert(prog2.get_V(1) > prog1.get_V(1));
    
    delete mdp1;
    delete mdp2;
    cout << "PASSED\n";
}

void test_apply_policy() {
    cout << "  Test: Apply policy... ";
    MDP_parfait<int, int>* mdp = create_test_mdp();
    ProgDym<int, int> prog(mdp, 0.9);
    
    prog.resolution();
    
    // Apply policy for state 0 should return action 0
    int action0 = prog.appliquer_politique(0);
    assert(action0 == 0);
    
    // Apply policy for state 1 should return action 1
    int action1 = prog.appliquer_politique(1);
    assert(action1 == 1);
    
    delete mdp;
    cout << "PASSED\n";
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    cout << "\n========================================\n";
    cout << "      ProgDym Class Unit Tests         \n";
    cout << "========================================\n\n";
    
    test_default_constructor();
    test_constructor_with_mdp();
    test_value_iteration();
    test_policy_computation();
    test_gamma_effect();
    test_apply_policy();
    
    cout << "\n========================================\n";
    cout << "     All ProgDym tests PASSED!         \n";
    cout << "========================================\n\n";
    
    return 0;
}
