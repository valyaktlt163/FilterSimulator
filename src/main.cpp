#include "Circuit.hpp"
#include "Experiments.hpp"
#include "Signal.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>

int main() {
    int mode = 1;
    std::cout << "Select mode:\n";
    std::cout << "1 - Noise filtering (default)\n";
    std::cout << "2 - Step response (different R)\n";
    std::cout << "3 - Analytical comparison\n";
    std::cout << "Enter mode: ";
    std::cin >> mode;
//новые режимы
    if (mode == 2) {
        runStepResponseExperiment();
        std::system("python scripts/plot.py 2");
        return 0;
    }

    if (mode == 3) {
        runAnalyticalComparison();
        std::system("python scripts/plot.py 3");
        return 0;
    }

    double r = 0.0;
    double c_uf = 0.0;
    double l_mh = 0.0;
    double f_signal = 0.0;
    double f_noise = 0.0;

    std::cout << "Enter resistance R in Ohm (recommended 50 - 200): ";
    std::cin >> r;
    std::cout << "Enter capacitance C in uF (recommended 0.5 - 5): ";
    std::cin >> c_uf;
    std::cout << "Enter inductance L in mH (recommended 5 - 30, or 0 for RC): ";
    std::cin >> l_mh;

    std::cout << "Enter main signal frequency in Hz (recommended 200 - 600): ";
    std::cin >> f_signal;
    std::cout << "Enter noise frequency in Hz (recommended 5000 - 15000): ";
    std::cin >> f_noise;

    RLCCircuit circuit(r, c_uf * 1e-6, l_mh * 1e-3);

    CompositeSignal signal;
    signal.addComponent(std::make_unique<SineSignal>(5.0, f_signal));
    signal.addComponent(std::make_unique<SineSignal>(2.0, f_noise));

    double t_max = 5.0 / f_signal;
    double dt = t_max / 5000.0;

    auto results = circuit.simulate(signal, t_max, dt);

    std::ofstream file("transient.csv");
    file << "t,u_in,u_c,current\n";
    for (const auto& pt : results) {
        file << pt << "\n";
    }
    file.close();

    std::cout << "Saved to transient.csv. Opening plot...\n";
    std::system("python scripts/plot.py 1");

    return 0;
}
