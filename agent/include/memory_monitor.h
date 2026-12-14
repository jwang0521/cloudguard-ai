
#pragma once

#include <cstdint>

namespace cloudguard {

struct MemoryStats {
    std::uint64_t totalKB = 0;
    std::uint64_t availableKB = 0;
    std::uint64_t swapTotalKB = 0;
    std::uint64_t swapFreeKB = 0;

    std::uint64_t usedKB() const;
    std::uint64_t swapUsedKB() const;

    double usagePercent() const;
    double swapUsagePercent() const;
};

class MemoryMonitor {
public:
    MemoryStats readStats() const;
};

} // namespace cloudguard
