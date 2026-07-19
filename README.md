<div align="center">

# Reinforcement Learning: MDP & Dynamic Programming

<img src="https://img.shields.io/badge/C++-11-blue.svg?style=for-the-badge&logo=cplusplus" alt="C++11">
<img src="https://img.shields.io/badge/Build-CMake-green.svg?style=for-the-badge&logo=cmake" alt="CMake">
<img src="https://img.shields.io/badge/Algorithm-Value%20Iteration-purple.svg?style=for-the-badge" alt="Value Iteration">
<img src="https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge" alt="MIT License">

**A C++ implementation of Markov Decision Processes with Dynamic Programming for optimal policy computation**

[Features](#features) | [Installation](#installation) | [Usage](#usage) | [Architecture](#architecture) | [Results](#results)

</div>

---

## Overview

This project implements a complete **Reinforcement Learning** framework for solving **Markov Decision Processes (MDPs)** using **Dynamic Programming**. It includes a practical example of a robot garbage collector that learns optimal behavior through value iteration.

### Key Concepts

| Concept | Description |
|---------|-------------|
| **MDP** | Markov Decision Process - formal framework for sequential decision making |
| **States (S)** | Possible situations the agent can be in |
| **Actions (A)** | Choices available to the agent |
| **Rewards (R)** | Feedback signal for agent's actions |
| **Policy (mu)** | Strategy mapping states to actions |
| **Value Function (V)** | Expected cumulative reward from each state |

---

## Features

- **Template-based MDP Classes**: Generic implementation supporting any state/action types
- **Perfect MDP**: Full knowledge of transition probabilities and rewards
- **Value Iteration Algorithm**: Find optimal policy through iterative value updates
- **Robot Example**: Complete garbage collector robot with battery management
- **Comprehensive Tests**: Unit tests for all components

---

## Architecture

```
project/
|-- include/
|   |-- mdp.hpp           # Base MDP template class
|   |-- mdp_parfait.hpp   # Perfect MDP with known P and R
|   |-- ProgDym.hpp       # Dynamic Programming solver
|-- src/
|   |-- main.cpp                  # Demo application
|   |-- mdp_parfait_exemple.cpp   # Robot example implementation
|-- test/
|   |-- test_mdp.cpp              # MDP unit tests
|   |-- test_mdp_parfait.cpp      # Perfect MDP tests
|   |-- test_progdym.cpp          # ProgDym tests
|-- docs/
|   |-- robot_state_diagram.png   # State transition diagram
|-- CMakeLists.txt
```

### Class Diagram

```mermaid
classDiagram
    class MDP~S,A~ {
        #int n_etat
        #int m_action
        #S* e
        #A* a
        +get_reset()
        +get_possible_action()
        +get_environnement()
        +get_is_terminal()
        +operator[]()
        +operator()()
    }
    
    class MDP_parfait~S,A~ {
        #double** P
        #double** R
        +get_P()
        +set_P()
        +get_R()
        +set_R()
        +init_matrices()
    }
    
    class ProgDym~S,A~ {
        -double gamma
        -int* tableau_politique
        -double* V
        -MDP_parfait* mdp
        +appliquer_politique()
        +calculer_politique()
        +resolution()
    }
    
    MDP~S,A~ <|-- MDP_parfait~S,A~
    ProgDym~S,A~ --> MDP_parfait~S,A~
```

---

## Mathematical Foundation

### Bellman Optimality Equation

The optimal value function satisfies:

```
V*(s) = max_a [ SUM_s' P(s'|s,a) * (R(s'|s,a) + gamma * V*(s')) ]
```

### Optimal Policy

```
mu*(s) = argmax_a [ SUM_s' P(s'|s,a) * (R(s'|s,a) + gamma * V*(s')) ]
```

Where:
- **gamma** (0 < gamma < 1): Discount factor for future rewards
- **P(s'|s,a)**: Probability of transitioning to state s' from state s with action a
- **R(s'|s,a)**: Reward for the transition

---

## Robot Garbage Collector Example

A simple robot that must manage its battery while collecting garbage.

### State Transition Diagram

<div align="center">
<img src="docs/robot_state_diagram.png" alt="Robot State Diagram" width="600">
</div>

### States and Actions

| State | Description | Available Actions |
|-------|-------------|-------------------|
| LOW (0) | Low battery | SEARCH, WAIT, RECHARGE |
| HIGH (1) | High battery | SEARCH, WAIT |

### Transition Probabilities

| From | Action | To | Probability | Reward |
|------|--------|-----|-------------|--------|
| LOW | SEARCH | LOW | 0.1 | +2 |
| LOW | SEARCH | HIGH | 0.9 | -3 |
| HIGH | SEARCH | LOW | 0.9 | +2 |
| HIGH | SEARCH | HIGH | 0.1 | +2 |
| LOW | WAIT | LOW | 1.0 | +1 |
| HIGH | WAIT | HIGH | 1.0 | +1 |
| LOW | RECHARGE | HIGH | 1.0 | 0 |

---

## Installation

### Prerequisites

- C++17 compatible compiler (g++, clang++, MSVC)
- CMake 3.20+

### Build with CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### Memory-safety build (Linux)

```bash
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
```

---

## Usage

### Run the Demo

```bash
./run
```

**Example output:** rewards vary because the simulator is stochastic.

```
==============================================
  Reinforcement Learning - MDP Robot Example  
==============================================

[1] Creating Robot Garbage Collector MDP...
    States: 2 (LOW=0, HIGH=1)
    Actions: 3 (SEARCH=0, WAIT=1, RECHARGE=2)

[2] Initializing Dynamic Programming solver...
    Discount factor (gamma): 0.9

[3] Running Value Iteration algorithm...

[4] Results:
    Optimal Value Function:
      V(LOW) = 10.00
      V(HIGH) = 11.10

    Optimal Policy:
      LOW -> WAIT
      HIGH -> SEARCH

[5] Comparison Results:
    <stochastic values printed for the current seeded run>
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

---

## Results

### Value Iteration Convergence

The implementation stops when the largest Bellman update is below `1e-6`, or
after 1,000 iterations. Unit tests verify the analytical fixed point of a small
deterministic MDP.

### Policy Performance Comparison

The demo prints an empirical policy-vs-random comparison, but it is a stochastic
illustration rather than a fixed benchmark claim. Reported percentages must be
paired with a seed, number of simulations and confidence interval before they
are used as evidence.

## Safety and validation

State/action arrays, policy values and the transition/reward matrices use
`std::vector`; the robot factory returns `std::unique_ptr`. Copy and assignment
therefore have value semantics and no manual `new[]`/`delete[]` ownership. CI
builds Debug and Release on Linux and Windows, plus an AddressSanitizer and
UndefinedBehaviorSanitizer job on Linux.

---

## API Reference

### MDP Class

```cpp
template <class S, class A> class MDP {
    void set_n_etat(int n);           // Set number of states
    void set_m_action(int m);         // Set number of actions
    void set_e(S* states);            // Set state array
    void set_a(A* actions);           // Set action array
    S operator[](int i);              // Get i-th state
    A operator()(int i);              // Get i-th action
};
```

### MDP_parfait Class

```cpp
template <class S, class A> class MDP_parfait : public MDP<S,A> {
    void init_matrices();                           // Initialize P and R
    void set_P(int s, int a, int sp, double val);   // Set transition probability
    void set_R(int s, int a, int sp, double val);   // Set reward
    double get_P(int s, int a, int sp);             // Get probability
    double get_R(int s, int a, int sp);             // Get reward
};
```

### ProgDym Class

```cpp
template <class S, class A> class ProgDym {
    ProgDym(MDP_parfait<S,A>* mdp, double gamma);   // Constructor
    void resolution();                               // Run value iteration
    void calculer_politique();                       // Compute policy from V
    A appliquer_politique(S state);                  // Get action for state
};
```

---

## Animated Simulation

### Value Iteration Algorithm Flow

<div align="center">
<img src="docs/value_iteration.png" alt="Value Iteration Algorithm" width="700">
</div>

### Robot Behavior Simulation

The following shows how the optimal policy guides the robot's behavior:

<div align="center">
<img src="docs/robot_simulation.png" alt="Robot Simulation" width="800">
</div>

**Optimal Behavior Pattern:**
1. **LOW Battery** -> RECHARGE (avoid emergency shutdown penalty)
2. **HIGH Battery** -> SEARCH (maximize garbage collection)
3. Battery drains while searching -> return to step 1

This learned behavior significantly outperforms random action selection, demonstrating the power of dynamic programming in reinforcement learning.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

<div align="center">

**Paris-Dauphine University | Applied Mathematics L3 | Semester 6 Project**

</div>
