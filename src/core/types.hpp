#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>

namespace memore::core {

enum class Channel : uint8_t { Position = 0, Audio = 1, Color = 2, Shape = 3 };

constexpr size_t kChannelCount = 4;

constexpr uint8_t channelBit(Channel ch) noexcept {
    return static_cast<uint8_t>(1u << static_cast<uint8_t>(ch));
}

constexpr bool hasChannel(uint8_t mask, Channel ch) noexcept {
    return (mask & channelBit(ch)) != 0;
}

constexpr uint8_t kDualMask = channelBit(Channel::Position) | channelBit(Channel::Audio);

enum class CoreError : uint8_t {
    InvalidN,
    InvalidTrials,
    InvalidChannels,
    InvalidSymbolCount,
    InvalidMatchRate,
    InvalidTiming,
    InvalidState,
    StorageFailed
};

struct SessionConfig {
    uint8_t nLevel      = 2;
    uint16_t baseTrials = 20;
    uint8_t channelMask = kDualMask;
    uint8_t symbolCount = 8;
    float matchRate     = 0.25f;
    uint32_t stimMs     = 500;
    uint32_t isiMs      = 2500;
    uint64_t seed       = 0;
};

struct Trial {
    std::array<uint8_t, kChannelCount> symbols{};
};

struct ChannelStats {
    uint16_t hits           = 0;
    uint16_t misses         = 0;
    uint16_t falseAlarms    = 0;
    uint16_t correctRejects = 0;
};

enum class LevelVerdict : uint8_t { StepDown, Hold, LevelUp };

struct SessionSummary {
    uint8_t nLevel      = 2;
    uint8_t channelMask = 0;
    std::array<ChannelStats, kChannelCount> stats{};
    float overallAccuracy = 0.0f;
    uint16_t maxStreak    = 0;
    int32_t basePoints    = 0;
    int32_t streakBonus   = 0;
    int32_t totalPoints   = 0;
    LevelVerdict verdict  = LevelVerdict::Hold;
};

std::expected<void, CoreError> validateConfig(const SessionConfig &cfg);

} // namespace memore::core
