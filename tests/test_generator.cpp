#include "core/generator.hpp"
#include "core/types.hpp"
#include "test_util.hpp"

#include <cstddef>
#include <cstdint>
#include <expected>
#include <vector>

using namespace memore::core;

namespace {

size_t countMatches(const std::vector<Trial> &trials, uint8_t nLevel, size_t chIdx) {
    size_t matches = 0;
    for (size_t t = nLevel; t < trials.size(); ++t)
        if (trials[t].symbols[chIdx] == trials[t - nLevel].symbols[chIdx])
            ++matches;
    return matches;
}

} // namespace

int main() {
    SessionConfig badCfg;
    badCfg.nLevel = 0;
    CHECK(generateSequence(badCfg).error() == CoreError::InvalidN);

    SessionConfig cfg;
    cfg.nLevel     = 2;
    cfg.baseTrials = 20;
    cfg.matchRate  = 0.25f;
    cfg.seed       = 42;

    auto seqA      = generateSequence(cfg);
    CHECK(seqA.has_value());
    CHECK(seqA->size() == 22);

    auto seqB = generateSequence(cfg);
    CHECK(seqB.has_value());
    for (size_t i = 0; i < seqA->size(); ++i)
        CHECK((*seqA)[i].symbols == (*seqB)[i].symbols);

    cfg.seed  = 99;
    auto seqC = generateSequence(cfg);
    CHECK(seqC.has_value());
    bool anyDiff = false;
    for (size_t i = 0; i < seqA->size(); ++i)
        if ((*seqA)[i].symbols != (*seqC)[i].symbols)
            anyDiff = true;
    CHECK(anyDiff);

    CHECK(countMatches(*seqA, cfg.nLevel, 0) == 5);
    CHECK(countMatches(*seqA, cfg.nLevel, 1) == 5);

    for (const auto &trial : *seqA) {
        CHECK(trial.symbols[0] < cfg.symbolCount);
        CHECK(trial.symbols[1] < cfg.symbolCount);
        CHECK(trial.symbols[2] == 0);
        CHECK(trial.symbols[3] == 0);
    }

    SessionConfig zeroRate = cfg;
    zeroRate.matchRate     = 0.0f;
    zeroRate.symbolCount   = 2;
    auto seqZero           = generateSequence(zeroRate);
    CHECK(seqZero.has_value());
    CHECK(countMatches(*seqZero, zeroRate.nLevel, 0) == 0);
    CHECK(countMatches(*seqZero, zeroRate.nLevel, 1) == 0);

    SessionConfig fullRate = cfg;
    fullRate.matchRate     = 1.0f;
    auto seqFull           = generateSequence(fullRate);
    CHECK(seqFull.has_value());
    CHECK(countMatches(*seqFull, fullRate.nLevel, 0) == fullRate.baseTrials);
    CHECK(countMatches(*seqFull, fullRate.nLevel, 1) == fullRate.baseTrials);

    SessionConfig quadCfg = cfg;
    quadCfg.channelMask   = 0b1111;
    quadCfg.nLevel        = 3;
    quadCfg.baseTrials    = 25;
    quadCfg.matchRate     = 0.20f;
    auto seqQuad          = generateSequence(quadCfg);
    CHECK(seqQuad.has_value());
    CHECK(seqQuad->size() == 28);
    for (size_t ch = 0; ch < kChannelCount; ++ch)
        CHECK(countMatches(*seqQuad, quadCfg.nLevel, ch) == 5);

    return 0;
}
