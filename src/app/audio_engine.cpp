#include "audio_engine.hpp"

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QUrl>
#include <QtMultimedia/QSoundEffect>

#include <algorithm>
#include <array>
#include <cstddef>
#include <qtresource.h>

static void initAudioAssets() {
    static const bool init = [] {
        Q_INIT_RESOURCE(audio_assets);
        return true;
    }();
    (void)init;
}

namespace memore::app {

namespace {

constexpr std::array<const char *, AudioEngine::kClipCount> kClipPaths = {
    "qrc:/audio/c.wav",
    "qrc:/audio/h.wav",
    "qrc:/audio/k.wav",
    "qrc:/audio/l.wav",
    "qrc:/audio/q.wav",
    "qrc:/audio/r.wav",
    "qrc:/audio/s.wav",
    "qrc:/audio/t.wav",
};

}

AudioEngine::AudioEngine(QObject *parent) : QObject(parent) {
    initAudioAssets();
    for (size_t i = 0; i < kClipCount; ++i) {
        clips_[i].setSource(QUrl(QString::fromLatin1(kClipPaths[i])));
        clips_[i].setLoopCount(1);
        clips_[i].setVolume(vol_);
    }
}

void AudioEngine::play(int idx) {
    if (muted_ || idx < 0 || static_cast<size_t>(idx) >= kClipCount)
        return;

    stopAll();
    clips_[static_cast<size_t>(idx)].play();
}

void AudioEngine::stopAll() {
    for (auto &clip : clips_)
        clip.stop();
}

void AudioEngine::setMuted(bool muted) {
    muted_ = muted;
    if (muted_)
        stopAll();
}

void AudioEngine::setVolume(float vol) {
    vol_ = std::clamp(vol, 0.0f, 1.0f);
    for (auto &clip : clips_)
        clip.setVolume(vol_);
}

} // namespace memore::app
