#pragma once

#include <raylib.h>

#include <filesystem>

namespace hockey {

// RAII owner of the audio device.
class AudioDevice {
public:
    AudioDevice() { InitAudioDevice(); }
    ~AudioDevice() { CloseAudioDevice(); }
    AudioDevice(const AudioDevice&) = delete;
    AudioDevice& operator=(const AudioDevice&) = delete;
};

// RAII owner of one loaded sound. A missing file or audio device only means silence.
class SoundEffect {
public:
    explicit SoundEffect(const std::filesystem::path& file) : sound_(LoadSound(file.string().c_str())) {}
    ~SoundEffect() { UnloadSound(sound_); }
    SoundEffect(const SoundEffect&) = delete;
    SoundEffect& operator=(const SoundEffect&) = delete;

    void play(float volume = 1.0f) const {
        SetSoundVolume(sound_, volume);
        PlaySound(sound_);
    }

private:
    Sound sound_;
};

// Every sound in the game. Members are destroyed in reverse order, so the sounds are
// always released before the device they belong to.
class SoundBank {
public:
    explicit SoundBank(const std::filesystem::path& folder)
        : paddleHit(folder / "paddle_hit.wav"),
          wallHit(folder / "wall_hit.wav"),
          goal(folder / "goal.wav"),
          buzzer(folder / "buzzer.wav") {}

private:
    AudioDevice device_;

public:
    const SoundEffect paddleHit;
    const SoundEffect wallHit;
    const SoundEffect goal;
    const SoundEffect buzzer;
};

}  // namespace hockey
