#ifndef CIRCUIT_HPP
#define CIRCUIT_HPP

#include "Signal.hpp"
#include "StateVector.hpp"
#include <ostream>
#include <vector>

struct SimulationPoint {
    double t;
    double u_in;
    double u_c;
    double u_r;
    double u_l;
    double current;
};

std::ostream& operator<<(std::ostream& os, const SimulationPoint& pt);

class RLCCircuit {
private:
    double r_;
    double c_;
    double l_;

    StateVector<2> rhs(double t, const StateVector<2>& state, const Signal& input) const;

public:
    RLCCircuit(double r, double c, double l);

    double getR() const { return r_; }
    double getC() const { return c_; }
    double getL() const { return l_; }

    double resonantFrequency() const;
    double qualityFactor() const;
    double cutoffFrequency() const;

    std::vector<SimulationPoint> simulate(const Signal& input, double t_max, double dt) const;
};

#endif
