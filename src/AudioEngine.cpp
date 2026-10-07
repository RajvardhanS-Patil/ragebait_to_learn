#include "AudioEngine.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>

// ============================================================
// AudioEngine — Procedural sound synthesis (OOP: Singleton, RAII)
// All sounds generated mathematically — no audio files needed!
// ============================================================

AudioEngine& AudioEngine::instance() {
    static AudioEngine engine;
    return engine;
}

void AudioEngine::init() {
    initialized = true;
}

void AudioEngine::update() {
    // Clean up finished sounds (RAII-style lifecycle)
    activeSounds.erase(
        std::remove_if(activeSounds.begin(), activeSounds.end(),
            [](const std::unique_ptr<ActiveSound>& s) {
                return s->sound.getStatus() == sf::Sound::Status::Stopped;
            }),
        activeSounds.end()
    );
}

sf::SoundBuffer AudioEngine::generateTone(float freq, float duration,
                                            float volume, float slide, int waveType) {
    const unsigned sampleRate = 44100;
    unsigned sampleCount = static_cast<unsigned>(sampleRate * duration);
    std::vector<int16_t> samples(sampleCount);

    for (unsigned i = 0; i < sampleCount; i++) {
        float t = static_cast<float>(i) / sampleRate;
        float progress = t / duration;

        // Frequency with optional slide
        float currentFreq = freq + slide * progress;
        if (currentFreq < 30) currentFreq = 30;

        float phase = t * currentFreq * 2.0f * 3.14159f;

        // Waveform generation
        float sample = 0;
        switch (waveType) {
            case 0: // Square
                sample = (std::sin(phase) > 0) ? 1.0f : -1.0f;
                break;
            case 1: // Sawtooth
                sample = 2.0f * std::fmod(t * currentFreq, 1.0f) - 1.0f;
                break;
            case 2: // Sine
                sample = std::sin(phase);
                break;
            case 3: // Triangle
                sample = 2.0f * std::abs(2.0f * std::fmod(t * currentFreq, 1.0f) - 1.0f) - 1.0f;
                break;
        }

        // Envelope: fade out
        float envelope = std::pow(1.0f - progress, 2.0f);
        sample *= volume * envelope;

        samples[i] = static_cast<int16_t>(sample * 32767);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), sampleCount, 1, sampleRate, {sf::SoundChannel::Mono});
    return buffer;
}

sf::SoundBuffer AudioEngine::generateNoise(float duration, float volume, float cutoff) {
    const unsigned sampleRate = 44100;
    unsigned sampleCount = static_cast<unsigned>(sampleRate * duration);
    std::vector<int16_t> samples(sampleCount);

    // Simple low-pass filter
    float prev = 0;
    float rc = 1.0f / (2.0f * 3.14159f * cutoff);
    float dt = 1.0f / sampleRate;
    float alpha = dt / (rc + dt);

    for (unsigned i = 0; i < sampleCount; i++) {
        float progress = static_cast<float>(i) / sampleCount;
        float noise = (static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f) * (1.0f - progress);

        // Low-pass filter
        prev = prev + alpha * (noise - prev);

        samples[i] = static_cast<int16_t>(prev * volume * 32767);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), sampleCount, 1, sampleRate, {sf::SoundChannel::Mono});
    return buffer;
}

void AudioEngine::playBuffer(sf::SoundBuffer buffer) {
    if (muted) return;

    auto active = std::make_unique<ActiveSound>(std::move(buffer));
    active->sound.play();
    activeSounds.push_back(std::move(active));
}

void AudioEngine::playJump() {
    playBuffer(generateTone(330, 0.12f, 0.08f, 260, 0));
}

void AudioEngine::playLand() {
    playBuffer(generateNoise(0.06f, 0.10f, 500));
}

void AudioEngine::playDeath() {
    playBuffer(generateNoise(0.25f, 0.3f, 700));
    playBuffer(generateTone(160, 0.3f, 0.14f, -110, 1));
}

void AudioEngine::playPop() {
    playBuffer(generateTone(700, 0.07f, 0.09f, 300, 0));
}

void AudioEngine::playSlam() {
    playBuffer(generateNoise(0.18f, 0.3f, 350));
    playBuffer(generateTone(90, 0.18f, 0.2f, -40, 2));
}

void AudioEngine::playBounce() {
    playBuffer(generateTone(300, 0.18f, 0.12f, 520, 2));
}

void AudioEngine::playPoof() {
    playBuffer(generateTone(500, 0.16f, 0.1f, -320, 3));
}

void AudioEngine::playWin() {
    // Rising arpeggio
    float freqs[] = {523, 659, 784, 1047};
    for (int i = 0; i < 4; i++) {
        // Stagger slightly by adjusting frequency timing
        playBuffer(generateTone(freqs[i], 0.16f, 0.09f, 0, 0));
    }
}
