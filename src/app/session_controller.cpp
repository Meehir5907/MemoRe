#include "session_controller.hpp"

#include "core/session.hpp"
#include "core/storage.hpp"
#include "core/types.hpp"

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <qtmetamacros.h>
#include <utility>

namespace memore::app {

SessionController::SessionController(QObject *parent) : QObject(parent) {
    stimTimer_.setSingleShot(true);
    trialTimer_.setSingleShot(true);

    connect(&stimTimer_, &QTimer::timeout, this, &SessionController::onStimTimeout);
    connect(&trialTimer_, &QTimer::timeout, this, &SessionController::onTrialTimeout);
}

bool SessionController::running() const noexcept {
    return session_ && session_->state() == core::SessionState::Running;
}

bool SessionController::paused() const noexcept {
    return session_ && session_->state() == core::SessionState::Paused;
}

bool SessionController::completed() const noexcept {
    return session_ && session_->state() == core::SessionState::Completed;
}

int SessionController::trialIndex() const noexcept {
    if (!session_)
        return 0;
    if (session_->state() == core::SessionState::Completed)
        return static_cast<int>(session_->totalTrials());
    return static_cast<int>(session_->currentIndex()) + 1;
}

int SessionController::totalTrials() const noexcept {
    return session_ ? static_cast<int>(session_->totalTrials()) : 0;
}

int SessionController::activePos() const noexcept {
    if (!stimVisible())
        return -1;
    auto trial = session_->currentTrial();
    return trial ? static_cast<int>(trial->symbols[0]) : -1;
}

int SessionController::activeAudio() const noexcept {
    if (!stimVisible())
        return -1;
    auto trial = session_->currentTrial();
    return trial ? static_cast<int>(trial->symbols[1]) : -1;
}

bool SessionController::posPressed() const noexcept {
    return session_ && core::hasChannel(session_->currentResponseMask(), core::Channel::Position);
}

bool SessionController::audioPressed() const noexcept {
    return session_ && core::hasChannel(session_->currentResponseMask(), core::Channel::Audio);
}

int SessionController::streak() const noexcept {
    return session_ ? static_cast<int>(session_->currentStreak()) : 0;
}

double SessionController::accuracy() const noexcept {
    return lastSum_ ? static_cast<double>(lastSum_->overallAccuracy) : 0.0;
}

int SessionController::totalPoints() const noexcept {
    return lastSum_ ? static_cast<int>(lastSum_->totalPoints) : 0;
}

int SessionController::maxStreak() const noexcept {
    return lastSum_ ? static_cast<int>(lastSum_->maxStreak) : 0;
}

QString SessionController::verdictText() const {
    if (!lastSum_)
        return {};

    switch (lastSum_->verdict) {
    case core::LevelVerdict::LevelUp:
        return QStringLiteral("Level Up");
    case core::LevelVerdict::StepDown:
        return QStringLiteral("Step Down");
    case core::LevelVerdict::Hold:
        return QStringLiteral("Hold");
    }
    return {};
}

void SessionController::setNLevel(int level) {
    if (running() || paused())
        return;

    const int clamped = std::clamp(level, 1, 12);
    if (clamped == nLevel_)
        return;

    nLevel_ = clamped;
    emit stateChanged();
}

void SessionController::setMuted(bool muted) {
    if (audio_.muted() == muted)
        return;

    audio_.setMuted(muted);
    emit audioConfigChanged();
}

void SessionController::setShowAudioText(bool show) {
    if (showAudioText_ == show)
        return;

    showAudioText_ = show;
    emit audioConfigChanged();
}

void SessionController::startSession() {
    stimTimer_.stop();
    trialTimer_.stop();

    core::SessionConfig cfg;
    cfg.nLevel = static_cast<uint8_t>(nLevel_);

    auto created = core::Session::create(cfg);
    if (!created)
        return;

    session_.emplace(std::move(*created));
    if (!session_->start()) {
        session_.reset();
        return;
    }

    lastSum_.reset();
    emit summaryChanged();
    beginTrial();
}

void SessionController::applyVerdictAndStart() {
    if (lastSum_) {
        if (lastSum_->verdict == core::LevelVerdict::LevelUp)
            nLevel_ = std::min(12, nLevel_ + 1);
        else if (lastSum_->verdict == core::LevelVerdict::StepDown)
            nLevel_ = std::max(1, nLevel_ - 1);
    }
    startSession();
}

void SessionController::togglePause() {
    if (!session_)
        return;

    if (session_->state() == core::SessionState::Running) {
        remStimMs_  = stimTimer_.isActive() ? std::max(0, stimTimer_.remainingTime()) : 0;
        remTrialMs_ = trialTimer_.isActive() ? std::max(0, trialTimer_.remainingTime()) : 0;
        stimTimer_.stop();
        trialTimer_.stop();
        audio_.stopAll();
        if (session_->pause()) {
            emit stateChanged();
            emit trialChanged();
        }
    } else if (session_->state() == core::SessionState::Paused) {
        if (!session_->resume())
            return;
        if (remStimMs_ > 0)
            stimTimer_.start(remStimMs_);
        if (remTrialMs_ > 0)
            trialTimer_.start(remTrialMs_);
        else
            onTrialTimeout();
        emit stateChanged();
        emit trialChanged();
    }
}

void SessionController::stopSession() {
    stimTimer_.stop();
    trialTimer_.stop();
    audio_.stopAll();
    remStimMs_   = 0;
    remTrialMs_  = 0;
    stimVisible_ = false;
    session_.reset();
    emit stateChanged();
    emit trialChanged();
    emit responseChanged();
}

void SessionController::respondPosition() {
    submitChannel(core::Channel::Position);
}

void SessionController::respondAudio() {
    submitChannel(core::Channel::Audio);
}

void SessionController::beginTrial() {
    const auto &cfg = session_->config();
    stimVisible_    = true;

    if (auto trial = session_->currentTrial())
        audio_.play(static_cast<int>(trial->symbols[1]));

    stimTimer_.start(static_cast<int>(cfg.stimMs));
    trialTimer_.start(static_cast<int>(cfg.stimMs + cfg.isiMs));

    emit stateChanged();
    emit trialChanged();
    emit responseChanged();
}

void SessionController::onStimTimeout() {
    stimVisible_ = false;
    emit trialChanged();
}

void SessionController::onTrialTimeout() {
    if (!session_ || session_->state() != core::SessionState::Running)
        return;

    if (!session_->advance())
        return;

    if (session_->state() == core::SessionState::Completed)
        finishSession();
    else
        beginTrial();
}

void SessionController::submitChannel(core::Channel ch) {
    if (!session_ || session_->state() != core::SessionState::Running)
        return;

    const auto prev = session_->currentResponseMask();
    if (session_->submitResponse(ch) && session_->currentResponseMask() != prev)
        emit responseChanged();
}

void SessionController::finishSession() {
    stimTimer_.stop();
    trialTimer_.stop();
    audio_.stopAll();
    stimVisible_ = false;

    if (auto sum = session_->summary()) {
        lastSum_ = *sum;

        core::SessionRecord rec;
        rec.timestampMs =
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        rec.summary = *sum;
        (void)store_.save(rec);
    }

    emit stateChanged();
    emit trialChanged();
    emit responseChanged();
    emit summaryChanged();
}

} // namespace memore::app
