#ifndef METRICS_HPP
#define METRICS_HPP

#include <iostream>

struct Metrics {
    int totalGenerated = 0;
    int stored = 0;
    int dropped = 0;
    int peakUsage = 0;

    void print() const {
        std::cout << "\n=== Diagnostics ===\n";
        std::cout << "Generated   : " << totalGenerated << "\n";
        std::cout << "Stored      : " << stored << "\n";
        std::cout << "Dropped     : " << dropped << "\n";
        std::cout << "Peak usage  : " << peakUsage << "\n";
    }
};

#endif