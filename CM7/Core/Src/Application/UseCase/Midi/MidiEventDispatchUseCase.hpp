#pragma once
#include <stdint.h>
#include <variant>
#include "Domain/Pool/NoteStatePool.hpp"
#include "Domain/WaveTable/BandLimitedWaveTables.hpp"
#include "Domain/Midi/MidiEventTypes.hpp"

namespace Application::UseCase::Midi
{
	namespace Pool 		= Domain::Pool;
	namespace WaveTable = Domain::WaveTable;
	namespace Midi 		= Domain::Midi;

	// PURPOSE:
	// Midiイベントの種類に応じて対応する関数をディスパッチするクラス
	// WAY:
	// 現状は NoteOn / NoteOff のみを扱うため、本クラス内に処理を集約している
	// 将来的にイベント種類が増えた場合は、クラス責務分散のためにイベントごとにUseCaseを分離する
	// HOW:
	// MidiEventGeneratUseCaseでイベント生成がされた後にこのクラスのexecuteが呼ばれる
	class MidiEventDispatchUseCase
	{
	public:
		MidiEventDispatchUseCase(Pool::NoteStatePool& pool, WaveTable::BandLimitedWaveTables& wavetable);
		void execute(Midi::EventData & eventData);
	private:
		Pool::NoteStatePool& m_NoteStatePool;
		WaveTable::BandLimitedWaveTables& m_WaveTable;
		void on_setEventNoteOn(Midi::NoteOnEventPod& eventData);
		void on_setEventNoteOff(Midi::NoteOffEventPod& eventData);

	};
}
