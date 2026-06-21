#pragma once

#include "core/types.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <vector>

namespace memore::core {

enum class SessionState : uint8_t { Idle, Running, Paused, Completed };

class Session {
  public:
    static std::expected<Session, CoreError> create(const SessionConfig &cfg);
    static std::expected<Session, CoreError> createWithTrials(const SessionConfig &cfg, std::vector<Trial> trials);

    std::expected<void, CoreError> start();
    std::expected<void, CoreError> pause();
    std::expected<void, CoreError> resume();
    std::expected<void, CoreError> submitResponse(Channel ch);
    std::expected<void, CoreError> advance();

    SessionState state() const noexcept { return state_; }
    const SessionConfig &config() const noexcept { return cfg_; }
    size_t currentIndex() const noexcept { return idx_; }
    size_t totalTrials() const noexcept { return trials_.size(); }
    uint8_t currentResponseMask() const noexcept { return respMask_; }
    uint16_t currentStreak() const noexcept { return curStreak_; }
    const std::array<ChannelStats, kChannelCount> &stats() const noexcept { return stats_; }

    std::expected<Trial, CoreError> currentTrial() const;
    std::expected<SessionSummary, CoreError> summary() const;

  private:
    Session(SessionConfig cfg, std::vector<Trial> trials);

    void evaluateCurrentTrial();
    void finalizeSummary();

    SessionConfig cfg_;
    std::vector<Trial> trials_;
    SessionState state_ = SessionState::Idle;
    size_t idx_         = 0;
    uint8_t respMask_   = 0;

    std::array<ChannelStats, kChannelCount> stats_{};
    uint16_t curStreak_  = 0;
    uint16_t maxStreak_  = 0;
    int32_t basePoints_  = 0;
    int32_t streakBonus_ = 0;
    SessionSummary summary_{};
};

} // namespace memore::core
