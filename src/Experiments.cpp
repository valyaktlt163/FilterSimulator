#include "Experiments.hpp"
#include "Circuit.hpp"
#include "Signal.hpp"
#include <cmath>
#include <fstream>
#include <iostream>

constexpr double PI = 3.14159265358979323846;


//3 ступеньки для трех сопр
void saveStep(std::ofstream& file, double r, double c, double l, const Signal& step) {
    RLCCircuit circuit(r, c, l);
    std::cout << "R = " << r << " Ohm, Q = " << circuit.qualityFactor() << "\n";

    auto points = circuit.simulate(step, 0.005, 1e-6);
    for (const auto& pt : points) {
        file << r << "," << pt.t << "," << pt.u_c << "," << pt.current << "," << r * pt.current << "\n";
    }
}

void runStepResponseExperiment() {
    double c = 1e-6;
    double l = 10e-3;
    StepSignal step(5.0, 0.0);

    std::ofstream file("step_response.csv");
    file << "r,t,u_c,current,u_r\n";

    saveStep(file, 20.0, c, l, step);
    saveStep(file, 200.0, c, l, step);
    saveStep(file, 500.0, c, l, step);

    file.close();
}

double exactSine(double t, double u0, double freq, double r, double c, double l) {
    double w = 2.0 * PI * freq;
    double w0 = 1.0 / std::sqrt(l * c);
    double gamma = r / (2.0 * l);

    double dw2 = w0 * w0 - w * w;
    double denom = dw2 * dw2 + 4.0 * gamma * gamma * w * w;

    //вынужденнные
    double a = u0 * w0 * w0 * dw2 / denom;
    double b = -u0 * w0 * w0 * (2.0 * gamma * w) / denom;
    double u_forced = a * std::sin(w * t) + b * std::cos(w * t);

    //свободные (экспоненц затухание)
    double wd = std::sqrt(w0 * w0 - gamma * gamma);
    double c1 = -b;
    double c2 = (gamma * c1 - a * w) / wd;
    double u_free = std::exp(-gamma * t) * (c1 * std::cos(wd * t) + c2 * std::sin(wd * t));

    return u_forced + u_free;
}

void runAnalyticalComparison() {
    double r = 50.0, c = 1e-6, l = 10e-3;
    RLCCircuit circuit(r, c, l);
    SineSignal sine(5.0, 500.0);

    auto points = circuit.simulate(sine, 0.01, 2e-5);
    double max_err = 0.0;

    std::ofstream file("analytical.csv");
    file << "t,u_num,u_exact\n";

    for (const auto& pt : points) {
        double exact = exactSine(pt.t, 5.0, 500.0, r, c, l);
        double err = std::abs(pt.u_c - exact);
        if (err > max_err) max_err = err;
        file << pt.t << "," << pt.u_c << "," << exact << "\n";
    }

    file.close();
    std::cout << "dt = 2e-5 -> max error = " << max_err << " V\n";
}
