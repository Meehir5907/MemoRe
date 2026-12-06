#pragma once

#include "audio_engine.hpp"
#include "core/session.hpp"
#include "core/storage.hpp"
#include "core/types.hpp"

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtQml/qqmlregistration.h>

#include <optional>
#include <qqmlintegration.h>
#include <qtmetamacros.h>

namespace memore::app {

class SessionController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool running READ running NOTIFY stateChanged)
    Q_PROPERTY(bool paused READ paused NOTIFY stateChanged)
    Q_PROPERTY(bool completed READ completed NOTIFY stateChanged)
    Q_PROPERTY(bool stimVisible READ stimVisible NOTIFY trialChanged)
    Q_PROPERTY(int nLevel READ nLevel WRITE setNLevel NOTIFY stateChanged)
    Q_PROPERTY(int trialIndex READ trialIndex NOTIFY trialChanged)
    Q_PROPERTY(int totalTrials READ totalTrials NOTIFY stateChanged)
    Q_PROPERTY(int activePos READ activePos NOTIFY trialChanged)
    Q_PROPERTY(int activeAudio READ activeAudio NOTIFY trialChanged)
    Q_PROPERTY(bool posPressed READ posPressed NOTIFY responseChanged)
    Q_PROPERTY(bool audioPressed READ audioPressed NOTIFY responseChanged)
    Q_PROPERTY(int streak READ streak NOTIFY trialChanged)
    Q_PROPERTY(double accuracy READ accuracy NOTIFY summaryChanged)
    Q_PROPERTY(int totalPoints READ totalPoints NOTIFY summaryChanged)
    Q_PROPERTY(int maxStreak READ maxStreak NOTIFY summaryChanged)
    Q_PROPERTY(QString verdictText READ verdictText NOTIFY summaryChanged)
    Q_PROPERTY(bool muted READ muted WRITE setMuted NOTIFY audioConfigChanged)
    Q_PROPERTY(bool showAudioText READ showAudioText WRITE setShowAudioText NOTIFY audioConfigChanged)

  public:
    explicit SessionController(QObject *parent = nullptr);

    bool running() const noexcept;
    bool paused() const noexcept;
    bool completed() const noexcept;
    bool stimVisible() const noexcept { return stimVisible_ && running(); }
    int nLevel() const noexcept { return nLevel_; }
    int trialIndex() const noexcept;
    int totalTrials() const noexcept;
    int activePos() const noexcept;
    int activeAudio() const noexcept;
    bool posPressed() const noexcept;
    bool audioPressed() const noexcept;
    int streak() const noexcept;
    double accuracy() const noexcept;
    int totalPoints() const noexcept;
    int maxStreak() const noexcept;
    QString verdictText() const;
    bool muted() const noexcept { return audio_.muted(); }
    bool showAudioText() const noexcept { return showAudioText_; }
    void setMuted(bool muted);
    void setShowAudioText(bool show);

    void setNLevel(int level);

    Q_INVOKABLE void startSession();
    Q_INVOKABLE void applyVerdictAndStart();
    Q_INVOKABLE void togglePause();
    Q_INVOKABLE void stopSession();
    Q_INVOKABLE void respondPosition();
    Q_INVOKABLE void respondAudio();

  signals:
    void stateChanged();
    void trialChanged();
    void responseChanged();
    void summaryChanged();
    void audioConfigChanged();

  private:
    void beginTrial();
    void onStimTimeout();
    void onTrialTimeout();
    void submitChannel(core::Channel ch);
    void finishSession();

    QTimer stimTimer_;
    QTimer trialTimer_;
    int remStimMs_    = 0;
    int remTrialMs_   = 0;
    int nLevel_       = 2;
    bool stimVisible_ = false;
    AudioEngine audio_;
    bool showAudioText_ = false;

    std::optional<core::Session> session_;
    std::optional<core::SessionSummary> lastSum_;
    core::MemoryStore store_;
};

} // namespace memore::app
