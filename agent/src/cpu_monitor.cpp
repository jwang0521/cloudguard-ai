
#include "cpu_monitor.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace cloudguard {

std::uint64_t CpuStats::totalTime() const {
    return user + nice + system + idle
         + iowait + irq + softirq + steal;
}

std::uint64_t CpuStats::idleTime() const {
    return idle + iowait;
}

CpuStats CpuMonitor::readStats() const {
    std::ifstream file("/proc/stat");

    if (!file.is_open()) {
        throw std::runtime_error(
            "Failed to open /proc/stat"
        );
    }

    std::string line;

    if (!std::getline(file, line)) {
        throw std::runtime_error(
            "Failed to read CPU statistics"
        );
    }

    std::istringstream stream(line);

    std::string cpuLabel;
    CpuStats stats;

    if (!(stream >> cpuLabel
                 >> stats.user
                 >> stats.nice
                 >> stats.system
                 >> stats.idle
                 >> stats.iowait
                 >> stats.irq
                 >> stats.softirq
                 >> stats.steal)
        || cpuLabel != "cpu") {
        throw std::runtime_error(
            "Invalid CPU statistics format"
        );
    }

    return stats;
}

double CpuMonitor::calculateUsage(
    const CpuStats& previous,
    const CpuStats& current
) const {
    const auto previousTotal = previous.totalTime();
    const auto currentTotal = current.totalTime();

    const auto previousIdle = previous.idleTime();
    const auto currentIdle = current.idleTime();

    // Validate cumulative CPU counters.
    if (currentTotal <= previousTotal ||
        currentIdle < previousIdle) {
        throw std::runtime_error(
            "Invalid CPU counter changes"
        );
    }

    const auto totalDelta = currentTotal - previousTotal;
    const auto idleDelta = currentIdle - previousIdle;

    if (idleDelta > totalDelta) {
        throw std::runtime_error(
            "Idle time exceeds total CPU time"
        );
    }

    return 100.0 *
        static_cast<double>(totalDelta - idleDelta) /
        static_cast<double>(totalDelta);
}

} // namespace cloudguard
