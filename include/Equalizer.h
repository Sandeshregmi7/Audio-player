#pragma once

#include <atomic>

class Equalizer {
public:
    struct Biquad {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float x1 = 0.0f, x2 = 0.0f, y1 = 0.0f, y2 = 0.0f;

        void reset() {
            x1 = x2 = y1 = y2 = 0.0f;
        }

        float process(float sample) {
            float y = b0 * sample + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
            x2 = x1;
            x1 = sample;
            y2 = y1;
            y1 = y;
            return y;
        }
    };

private:
    std::atomic<float> bassDb{0.0f};
    std::atomic<float> midDb{0.0f};
    std::atomic<float> trebleDb{0.0f};

    float sampleRate = 44100.0f;
    float bassFreq = 100.0f;
    float midFreq = 1000.0f;
    float trebleFreq = 8000.0f;
    float quality = 1.41f;

    static Equalizer* instance;

    Biquad makePeaking(float freq, float gainDb) const;
    void processInterleaved(float* buffer, int frames);

public:
    Equalizer() = default;

    void setSampleRate(float sr) { sampleRate = sr; }

    void setBass(float db) { bassDb.store(db); }
    void setMid(float db) { midDb.store(db); }
    void setTreble(float db) { trebleDb.store(db); }

    float getBass() const { return bassDb.load(); }
    float getMid() const { return midDb.load(); }
    float getTreble() const { return trebleDb.load(); }

    void attach();
    void detach();

    static void mixedProcessor(void* buffer, unsigned int frames);
};
