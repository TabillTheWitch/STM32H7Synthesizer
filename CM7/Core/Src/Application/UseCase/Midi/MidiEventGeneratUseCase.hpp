#pragma once
#include "Domain/Midi/MidiEventGenerator.hpp"
#include "Application/UseCase/Midi/MidiEventDispatchUseCase.hpp"
#include "Core/RingBuffer.hpp"
#include "Application/Config/MidiIOConfig.hpp"
#include "Application/Ports/Gateway/IMidiReader.hpp"

namespace Application::UseCase::Midi
{
	namespace Midi = Domain::Midi;
	namespace GateWay = Application::Ports::GateWay;

	// PURPOSE:
	// Midi信号を解析しMidiイベントを生成するユースケースクラス
	// HOW:
	// リングバッファからMidi信号を取得しイベント生成をする
	// SCOPE:
	// Midiイベントの生成までを実行してその後のイベント処理はディスパッチャで割り振る
	// CONSTRAINT:
	// 処理負荷が高いため割り込みコンテキストでは実行してはならない
	template<GateWay::MidiReaderConcept MidiReader>
	class MidiEventGeneratUseCase
	{
	public:
		MidiEventGeneratUseCase(
				MidiReader& midiReader,
				Midi::MidiEventGenerator& generator,
				MidiEventDispatchUseCase& dispatcher);
		void execute();
	private:
		MidiReader& m_midiReader;
		Midi::MidiEventGenerator& m_midiEventGenerator;
		MidiEventDispatchUseCase& m_midiEventDispatchUseCase;
	};
}

#include "Application/UseCase/Midi/MidiEventGeneratUseCase_Impl.hpp"
