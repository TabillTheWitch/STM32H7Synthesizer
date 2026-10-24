#pragma once
#include "Domain/WaveTable/BandLimitedWaveTables.hpp"
#include "Domain/WaveTable/WaveTable.hpp"
#include "Domain/ADSR/ADSRParamPod.hpp"
#include "Domain/Pool/NoteStatePool.hpp"

namespace Domain::Service
{
	namespace Pool 		= Domain::Pool;
	namespace WaveTable = Domain::WaveTable;
	namespace ADSR		= Domain::ADSR;
	namespace Config	= Domain::Config;

	// PURPOSE:
	// 波形データを1サンプル出力するサービスクラス
	// WAY:
	// サービスクラスためサービスに関わるもの以外は実態を持たない
	class WaveOutputService
	{
	public:
		WaveOutputService(Pool::NoteStatePool& notepool, WaveTable::BandLimitedWaveTables& waveTable, ADSR::ADSRParamPod& adsr);
		float execute();
	private:
		Pool::NoteStatePool& m_notePool;
		WaveTable::BandLimitedWaveTables& m_waveTable;
		ADSR::ADSRParamPod& m_adsr;
		uint8_t isADSRUpdateCounter;
		float m_gain;
	};
}
