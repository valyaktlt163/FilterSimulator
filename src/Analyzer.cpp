#include "Analyzer.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

std::vector<FrequencyPoint> FilterAnalyzer::sweepFrequency(
    const RLCCircuit& circuit,
    double f_min,
    double f_max,
    int num_points
) {

    std::vector<FrequencyPoint> sweep;
    sweep.reserve(static_cast<std::size_t>(num_points));
//логарифмич шаг
    double log_min = std::log10(f_min);
    double log_max = std::log10(f_max);
    double log_step = (log_max - log_min) / (num_points - 1);

    for (int i = 0; i < num_points; ++i) {
        double freq = std::pow(10.0, log_min + i * log_step);
        double period = 1.0 / freq;
//характерное время затузания собсвенных колебаний в контуре
        double tau = (circuit.getL() > 0.0)
            ? (2.0 * circuit.getL() / circuit.getR())
            : (circuit.getR() * circuit.getC());
// время почти полного затузания собственных
        double t_settle = std::max(5.0 * tau, 5.0 * period);
// измерю 3 периода
        double t_total = t_settle + 3.0 * period;
// шаг интегрирования для численного метода
        double dt = t_total / 5000.0;
// синусоида с амплитудой один на вход
        SineSignal source(1.0, freq);
// запускаем нш метод
        auto sim_data = circuit.simulate(source, t_total, dt);

// максимальное значение модуля напряжения после времени почти полного затухания колебаний
        double u_out_max = 0.0;
        for (const auto& pt : sim_data) {
            if (pt.t >= t_settle && std::abs(pt.u_c) > u_out_max) {
                u_out_max = std::abs(pt.u_c);
            }
        }

        sweep.push_back(FrequencyPoint{freq, u_out_max});
    }

    return sweep;
}
