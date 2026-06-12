#include "core/generator.hpp"
#include "core/types.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <numeric>
#include <random>
#include <vector>

namespace memore::core {

namespace {

uint64_t resolveSeed(uint64_t seed) {
    if (seed != 0)
        return seed;

    std::random_device rd;
    uint64_t generated = (static_cast<uint64_t>(rd()) << 32) | static_cast<uint64_t>(rd());
    return generated != 0 ? generated : 1;
}

} // namespace

std::expected<std::vector<Trial>, CoreError> generateSequence(const SessionConfig &cfg) {
    if (auto valid = validateConfig(cfg); !valid)
        return std::unexpected(valid.error());

    const size_t totalTrials = static_cast<size_t>(cfg.baseTrials) + cfg.nLevel;
    std::vector<Trial> trials(totalTrials);

    std::mt19937_64 rng(resolveSeed(cfg.seed));
    std::uniform_int_distribution<uint32_t> fullDist(0, static_cast<uint32_t>(cfg.symbolCount - 1));
    std::uniform_int_distribution<uint32_t> nonMatchDist(0, static_cast<uint32_t>(cfg.symbolCount - 2));

    const auto rawMatches      = static_cast<long>(std::lround(static_cast<double>(cfg.baseTrials) * cfg.matchRate));
    const size_t targetMatches = static_cast<size_t>(std::clamp<long>(rawMatches, 0, static_cast<long>(cfg.baseTrials)));

    std::vector<size_t> eligibleIndices(cfg.baseTrials);
    std::iota(eligibleIndices.begin(), eligibleIndices.end(), static_cast<size_t>(cfg.nLevel));

    for (size_t chIdx = 0; chIdx < kChannelCount; ++chIdx) {
        const auto ch = static_cast<Channel>(chIdx);
        if (!hasChannel(cfg.channelMask, ch))
            continue;

        for (size_t i = 0; i < cfg.nLevel; ++i)
            trials[i].symbols[chIdx] = static_cast<uint8_t>(fullDist(rng));

        std::ranges::shuffle(eligibleIndices, rng);
        std::vector<uint8_t> isMatch(totalTrials, 0);
        for (size_t i = 0; i < targetMatches; ++i)
            isMatch[eligibleIndices[i]] = 1;

        for (size_t t = cfg.nLevel; t < totalTrials; ++t) {
            const uint8_t prev = trials[t - cfg.nLevel].symbols[chIdx];
            if (isMatch[t] != 0) {
                trials[t].symbols[chIdx] = prev;
            } else {
                auto draw = static_cast<uint8_t>(nonMatchDist(rng));
                if (draw >= prev)
                    ++draw;
                trials[t].symbols[chIdx] = draw;
            }
        }
    }

    return trials;
}

} // namespace memore::core
