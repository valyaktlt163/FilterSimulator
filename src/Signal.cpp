#include "Signal.hpp"
#include <cmath>

constexpr double PI = 3.14159265358979323846;

double SineSignal::value(double t) const {
    return amplitude_ * std::sin(2.0 * PI * frequency_ * t);
}

double CompositeSignal::value(double t) const {
    double sum = 0.0;
    for (const auto& comp : components_) {
        sum += comp->value(t);
    }
    return sum;
}
