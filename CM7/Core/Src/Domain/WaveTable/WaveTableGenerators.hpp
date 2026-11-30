#pragma once
#include "Core/DSPMath.hpp"
#include "Domain/Config/WaveTableConfig.hpp"

namespace Domain::WaveTable
{
	// PURPOSE:
	// サイン波形の生成処理関数
	float createWaveSin(float freq, uint16_t counter)
	{
		const float angle = (Core::PI * 2) * counter / Config::WaveTableSize;
		return std::sin(angle);
	}

	// PURPOSE:
	// ノコギリ波形の生成処理関数
	float createWaveSaw(double freq, int counter)
	{
		const float angle = (Core::PI * 2) * counter / Config::WaveTableSize;
		const int saw = static_cast<int>(Domain::Config::MaxFreq / freq);
		float sum = 0;

		for (int k = 1; k <= saw; ++k)
		{
			const double a = (k % 2 == 0 ? 1.0 : -1.0) / k;
			sum += a * sin(k * angle);
		}
		return -2.0 * sum / Core::PI;
	}

}
