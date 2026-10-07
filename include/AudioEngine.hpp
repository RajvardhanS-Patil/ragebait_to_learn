#pragma once
#include <SFML/Audio.hpp>
#include <cmath>
#include <vector>
#include <memory>
#include <cstdint>

// ============================================================
// AudioEngine — Procedural sound synthesis (no audio files needed!)
// Pattern from Ref 1: generates all sounds mathematically
// (OOP: RAII for audio resources, Encapsulation)
// ============================================================

class AudioEngine {
public:
    // Singleton pattern (OOP: Static Members + Encapsulation)
    static AudioEngine& instance();

    void init();
    bool isMuted() const { return muted; }
    void toggleMute() { muted = !muted; }

    // Sound presets — procedurally generated
    void playJump();
    void playLand();
    void playDeath();
    void playPop();
    void playSlam();
    void playBounce();
    void playWin();
    void playPoof();

    // Clean up finished sounds
    void update();

private:
    AudioEngine() = default;
    AudioEngine(const AudioEngine&) = delete;             // No copying
    AudioEngine& operator=(const AudioEngine&) = delete;  // No assignment

    bool muted = false;
    bool initialized = false;

    // Generate a tone buffer
    sf::SoundBuffer generateTone(float freq, float duration,
                                  float volume = 0.12f, float slide = 0.0f,
                                  int waveType = 0); // 0=square, 1=saw, 2=sine, 3=tri

    // Generate white noise buffer
    sf::SoundBuffer generateNoise(float duration, float volume = 0.25f, float cutoff = 900.0f);

    // Active sounds (RAII: automatically cleaned up)
    struct ActiveSound {
        sf::SoundBuffer buffer;
        sf::Sound sound;
        ActiveSound(sf::SoundBuffer&& b) : buffer(std::move(b)), sound(buffer) {}
    };
    std::vector<std::unique_ptr<ActiveSound>> activeSounds;

    void playBuffer(sf::SoundBuffer buffer);
};
