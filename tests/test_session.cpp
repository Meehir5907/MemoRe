#include "core/session.hpp"
#include "core/types.hpp"
#include "test_util.hpp"

#include <cmath>
#include <cstdint>
#include <vector>

using namespace memore::core;

namespace {

Trial makeDualTrial(uint8_t pos, uint8_t audio) {
    Trial t;
    t.symbols[0] = pos;
    t.symbols[1] = audio;
    return t;
}

} // namespace

int main() {
    SessionConfig cfg;
    cfg.nLevel                = 2;
    cfg.baseTrials            = 4;

    std::vector<Trial> trials = {
        makeDualTrial(1, 2),
        makeDualTrial(3, 4),
        makeDualTrial(1, 5),
        makeDualTrial(6, 4),
        makeDualTrial(1, 5),
        makeDualTrial(7, 0),
    };

    auto res = Session::createWithTrials(cfg, trials);
    CHECK(res.has_value());
    Session s = std::move(*res);

    CHECK(s.state() == SessionState::Idle);
    CHECK(s.totalTrials() == 6);
    CHECK(s.currentTrial().error() == CoreError::InvalidState);
    CHECK(s.summary().error() == CoreError::InvalidState);
    CHECK(s.advance().error() == CoreError::InvalidState);
    CHECK(s.pause().error() == CoreError::InvalidState);

    CHECK(s.start().has_value());
    CHECK(s.state() == SessionState::Running);
    CHECK(s.start().error() == CoreError::InvalidState);

    CHECK(s.pause().has_value());
    CHECK(s.state() == SessionState::Paused);
    CHECK(s.submitResponse(Channel::Position).error() == CoreError::InvalidState);
    CHECK(s.resume().has_value());
    CHECK(s.state() == SessionState::Running);

    CHECK(s.submitResponse(Channel::Color).error() == CoreError::InvalidChannels);

    CHECK(s.submitResponse(Channel::Position).has_value());
    CHECK(s.currentResponseMask() == 0);
    CHECK(s.advance().has_value());
    CHECK(s.advance().has_value());

    CHECK(s.currentIndex() == 2);
    CHECK(s.currentTrial()->symbols[0] == 1);
    CHECK(s.submitResponse(Channel::Position).has_value());
    CHECK(s.submitResponse(Channel::Position).has_value());
    CHECK(s.advance().has_value());

    CHECK(s.submitResponse(Channel::Audio).has_value());
    CHECK(s.advance().has_value());

    CHECK(s.submitResponse(Channel::Position).has_value());
    CHECK(s.submitResponse(Channel::Audio).has_value());
    CHECK(s.advance().has_value());

    CHECK(s.advance().has_value());
    CHECK(s.state() == SessionState::Completed);

    auto sum = s.summary();
    CHECK(sum.has_value());
    CHECK(sum->stats[0].hits == 2);
    CHECK(sum->stats[0].misses == 0);
    CHECK(sum->stats[0].falseAlarms == 0);
    CHECK(sum->stats[0].correctRejects == 2);
    CHECK(sum->stats[1].hits == 2);
    CHECK(sum->stats[1].misses == 0);
    CHECK(sum->stats[1].falseAlarms == 0);
    CHECK(sum->stats[1].correctRejects == 2);
    CHECK(std::fabs(sum->overallAccuracy - 1.0f) < 1e-5f);
    CHECK(sum->maxStreak == 4);
    CHECK(sum->basePoints == 800);
    CHECK(sum->streakBonus == 100);
    CHECK(sum->totalPoints == 900);
    CHECK(sum->verdict == LevelVerdict::LevelUp);

    auto failRes = Session::createWithTrials(cfg, trials);
    CHECK(failRes.has_value());
    Session f = std::move(*failRes);
    CHECK(f.start().has_value());
    CHECK(f.advance().has_value());
    CHECK(f.advance().has_value());
    CHECK(f.submitResponse(Channel::Audio).has_value());
    CHECK(f.advance().has_value());
    CHECK(f.advance().has_value());
    CHECK(f.advance().has_value());
    CHECK(f.advance().has_value());

    auto failSum = f.summary();
    CHECK(failSum.has_value());
    CHECK(failSum->stats[0].misses == 2);
    CHECK(failSum->stats[1].falseAlarms == 1);
    CHECK(failSum->stats[1].misses == 2);
    CHECK(std::fabs(failSum->overallAccuracy - 0.0f) < 1e-5f);
    CHECK(failSum->verdict == LevelVerdict::StepDown);
    CHECK(failSum->totalPoints == 0);

    SessionConfig genCfg;
    genCfg.seed     = 7;
    auto genSession = Session::create(genCfg);
    CHECK(genSession.has_value());
    CHECK(genSession->totalTrials() == 22);

    return 0;
}
