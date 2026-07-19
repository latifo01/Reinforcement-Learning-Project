#ifndef ROBOT_EXAMPLE_HPP
#define ROBOT_EXAMPLE_HPP

#include "mdp_parfait.hpp"
#include <memory>

std::unique_ptr<MDP_parfait<int, int>> create_robot_mdp();
const char* get_action_name(int action);
const char* get_state_name(int state);

#endif
