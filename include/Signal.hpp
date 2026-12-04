#ifndef SIGNAL_HPP
#define SIGNAL_HPP

#include <memory>
#include <vector>

//класс сигнала
class Signal {
public:
    virtual ~Signal() = default;
    virtual double value(double t) const = 0;
};

//  синусоида
class SineSignal : public Signal {
private:
    double amplitude_;
    double frequency_;

public:
    SineSignal(double amplitude, double frequency)
        : amplitude_(amplitude), frequency_(frequency) {}

    double value(double t) const override;
};

// Составной сигнал: (полезный сигнал + шум)
class CompositeSignal : public Signal {
private:
    std::vector<std::unique_ptr<Signal>> components_;

public:
    void addComponent(std::unique_ptr<Signal> signal) {
        components_.push_back(std::move(signal));
    }

    double value(double t) const override;
};

#endif

