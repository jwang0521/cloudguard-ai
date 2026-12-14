#include "cpu_monitor.h"

#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <thread>

int main() {
    std::cout << "CloudGuard AI Monitoring Agent\n";

    try {
        cloudguard::CpuMonitor cpuMonitor;

        // Collect the initial CPU sample.
        const auto previous = cpuMonitor.readStats();

        // Wait for the sampling interval.
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );

        // Collect the second CPU sample.
        const auto current = cpuMonitor.readStats();

        // Calculate CPU utilization.
        const double usage =
            cpuMonitor.calculateUsage(previous, current);

        std::cout << std::fixed
                  << std::setprecision(2)
                  << "CPU Usage: "
                  << usage << "%\n";

    } catch (const std::exception& error) {
        std::cerr << "Monitoring error: "
                  << error.what() << '\n';

        return 1;
    }

    return 0;
}