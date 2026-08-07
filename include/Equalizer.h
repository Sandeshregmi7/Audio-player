#pragma once

#include <array>

class Equalizer {
public:
	Equalizer() = default;

	void SetBand(int bandIndex, float value);
	float GetBand(int bandIndex) const;

private:
	std::array<float, 3> bands{0.0f, 0.0f, 0.0f};
};
