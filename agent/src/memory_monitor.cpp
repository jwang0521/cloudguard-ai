
#include "memory_monitor.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace cloudguard {

std::uint64_t MemoryStats::usedKB() const {
    if (availableKB > totalKB) {
        throw std::runtime_error(
            "Invalid available memory"
        );
    }

    return totalKB - availableKB;
}

std::uint64_t MemoryStats::swapUsedKB() const {
    if (swapFreeKB > swapTotalKB) {
        throw std::runtime_error(
            "Invalid available swap space"
        );
    }

    return swapTotalKB - swapFreeKB;
}

double MemoryStats::usagePercent() const {
    if (totalKB == 0) {
        throw std::runtime_error(
            "Total memory cannot be zero"
        );
    }

    return 100.0 *
        static_cast<double>(usedKB()) /
        static_cast<double>(totalKB);
}

double MemoryStats::swapUsagePercent() const {
    if (swapTotalKB == 0) {
        return 0.0;
    }

    return 100.0 *
        static_cast<double>(swapUsedKB()) /
        static_cast<double>(swapTotalKB);
}

MemoryStats MemoryMonitor::readStats() const {
    std::ifstream file("/proc/meminfo");

    if (!file.is_open()) {
        throw std::runtime_error(
            "Failed to open /proc/meminfo"
        );
    }

    MemoryStats stats;
    std::string line;

    bool foundTotal = false;
    bool foundAvailable = false;
    bool foundSwapTotal = false;
    bool foundSwapFree = false;

    while (std::getline(file, line)) {
        std::istringstream stream(line);

        std::string key;
        std::string unit;
        std::uint64_t value = 0;

        if (!(stream >> key >> value >> unit)) {
            continue;
        }

        if (unit != "kB") {
            continue;
        }

        if (key == "MemTotal:") {
            stats.totalKB = value;
            foundTotal = true;
        } else if (key == "MemAvailable:") {
            stats.availableKB = value;
            foundAvailable = true;
        } else if (key == "SwapTotal:") {
            stats.swapTotalKB = value;
            foundSwapTotal = true;
        } else if (key == "SwapFree:") {
            stats.swapFreeKB = value;
            foundSwapFree = true;
        }
    }

    if (!foundTotal || !foundAvailable ||
        !foundSwapTotal || !foundSwapFree) {
        throw std::runtime_error(
            "Missing required memory statistics"
        );
    }

    if (stats.totalKB == 0 ||
        stats.availableKB > stats.totalKB ||
        stats.swapFreeKB > stats.swapTotalKB) {
        throw std::runtime_error(
            "Invalid memory statistics"
        );
    }

    return stats;
}

} // namespace cloudguard
