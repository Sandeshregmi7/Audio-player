#include "Equalizer.h"

#include <cmath>

#include "raylib.h"

Equalizer* Equalizer::instance = nullptr;

Equalizer::Biquad Equalizer::makePeaking(float freq, float gainDb) const {
    Biquad b;
    b.reset();

    float A = std::pow(10.0f, gainDb / 40.0f);
    float w0 = 2.0f * PI * freq / sampleRate;
    float alpha = std::sin(w0) / (2.0f * quality);
    float cosw0 = std::cos(w0);
    float a0 = 1.0f + alpha / A;

    b.b0 = (1.0f + alpha * A) / a0;
    b.b1 = (-2.0f * cosw0) / a0;
    b.b2 = (1.0f - alpha * A) / a0;
    b.a1 = (-2.0f * cosw0) / a0;
    b.a2 = (1.0f - alpha / A) / a0;
    return b;
}

void Equalizer::processInterleaved(float* buffer, int frames) {
    Biquad bassL = makePeaking(bassFreq, bassDb.load());
    Biquad midL = makePeaking(midFreq, midDb.load());
    Biquad trebleL = makePeaking(trebleFreq, trebleDb.load());
    Biquad bassR = makePeaking(bassFreq, bassDb.load());
    Biquad midR = makePeaking(midFreq, midDb.load());
    Biquad trebleR = makePeaking(trebleFreq, trebleDb.load());

    for (int i = 0; i < frames; i++) {
        float l = buffer[i * 2 + 0];
        float r = buffer[i * 2 + 1];
        l = bassL.process(l);
        l = midL.process(l);
        l = trebleL.process(l);
        r = bassR.process(r);
        r = midR.process(r);
        r = trebleR.process(r);
        buffer[i * 2 + 0] = l;
        buffer[i * 2 + 1] = r;
    }
}

void Equalizer::attach() {
    instance = this;
    AttachAudioMixedProcessor(&Equalizer::mixedProcessor);
}

void Equalizer::detach() {
    DetachAudioMixedProcessor(&Equalizer::mixedProcessor);
    instance = nullptr;
}

void Equalizer::mixedProcessor(void* buffer, unsigned int frames) {
    if (instance) {
        instance->processInterleaved(static_cast<float*>(buffer), static_cast<int>(frames));
    }
}
