#ifndef PROGDYM_HPP
#define PROGDYM_HPP

#include "mdp_parfait.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <vector>

template <class S, class A> class ProgDym {
    double gamma{0.9};
    std::vector<int> policy;
    std::vector<double> values;
    MDP_parfait<S, A>* mdp{nullptr}; // non-owning; caller controls model lifetime

    void ensure_ready() const {
        if (!mdp) throw std::logic_error("MDP model is not configured");
        if (mdp->get_n_etat() <= 0 || mdp->get_m_action() <= 0)
            throw std::logic_error("MDP must contain states and actions");
    }

public:
    ProgDym() = default;
    ProgDym(const ProgDym&) = default;
    ProgDym(ProgDym&&) noexcept = default;
    ProgDym& operator=(const ProgDym&) = default;
    ProgDym& operator=(ProgDym&&) noexcept = default;
    ~ProgDym() = default;

    explicit ProgDym(MDP_parfait<S, A>* model, double discount = 0.9)
        : gamma(discount), mdp(model) {
        ensure_ready();
        set_gamma(discount);
        policy.assign(static_cast<std::size_t>(mdp->get_n_etat()), 0);
        values.assign(static_cast<std::size_t>(mdp->get_n_etat()), 0.0);
    }

    double get_gamma() const noexcept { return gamma; }
    void set_gamma(double value) {
        if (value < 0.0 || value >= 1.0) throw std::invalid_argument("gamma must be in [0, 1)");
        gamma = value;
    }
    double get_V(int state) const { return values.at(static_cast<std::size_t>(state)); }
    int get_politique(int state) const { return policy.at(static_cast<std::size_t>(state)); }

    A appliquer_politique(S state) const {
        ensure_ready();
        for (int i = 0; i < mdp->get_n_etat(); ++i) {
            if ((*mdp)[i] == state) return (*mdp)(policy.at(static_cast<std::size_t>(i)));
        }
        throw std::out_of_range("state is not part of the MDP");
    }

    void calculer_politique() {
        ensure_ready();
        for (int state = 0; state < mdp->get_n_etat(); ++state) {
            double best_value = -std::numeric_limits<double>::infinity();
            int best_action = 0;
            for (int action = 0; action < mdp->get_m_action(); ++action) {
                double candidate = 0.0;
                for (int next = 0; next < mdp->get_n_etat(); ++next) {
                    candidate += mdp->get_P(state, action, next) *
                                 (mdp->get_R(state, action, next) + gamma * values.at(next));
                }
                if (candidate > best_value) {
                    best_value = candidate;
                    best_action = action;
                }
            }
            policy.at(state) = best_action;
        }
    }

    void resolution() {
        ensure_ready();
        constexpr double epsilon = 1e-6;
        constexpr int max_iterations = 1000;
        for (int iteration = 0; iteration < max_iterations; ++iteration) {
            const auto previous = values;
            double largest_delta = 0.0;
            for (int state = 0; state < mdp->get_n_etat(); ++state) {
                double best = -std::numeric_limits<double>::infinity();
                for (int action = 0; action < mdp->get_m_action(); ++action) {
                    double candidate = 0.0;
                    for (int next = 0; next < mdp->get_n_etat(); ++next) {
                        candidate += mdp->get_P(state, action, next) *
                                     (mdp->get_R(state, action, next) + gamma * previous.at(next));
                    }
                    best = std::max(best, candidate);
                }
                values.at(state) = best;
                largest_delta = std::max(largest_delta, std::fabs(previous.at(state) - best));
            }
            if (largest_delta <= epsilon) break;
        }
        calculer_politique();
    }

    double tester_politique(int max_steps = 100) {
        ensure_ready();
        double total = 0.0;
        S state = mdp->get_reset(mdp->get_n_etat());
        for (int step = 0; step < max_steps && !mdp->get_is_terminal(state, step); ++step) {
            const A action = appliquer_politique(state);
            double reward = 0.0;
            S next{};
            mdp->get_environnement(state, action, reward, next);
            total += reward;
            state = next;
        }
        return total;
    }

    double tester_random(int max_steps = 100) {
        ensure_ready();
        double total = 0.0;
        S state = mdp->get_reset(mdp->get_n_etat());
        for (int step = 0; step < max_steps && !mdp->get_is_terminal(state, step); ++step) {
            const auto actions = mdp->get_possible_action(state);
            if (actions.empty()) break;
            const A action = actions.at(static_cast<std::size_t>(std::rand()) % actions.size());
            double reward = 0.0;
            S next{};
            mdp->get_environnement(state, action, reward, next);
            total += reward;
            state = next;
        }
        return total;
    }
};

#endif
