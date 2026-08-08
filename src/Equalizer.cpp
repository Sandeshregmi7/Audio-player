#include "../include/Equalizer.h"

void Equalizer::SetBand(int bandIndex, float value) {
	if (bandIndex < 0 || bandIndex >= static_cast<int>(bands.size())) {
		return;
	}

	bands[bandIndex] = value;
}

float Equalizer::GetBand(int bandIndex) const {
	if (bandIndex < 0 || bandIndex >= static_cast<int>(bands.size())) {
		return 0.0f;
	}

	return bands[bandIndex];
}
