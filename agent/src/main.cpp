
#include "cpu_monitor.h"
#include "memory_monitor.h"

#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <thread>

int main() {
    std::cout << "CloudGuard AI Monitoring Agent\n";

    try {
        cloudguard::CpuMonitor cpuMonitor;
        cloudguard::MemoryMonitor memoryMonitor;

        // Collect CPU statistics.
        const auto previous = cpuMonitor.readStats();

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );

        const auto current = cpuMonitor.readStats();

        const double cpuUsage =
            cpuMonitor.calculateUsage(previous, current);

        // Collect memory statistics.
        const auto memory = memoryMonitor.readStats();

        // Convert Linux memory units to GiB.
        constexpr double KB_PER_GIB = 1024.0 * 1024.0;

        std::cout << std::fixed << std::setprecision(2);

        std::cout << "--------------------------------\n";

        std::cout << "CPU Usage:        "
                  << cpuUsage << "%\n";

        std::cout << "Memory Usage:     "
                  << memory.usagePercent() << "%\n";

        std::cout << "Total Memory:     "
                  << memory.totalKB / KB_PER_GIB
                  << " GiB\n";

        std::cout << "Used Memory:      "
                  << memory.usedKB() / KB_PER_GIB
                  << " GiB\n";

        std::cout << "Available Memory: "
                  << memory.availableKB / KB_PER_GIB
                  << " GiB\n";

        if (memory.swapTotalKB == 0) {
            std::cout << "Swap Usage:       N/A\n";
        } else {
            std::cout << "Swap Usage:       "
                      << memory.swapUsagePercent()
                      << "%\n";
        }

        std::cout << "--------------------------------\n";

    } catch (const std::exception& error) {
        std::cerr << "Monitoring error: "
                  << error.what() << '\n';

        return 1;
    }

    return 0;
}
