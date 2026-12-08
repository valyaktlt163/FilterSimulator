#ifndef ANALYZER_HPP
#define ANALYZER_HPP

#include "Circuit.hpp"
#include <vector>

struct FrequencyPoint {
    double frequency;
    double gain;
};

class FilterAnalyzer {
public:
    static std::vector<FrequencyPoint> sweepFrequency(
        const RLCCircuit& circuit,
        double f_min,
        double f_max,
        int num_points
    );
};

#endif

