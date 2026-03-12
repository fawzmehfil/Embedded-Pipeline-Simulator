#include <cstddef>
#include <iostream>
#include "sample.hpp"
#include "ring_buffer.hpp"
#include "metrics.hpp"

int main() {
    constexpr std::size_t BUFFER_CAPACITY = 5;
    constexpr int TOTAL_TICKS = 15;

    RingBuffer<Sample, BUFFER_CAPACITY> buffer;
    Metrics metrics;

    std::cout << "Embedded-Style Data Pipeline Simulation\n";
    std::cout << "Buffer capacity: " << BUFFER_CAPACITY << "\n";
    std::cout << "Total ticks    : " << TOTAL_TICKS << "\n";

    for (int tick = 1; tick <= TOTAL_TICKS; ++tick) {

        std::cout << "\n--- Tick " << tick << " ---\n";

        // Generate a new sample
        Sample s{tick, (tick * 7 + 13) % 100};
        ++metrics.totalGenerated;

        std::cout << "Generated sample: {tick=" << s.tick
                  << ", value=" << s.value << "}\n";

        // Try storing the sample
        if (buffer.push(s)) {
            ++metrics.stored;
            std::cout << "Stored in ring buffer\n";
        } else {
            ++metrics.dropped;
            std::cout << "Buffer full -> sample dropped\n";
        }

        // Every 3 ticks, handle one buffered sample
        if (tick % 3 == 0) {
            Sample handled;
            if (buffer.pop(handled)) {
                std::cout << "Handled buffered sample from tick "
                          << handled.tick << "\n";
            }
        }

        // Track peak buffer usage
        if (static_cast<int>(buffer.size()) > metrics.peakUsage) {
            metrics.peakUsage = static_cast<int>(buffer.size());
        }

        std::cout << "Buffer usage: "
                  << buffer.size() << "/" << buffer.capacity() << "\n";

        // Print diagnostics periodically
        if (tick % 5 == 0 && tick != TOTAL_TICKS) {
            metrics.print();
        }
    }

    metrics.print();

    return 0;
}