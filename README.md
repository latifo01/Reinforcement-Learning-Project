# Reinforcement Learning: MDP & Dynamic Programming

A compact C++17 implementation of a finite Markov Decision Process and value
iteration, hardened after an ownership and reproducibility audit.

[Audit correction](#audit-correction-and-engineering-decisions) | [Build](#installation) | [Tests](#run-tests) | [Evidence limits](#evidence-boundary-and-known-limitations)

---

## Overview

This project implements a small educational framework for solving finite
**Markov Decision Processes (MDPs)** with **Dynamic Programming**. A robot
garbage-collector example makes the transition, reward and policy tables
inspectable.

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

## Audit correction and engineering decisions

The original coursework version mixed manual allocation with shallow copying.
All four test executables could therefore terminate with memory errors, so its
performance claim was not defensible. This revision keeps the algorithm small
while making its ownership and verification path explicit.

| Decision | Rejected alternative | Why |
|----------|----------------------|-----|
| Own states, actions, matrices, values and policy with `std::vector` | Raw `new[]`/`delete[]` buffers | Copy/move behavior is defined and container bounds can be checked. |
| Return the robot model with `std::unique_ptr` | Transfer an undocumented raw owning pointer | The factory's ownership contract is visible in the type. |
| Keep `ProgDym`'s model pointer non-owning | Make the solver silently own the model | The caller controls model lifetime; the limitation is documented below. |
| Test Debug and Release on Linux and Windows, plus ASan/UBSan on Linux | Treat one local build as proof | Catches configuration-specific failures and memory/undefined behavior. |
| Verify an analytical fixed point | Present one stochastic demo percentage | Gives the value-iteration test a deterministic oracle. |

Reviewer path: start with `include/mdp.hpp`, `include/mdp_parfait.hpp` and
`include/ProgDym.hpp`; then read `test/test_progdym.cpp` and
`.github/workflows/ci.yml`.

---

## Features

- **Template-based MDP Classes**: Generic implementation supporting any state/action types
- **Perfect MDP**: Full knowledge of transition probabilities and rewards
- **Value Iteration Algorithm**: Find optimal policy through iterative value updates
- **Robot Example**: Complete garbage collector robot with battery management
- **Deterministic Tests**: Container, matrix, policy and analytical fixed-point checks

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
        #vector~S~ e
        #vector~A~ a
        +get_reset()
        +get_possible_action()
        +get_environnement()
        +get_is_terminal()
        +operator[]()
        +operator()()
    }
    
    class MDP_parfait~S,A~ {
        -vector~vector~double~~ P
        -vector~vector~double~~ R
        +get_P()
        +set_P()
        +get_R()
        +set_R()
        +init_matrices()
    }
    
    class ProgDym~S,A~ {
        -double gamma
        -vector~int~ policy
        -vector~double~ values
        -MDP_parfait* mdp (non-owning)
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

## Verification evidence

### Value Iteration Convergence

The implementation stops when the largest Bellman update is below `1e-6`, or
after 1,000 iterations. Unit tests verify the analytical fixed point of a small
deterministic MDP.

### Policy Performance Comparison

The demo prints an empirical policy-vs-random comparison, but it is a stochastic
illustration rather than a fixed benchmark claim. Reported percentages must be
paired with a seed, number of simulations and confidence interval before they
are used as evidence.

### Safety and validation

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
    void set_e(std::vector<S> states);       // Own state values
    void set_a(std::vector<A> actions);      // Own action values
    const S& operator[](int i) const;        // Bounds-checked state access
    const A& operator()(int i) const;        // Bounds-checked action access
    std::vector<A> get_possible_action(S) const;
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
    explicit ProgDym(MDP_parfait<S,A>* mdp, double gamma = 0.9);
    void resolution();                        // Run value iteration
    void calculer_politique();                // Compute policy from V
    A appliquer_politique(S state) const;     // Get action for state
};
```

---

## Visual explanation

### Value Iteration Algorithm Flow

<div align="center">
<img src="docs/value_iteration.png" alt="Value Iteration Algorithm" width="700">
</div>

### Robot Behavior Simulation

The following shows how the optimal policy guides the robot's behavior:

<div align="center">
<img src="docs/robot_simulation.png" alt="Robot Simulation" width="800">
</div>

These figures explain the intended state transitions and algorithm flow. The
current policy must be read from the executable output because it depends on
the encoded transition and reward tables; the figures are not empirical
performance results.

---

## Evidence boundary and known limitations

- This is a two-state educational MDP with a fully known model, not a learned
  policy from observational data and not a production RL system.
- The deterministic tests establish container behavior, policy calculation and
  one analytical value-iteration result. They do not establish performance on
  larger state spaces.
- The demo's policy-versus-random totals are stochastic. A comparison requires
  an explicit seed, repeated simulations and uncertainty intervals before it
  can support a numerical claim.
- `ProgDym` holds a non-owning pointer. The model must outlive the solver; a
  future API could encode this relationship with a reference or other
  non-null lifetime-aware abstraction.
- Transition rows are assumed to be valid probability distributions. Input
  validation for non-negativity and row sums is a sensible next extension.

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

<div align="center">

**Paris-Dauphine University | Applied Mathematics L3 | Semester 6 Project**

</div>
