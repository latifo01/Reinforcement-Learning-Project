#include "robot_example.hpp"

#include <cstdlib>
#include <vector>

void init_P(MDP_parfait<int, int>& mdp) {
    mdp.set_P(0, 0, 0, 0.1); mdp.set_P(0, 0, 1, 0.9);
    mdp.set_P(1, 0, 0, 0.9); mdp.set_P(1, 0, 1, 0.1);
    mdp.set_P(1, 1, 1, 1.0); mdp.set_P(0, 1, 0, 1.0);
    mdp.set_P(0, 2, 1, 1.0);
}

void init_R(MDP_parfait<int, int>& mdp) {
    mdp.set_R(0, 0, 0, 2.0); mdp.set_R(0, 0, 1, -3.0);
    mdp.set_R(1, 0, 0, 2.0); mdp.set_R(1, 0, 1, 2.0);
    mdp.set_R(1, 1, 1, 1.0); mdp.set_R(0, 1, 0, 1.0);
    mdp.set_R(0, 2, 1, 0.0);
}

int robot_reset(const std::vector<int>& states) {
    return states.at(static_cast<std::size_t>(std::rand()) % states.size());
}

std::vector<int> robot_possible_action(int state) {
    return state == 0 ? std::vector<int>{0, 1, 2} : std::vector<int>{0, 1};
}

int robot_environnement(int state, int action, double& reward, int& next) {
    const double probability = static_cast<double>(std::rand()) / RAND_MAX;
    if (state == 0 && action == 0) {
        next = probability <= 0.1 ? 0 : 1; reward = next == 0 ? 2.0 : -3.0;
    } else if (state == 1 && action == 0) {
        next = probability <= 0.9 ? 0 : 1; reward = 2.0;
    } else if (action == 1) {
        next = state; reward = 1.0;
    } else if (state == 0 && action == 2) {
        next = 1; reward = 0.0;
    } else {
        next = state; reward = 0.0;
    }
    return next;
}

bool robot_is_terminal(int, int step) { return step > 30; }

std::unique_ptr<MDP_parfait<int, int>> create_robot_mdp() {
    auto mdp = std::make_unique<MDP_parfait<int, int>>();
    mdp->set_e(std::vector<int>{0, 1});
    mdp->set_a(std::vector<int>{0, 1, 2});
    mdp->init_matrices();
    init_P(*mdp); init_R(*mdp);
    mdp->set_reset(robot_reset);
    mdp->set_possible_action(robot_possible_action);
    mdp->set_environnement(robot_environnement);
    mdp->set_is_terminal(robot_is_terminal);
    return mdp;
}

const char* get_action_name(int action) {
    switch (action) {
        case 0: return "SEARCH"; case 1: return "WAIT"; case 2: return "RECHARGE";
        default: return "UNKNOWN";
    }
}

const char* get_state_name(int state) { return state == 0 ? "LOW" : "HIGH"; }
