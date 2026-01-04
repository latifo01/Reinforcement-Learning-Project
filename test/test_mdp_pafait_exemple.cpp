#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "mdp.hpp"
#include "mdp_parfait.hpp"
#include "ProgDym.hpp"

using namespace std;

// Include the robot example functions
extern MDP_parfait<int, int>* create_robot_mdp();
extern const char* get_action_name(int action);
extern const char* get_state_name(int state);

void test_robot_mdp_creation() {
    cout << "  Test: Robot MDP creation... ";
    MDP_parfait<int, int>* mdp = create_robot_mdp();
    
    assert(mdp->get_n_etat() == 2);
    assert(mdp->get_m_action() == 3);
    
    delete mdp;
    cout << "PASSED\n";
}

void test_robot_probabilities() {
    cout << "  Test: Robot transition probabilities... ";
    MDP_parfait<int, int>* mdp = create_robot_mdp();
    
    // P(low | low, search) = 0.1
    assert(fabs(mdp->get_P(0, 0, 0) - 0.1) < 0.001);
    // P(high | low, search) = 0.9
    assert(fabs(mdp->get_P(0, 0, 1) - 0.9) < 0.001);
    
    // P(high | low, recharge) = 1.0
    assert(fabs(mdp->get_P(0, 2, 1) - 1.0) < 0.001);
    
    delete mdp;
    cout << "PASSED\n";
}

void test_robot_rewards() {
    cout << "  Test: Robot reward values... ";
    MDP_parfait<int, int>* mdp = create_robot_mdp();
    
    // R(high | low, search) = -3 (emergency penalty)
    assert(fabs(mdp->get_R(0, 0, 1) - (-3.0)) < 0.001);
    
    // R(low | high, search) = 2 (found garbage)
    assert(fabs(mdp->get_R(1, 0, 0) - 2.0) < 0.001);
    
    // R(high | low, recharge) = 0
    assert(fabs(mdp->get_R(0, 2, 1) - 0.0) < 0.001);
    
    delete mdp;
    cout << "PASSED\n";
}

void test_robot_optimal_policy() {
    cout << "  Test: Robot optimal policy... ";
    MDP_parfait<int, int>* mdp = create_robot_mdp();
    ProgDym<int, int> prog(mdp, 0.9);
    
    prog.resolution();
    
    // With gamma=0.9, the optimal policy should be:
    // - LOW battery: RECHARGE (action 2) or WAIT (action 1)
    // - HIGH battery: SEARCH (action 0)
    
    int policy_high = prog.get_politique(1);  // State 1 = HIGH
    assert(policy_high == 0);  // Should search when battery is high
    
    delete mdp;
    cout << "PASSED\n";
}

void test_robot_policy_vs_random() {
    cout << "  Test: Policy vs Random comparison... ";
    srand(42);  // Fixed seed for reproducibility
    
    MDP_parfait<int, int>* mdp = create_robot_mdp();
    ProgDym<int, int> prog(mdp, 0.9);
    
    prog.resolution();
    
    // Run multiple simulations
    const int NUM_SIMS = 50;
    double policy_total = 0.0;
    double random_total = 0.0;
    
    for (int sim = 0; sim < NUM_SIMS; sim++) {
        // Policy simulation
        int state = rand() % 2;
        double policy_reward = 0.0;
        for (int t = 0; t < 30; t++) {
            int action = prog.get_politique(state);
            // Simplified reward calculation
            if (action == 0) {  // Search
                if (state == 1) policy_reward += 2.0;
                else policy_reward += (rand() % 10 < 1) ? 2.0 : -3.0;
                state = (state == 1) ? ((rand() % 10 < 9) ? 0 : 1) : ((rand() % 10 < 1) ? 0 : 1);
            } else if (action == 1) {  // Wait
                policy_reward += 1.0;
            } else {  // Recharge
                state = 1;
            }
        }
        policy_total += policy_reward;
        
        // Random simulation
        state = rand() % 2;
        double random_reward = 0.0;
        for (int t = 0; t < 30; t++) {
            int action = rand() % (state == 0 ? 3 : 2);
            if (action == 0) {
                if (state == 1) random_reward += 2.0;
                else random_reward += (rand() % 10 < 1) ? 2.0 : -3.0;
                state = (state == 1) ? ((rand() % 10 < 9) ? 0 : 1) : ((rand() % 10 < 1) ? 0 : 1);
            } else if (action == 1) {
                random_reward += 1.0;
            } else {
                state = 1;
            }
        }
        random_total += random_reward;
    }
    
    // Policy should perform better than random on average
    double policy_avg = policy_total / NUM_SIMS;
    double random_avg = random_total / NUM_SIMS;
    
    cout << "(Policy: " << policy_avg << ", Random: " << random_avg << ")... ";
    assert(policy_avg >= random_avg);
    
    delete mdp;
    cout << "PASSED\n";
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    
    cout << "\n===========================================\n";
    cout << "   Robot Example Integration Tests         \n";
    cout << "===========================================\n\n";
    
    test_robot_mdp_creation();
    test_robot_probabilities();
    test_robot_rewards();
    test_robot_optimal_policy();
    test_robot_policy_vs_random();
    
    cout << "\n===========================================\n";
    cout << "   All Robot Example tests PASSED!         \n";
    cout << "===========================================\n\n";
    
    return 0;
}
