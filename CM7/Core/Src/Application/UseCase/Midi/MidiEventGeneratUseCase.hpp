#pragma once
#include "Domain/Midi/MidiEventGenerator.hpp"
#include "Application/UseCase/Midi/MidiEventDispatchUseCase.hpp"
#include "Core/RingBuffer.hpp"
#include "Application/Config/MidiIOConfig.hpp"

namespace Application::UseCase::Midi
{
	namespace Midi = Domain::Midi;
	// PURPOSE:
	// Midi信号を解析しMidiイベントを生成するユースケースクラス
	// HOW:
	// リングバッファからMidi信号を取得しイベント生成をする
	// SCOPE:
	// Midiイベントの生成までを実行してその後のイベント処理はディスパッチャで割り振る
	// CONSTRAINT:
	// 処理負荷が高いため割り込みコンテキストでは実行してはならない
	class MidiEventGeneratUseCase
	{
	public:
		MidiEventGeneratUseCase() = delete;
		MidiEventGeneratUseCase(
				Core::RingBuffer<uint8_t,Application::Config::MidiInputRingBufferSize>& buf,
				Midi::MidiEventGenerator& generator,
				MidiEventDispatchUseCase& dispatcher);
		void execute();
	private:
		Core::RingBuffer<uint8_t,Application::Config::MidiInputRingBufferSize>& m_ringBuf;
		Midi::MidiEventGenerator& m_midiEventGenerator;
		MidiEventDispatchUseCase& m_midiEventDispatchUseCase;
	};
}
