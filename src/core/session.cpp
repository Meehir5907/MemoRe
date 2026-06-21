#include "core/session.hpp"
#include "core/generator.hpp"
#include "core/types.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <utility>
#include <vector>

namespace memore::core {

Session::Session(SessionConfig cfg, std::vector<Trial> trials) : cfg_(cfg), trials_(std::move(trials)) {}

std::expected<Session, CoreError> Session::create(const SessionConfig &cfg) {
    auto seq = generateSequence(cfg);
    if (!seq)
        return std::unexpected(seq.error());

    return Session(cfg, std::move(*seq));
}

std::expected<Session, CoreError> Session::createWithTrials(const SessionConfig &cfg, std::vector<Trial> trials) {
    if (auto valid = validateConfig(cfg); !valid)
        return std::unexpected(valid.error());

    const size_t expectedSize = static_cast<size_t>(cfg.baseTrials) + cfg.nLevel;
    if (trials.size() != expectedSize)
        return std::unexpected(CoreError::InvalidTrials);

    for (const auto &trial : trials) {
        for (size_t chIdx = 0; chIdx < kChannelCount; ++chIdx) {
            if (!hasChannel(cfg.channelMask, static_cast<Channel>(chIdx)))
                continue;
            if (trial.symbols[chIdx] >= cfg.symbolCount)
                return std::unexpected(CoreError::InvalidSymbolCount);
        }
    }

    return Session(cfg, std::move(trials));
}

std::expected<void, CoreError> Session::start() {
    if (state_ != SessionState::Idle)
        return std::unexpected(CoreError::InvalidState);

    state_    = SessionState::Running;
    idx_      = 0;
    respMask_ = 0;
    return {};
}

std::expected<void, CoreError> Session::pause() {
    if (state_ != SessionState::Running)
        return std::unexpected(CoreError::InvalidState);

    state_ = SessionState::Paused;
    return {};
}

std::expected<void, CoreError> Session::resume() {
    if (state_ != SessionState::Paused)
        return std::unexpected(CoreError::InvalidState);

    state_ = SessionState::Running;
    return {};
}

std::expected<void, CoreError> Session::submitResponse(Channel ch) {
    if (state_ != SessionState::Running)
        return std::unexpected(CoreError::InvalidState);

    if (!hasChannel(cfg_.channelMask, ch))
        return std::unexpected(CoreError::InvalidChannels);

    if (idx_ < cfg_.nLevel)
        return {};

    respMask_ |= channelBit(ch);
    return {};
}

std::expected<void, CoreError> Session::advance() {
    if (state_ != SessionState::Running)
        return std::unexpected(CoreError::InvalidState);

    if (idx_ >= cfg_.nLevel)
        evaluateCurrentTrial();

    respMask_ = 0;
    ++idx_;

    if (idx_ >= trials_.size()) {
        state_ = SessionState::Completed;
        finalizeSummary();
    }

    return {};
}

std::expected<Trial, CoreError> Session::currentTrial() const {
    if (state_ != SessionState::Running && state_ != SessionState::Paused)
        return std::unexpected(CoreError::InvalidState);

    return trials_[idx_];
}

std::expected<SessionSummary, CoreError> Session::summary() const {
    if (state_ != SessionState::Completed)
        return std::unexpected(CoreError::InvalidState);

    return summary_;
}

void Session::evaluateCurrentTrial() {
    uint16_t trialHits   = 0;
    uint16_t trialErrors = 0;

    for (size_t chIdx = 0; chIdx < kChannelCount; ++chIdx) {
        const auto ch = static_cast<Channel>(chIdx);
        if (!hasChannel(cfg_.channelMask, ch))
            continue;

        const bool isMatch = trials_[idx_].symbols[chIdx] == trials_[idx_ - cfg_.nLevel].symbols[chIdx];
        const bool pressed = hasChannel(respMask_, ch);

        if (isMatch && pressed) {
            ++stats_[chIdx].hits;
            ++trialHits;
        } else if (isMatch && !pressed) {
            ++stats_[chIdx].misses;
            ++trialErrors;
        } else if (!isMatch && pressed) {
            ++stats_[chIdx].falseAlarms;
            ++trialErrors;
        } else {
            ++stats_[chIdx].correctRejects;
        }
    }

    const int32_t level = static_cast<int32_t>(cfg_.nLevel);
    basePoints_ += static_cast<int32_t>(trialHits) * 100 * level;
    basePoints_ -= static_cast<int32_t>(trialErrors) * 25 * level;

    if (trialErrors == 0) {
        ++curStreak_;
        maxStreak_ = std::max(maxStreak_, curStreak_);
        streakBonus_ += static_cast<int32_t>(curStreak_) * 10;
    } else {
        curStreak_ = 0;
    }
}

void Session::finalizeSummary() {
    uint32_t totalHits        = 0;
    uint32_t totalMisses      = 0;
    uint32_t totalFalseAlarms = 0;

    for (size_t chIdx = 0; chIdx < kChannelCount; ++chIdx) {
        if (!hasChannel(cfg_.channelMask, static_cast<Channel>(chIdx)))
            continue;
        totalHits += stats_[chIdx].hits;
        totalMisses += stats_[chIdx].misses;
        totalFalseAlarms += stats_[chIdx].falseAlarms;
    }

    const uint32_t denom = totalHits + totalMisses + totalFalseAlarms;
    const float accuracy = denom == 0 ? 1.0f : static_cast<float>(totalHits) / static_cast<float>(denom);

    LevelVerdict verdict = LevelVerdict::Hold;
    if (accuracy >= 0.80f)
        verdict = LevelVerdict::LevelUp;
    else if (accuracy < 0.50f)
        verdict = LevelVerdict::StepDown;

    summary_.nLevel          = cfg_.nLevel;
    summary_.channelMask     = cfg_.channelMask;
    summary_.stats           = stats_;
    summary_.overallAccuracy = accuracy;
    summary_.maxStreak       = maxStreak_;
    summary_.basePoints      = basePoints_;
    summary_.streakBonus     = streakBonus_;
    summary_.totalPoints     = std::max<int32_t>(0, basePoints_ + streakBonus_);
    summary_.verdict         = verdict;
}

} // namespace memore::core
