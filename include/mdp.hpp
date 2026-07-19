#ifndef MDP_HPP
#define MDP_HPP

#include <stdexcept>
#include <vector>

// Generic Markov Decision Process. State/action storage is owned by vectors;
// callback results are returned by value, so no caller-managed arrays remain.
template <class S, class A> class MDP {
public:
    using ResetFn = S (*)(const std::vector<S>&);
    using PossibleActionFn = std::vector<A> (*)(S);
    using EnvironmentFn = S (*)(S, A, double&, S&);
    using TerminalFn = bool (*)(S, int);

protected:
    int n_etat{0};
    int m_action{0};
    std::vector<S> e;
    std::vector<A> a;
    ResetFn reset{nullptr};
    PossibleActionFn possible_action{nullptr};
    EnvironmentFn environnement{nullptr};
    TerminalFn is_terminal{nullptr};

public:
    MDP() = default;
    MDP(const MDP&) = default;
    MDP(MDP&&) noexcept = default;
    virtual ~MDP() = default;
    MDP& operator=(const MDP&) = default;
    MDP& operator=(MDP&&) noexcept = default;

    int get_n_etat() const noexcept { return n_etat; }
    int get_m_action() const noexcept { return m_action; }
    const S* get_e() const noexcept { return e.empty() ? nullptr : e.data(); }
    const A* get_a() const noexcept { return a.empty() ? nullptr : a.data(); }

    void set_n_etat(int value) {
        if (value < 0) throw std::invalid_argument("state count cannot be negative");
        n_etat = value;
    }
    void set_m_action(int value) {
        if (value < 0) throw std::invalid_argument("action count cannot be negative");
        m_action = value;
    }
    void set_e(const S* values) {
        if (n_etat > 0 && values == nullptr) throw std::invalid_argument("states cannot be null");
        if (n_etat == 0) { e.clear(); return; }
        e.assign(values, values + n_etat);
    }
    void set_e(std::vector<S> values) {
        n_etat = static_cast<int>(values.size());
        e = std::move(values);
    }
    void set_a(const A* values) {
        if (m_action > 0 && values == nullptr) throw std::invalid_argument("actions cannot be null");
        if (m_action == 0) { a.clear(); return; }
        a.assign(values, values + m_action);
    }
    void set_a(std::vector<A> values) {
        m_action = static_cast<int>(values.size());
        a = std::move(values);
    }

    S get_reset(int) const {
        if (!reset) throw std::logic_error("reset callback is not configured");
        return reset(e);
    }
    std::vector<A> get_possible_action(S state) const {
        if (!possible_action) throw std::logic_error("possible_action callback is not configured");
        return possible_action(state);
    }
    S get_environnement(S state, A action, double& reward, S& next) const {
        if (!environnement) throw std::logic_error("environment callback is not configured");
        return environnement(state, action, reward, next);
    }
    bool get_is_terminal(S state, int step) const {
        if (!is_terminal) throw std::logic_error("terminal callback is not configured");
        return is_terminal(state, step);
    }

    void set_reset(ResetFn fn) noexcept { reset = fn; }
    void set_possible_action(PossibleActionFn fn) noexcept { possible_action = fn; }
    void set_environnement(EnvironmentFn fn) noexcept { environnement = fn; }
    void set_is_terminal(TerminalFn fn) noexcept { is_terminal = fn; }

    const S& operator[](int index) const { return e.at(static_cast<std::size_t>(index)); }
    const A& operator()(int index) const { return a.at(static_cast<std::size_t>(index)); }
};

#endif
