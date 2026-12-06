#pragma once

#include <QtCore/QObject>
#include <QtMultimedia/QSoundEffect>

#include <array>
#include <cstddef>
#include <qtmetamacros.h>

namespace memore::app {

class AudioEngine : public QObject {
    Q_OBJECT

  public:
    static constexpr size_t kClipCount = 8;

    explicit AudioEngine(QObject *parent = nullptr);

    void play(int idx);
    void stopAll();

    bool muted() const noexcept { return muted_; }
    float volume() const noexcept { return vol_; }

    void setMuted(bool muted);
    void setVolume(float vol);

  private:
    std::array<QSoundEffect, kClipCount> clips_;
    float vol_  = 1.0f;
    bool muted_ = false;
};

} // namespace memore::app
