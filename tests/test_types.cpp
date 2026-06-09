#include "test_util.hpp"
#include "core/types.hpp"

#include <limits>

using namespace memore::core;

int main() {
    SessionConfig cfg;
    CHECK(validateConfig(cfg).has_value());
    CHECK(hasChannel(cfg.channelMask, Channel::Position));
    CHECK(hasChannel(cfg.channelMask, Channel::Audio));
    CHECK(!hasChannel(cfg.channelMask, Channel::Color));
    CHECK(!hasChannel(cfg.channelMask, Channel::Shape));

    SessionConfig badN = cfg;
    badN.nLevel        = 0;
    CHECK(validateConfig(badN).error() == CoreError::InvalidN);

    SessionConfig badTrials = cfg;
    badTrials.baseTrials    = 0;
    CHECK(validateConfig(badTrials).error() == CoreError::InvalidTrials);

    SessionConfig badMask = cfg;
    badMask.channelMask   = 0;
    CHECK(validateConfig(badMask).error() == CoreError::InvalidChannels);

    badMask.channelMask = 0b10000;
    CHECK(validateConfig(badMask).error() == CoreError::InvalidChannels);

    SessionConfig badSymbols = cfg;
    badSymbols.symbolCount   = 1;
    CHECK(validateConfig(badSymbols).error() == CoreError::InvalidSymbolCount);

    SessionConfig badRate = cfg;
    badRate.matchRate     = 1.1f;
    CHECK(validateConfig(badRate).error() == CoreError::InvalidMatchRate);

    badRate.matchRate = std::numeric_limits<float>::quiet_NaN();
    CHECK(validateConfig(badRate).error() == CoreError::InvalidMatchRate);

    SessionConfig badTiming = cfg;
    badTiming.stimMs        = 0;
    CHECK(validateConfig(badTiming).error() == CoreError::InvalidTiming);

    return 0;
}
