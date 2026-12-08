#include "Circuit.hpp"
#include <cmath>
#include <iomanip>
#include <stdexcept>

namespace {
    constexpr double PI = 3.14159265358979323846;
}
//учимс€ выводить параметры точки
std::ostream& operator<<(std::ostream& os, const SimulationPoint& pt) {
    os << std::scientific << std::setprecision(6)
       << pt.t << ","
       << pt.u_in << ","
       << pt.u_c << ","
       << pt.u_r << ","
       << pt.u_l << ","
       << pt.current;
    return os;
}

RLCCircuit::RLCCircuit(double r, double c, double l)
    : r_(r), c_(c), l_(l) {
     if (r_ <= 0.0 || c_ <= 0.0 || l_ < 0.0) {
        throw std::invalid_argument("Invalid R, C or L values");}}

//резонансна€ частота и добротность контура (не измен€ют данные)
double RLCCircuit::resonantFrequency() const {
    if (l_ == 0.0) {
        return 0.0;
    }
    return 1.0 / (2.0 * PI * std::sqrt(l_ * c_));
}

double RLCCircuit::qualityFactor() const {
    if (l_ == 0.0) {
        return 0.0;
    }
    return (1.0 / r_) * std::sqrt(l_ / c_);
}

double RLCCircuit::cutoffFrequency() const {
    if (l_ == 0.0) {
        return 1.0 / (2.0 * PI * r_ * c_);
    }
    double w0 = 1.0 / std::sqrt(l_ * c_);
    double q = qualityFactor();
    double term = 1.0 - 1.0 / (2.0 * q * q);
    double discriminant = term + std::sqrt(term * term + 1.0);
    return (w0 * std::sqrt(discriminant)) / (2.0 * PI);
}


//численное моделирование методом –унгеЦ утты 4-го пор€дка
StateVector<2> RLCCircuit::rhs(double t, const StateVector<2>& state, const Signal& input) const {
    double u_in = input.value(t);
    double u_c = state[0];
    double current = state[1];

    if (l_ == 0.0) {
        double du_c = (u_in - u_c) / (r_ * c_);
        return StateVector<2>{du_c, 0.0};
    }

    double du_c = current / c_;
    double di = (u_in - u_c - current * r_) / l_;
    return StateVector<2>{du_c, di};
}

std::vector<SimulationPoint> RLCCircuit::simulate(const Signal& input, double t_max, double dt) const {
    if (t_max <= 0.0 || dt <= 0.0 || dt > t_max) {
        throw std::invalid_argument("Invalid time bounds or step size");
    }

    std::size_t steps = static_cast<std::size_t>(t_max / dt);
    std::vector<SimulationPoint> results;
    results.reserve(steps + 1);

    StateVector<2> y{0.0, 0.0};
    double t = 0.0;

    for (std::size_t step = 0; step <= steps; ++step) {
        double u_in = input.value(t);
        double u_c = y[0];
        double current = (l_ == 0.0) ? ((u_in - u_c) / r_) : y[1];
        double u_r = current * r_;
        double u_l = (l_ == 0.0) ? 0.0 : (u_in - u_c - u_r);

        results.push_back(SimulationPoint{t, u_in, u_c, u_r, u_l, current});

        StateVector<2> k1 = rhs(t, y, input);
        StateVector<2> k2 = rhs(t + 0.5 * dt, y + 0.5 * dt * k1, input);
        StateVector<2> k3 = rhs(t + 0.5 * dt, y + 0.5 * dt * k2, input);
        StateVector<2> k4 = rhs(t + dt, y + dt * k3, input);

        y = y + (dt / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4);
        t += dt;
    }

    return results;
}
