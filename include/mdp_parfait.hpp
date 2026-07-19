#ifndef MDPPARFAIT_HPP
#define MDPPARFAIT_HPP

#include "mdp.hpp"
#include <vector>

// Fully known MDP with transition and reward matrices.
template <class S, class A> class MDP_parfait : public MDP<S, A> {
    std::vector<std::vector<double>> P;
    std::vector<std::vector<double>> R;

    int index(int state, int action) const {
        return state * this->m_action + action;
    }

public:
    MDP_parfait() = default;
    MDP_parfait(const MDP_parfait&) = default;
    MDP_parfait(MDP_parfait&&) noexcept = default;
    ~MDP_parfait() override = default;
    MDP_parfait& operator=(const MDP_parfait&) = default;
    MDP_parfait& operator=(MDP_parfait&&) noexcept = default;

    void init_matrices() {
        const auto rows = static_cast<std::size_t>(this->n_etat * this->m_action);
        const auto cols = static_cast<std::size_t>(this->n_etat);
        P.assign(rows, std::vector<double>(cols, 0.0));
        R.assign(rows, std::vector<double>(cols, 0.0));
    }

    double get_P(int state, int action, int next) const {
        return P.at(static_cast<std::size_t>(index(state, action))).at(static_cast<std::size_t>(next));
    }
    void set_P(int state, int action, int next, double value) {
        P.at(static_cast<std::size_t>(index(state, action))).at(static_cast<std::size_t>(next)) = value;
    }
    double get_R(int state, int action, int next) const {
        return R.at(static_cast<std::size_t>(index(state, action))).at(static_cast<std::size_t>(next));
    }
    void set_R(int state, int action, int next, double value) {
        R.at(static_cast<std::size_t>(index(state, action))).at(static_cast<std::size_t>(next)) = value;
    }
    int get_index(int state, int action) const { return index(state, action); }
};

#endif
