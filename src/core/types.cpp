#include "core/types.hpp"
#include <cstdint>
#include <expected>

namespace memore::core {

std::expected<void, CoreError> validateConfig(const SessionConfig &cfg) {
    if (cfg.nLevel == 0 || cfg.nLevel > 12)
        return std::unexpected(CoreError::InvalidN);

    if (cfg.baseTrials == 0)
        return std::unexpected(CoreError::InvalidTrials);

    constexpr uint8_t validMask = (1u << kChannelCount) - 1u;
    if (cfg.channelMask == 0 || (cfg.channelMask & ~validMask) != 0)
        return std::unexpected(CoreError::InvalidChannels);

    if (cfg.symbolCount < 2)
        return std::unexpected(CoreError::InvalidSymbolCount);

    if (!(cfg.matchRate >= 0.0f && cfg.matchRate <= 1.0f))
        return std::unexpected(CoreError::InvalidMatchRate);

    if (cfg.stimMs == 0 || cfg.isiMs == 0)
        return std::unexpected(CoreError::InvalidTiming);

    return {};
}

} // namespace memore::core
