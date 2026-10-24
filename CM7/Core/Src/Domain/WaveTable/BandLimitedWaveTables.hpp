#pragma once
#include <stdint.h>
#include <span>
#include "Domain/WaveTable/WaveTable.hpp"
#include "Domain/WaveTable/TableIndexCache.hpp"
#include "Domain/Config/WaveTableConfig.hpp"
#include "Domain/Config/DSPConfig.hpp"

namespace Domain::WaveTable
{
	namespace Config = Domain::Config;
	// PURPOSE:
	// 帯域制限付きウェーブテーブルの実装クラス
	// WAY:
	// WaveTablePodの実態はdtcmに配置されるためポインタとして渡される
	// 渡されたPodからWaveTableクラスを生成しm_waveTablesにセットする
	class BandLimitedWaveTables
	{
	public:
		using waveTablePod = std::array<float, Config::WaveTableSize>;
		BandLimitedWaveTables(std::span<waveTablePod,Config::BandLmitedTableSize> tablepod);
		float get(float phase, float freq, TableIndexCache tableIdx) const;
		TableIndexCache createTableIndexCache(float freq) const;
		void generateWaveTable(WaveTable::WaveGenerateCommand command);
	private:
		std::array<WaveTable,Config::BandLmitedTableSize> m_waveTables;
		std::array<float,Config::BandLmitedTableSize> m_tableFreqs;
		std::array<uint16_t,Config::FreqToTableLutSize> m_indices;

		static constexpr float FreqToIndex = Config::WaveTableSize / (1.0 * Config::MaxFreq);
		static constexpr float MinFreqLog = log2(Config::MinFreq);
		static constexpr float MaxFreqLog = log2(Config::MaxFreq);
	};
}
