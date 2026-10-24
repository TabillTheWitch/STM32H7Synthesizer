#pragma once
#include "Core/RingBuffer.hpp"
#include "Application/Config/MidiIOConfig.hpp"

namespace Application::UseCase::Midi
{
	// PURPOSE:
	// 受信したMidi信号をキューにセットするユースケースクラス
	// HOW:
	// Midi受信時の割り込み関数にてexecuteを実行する
	// SCOPE:
	// キューのセットのみで信号解析は実行しない
	class InputMidiSignalUseCase
	{
	public:
		explicit InputMidiSignalUseCase(Core::RingBuffer<uint8_t,Application::Config::MidiInputRingBufferSize>& buf) :m_ringBuf(buf) {}
		bool execute(uint8_t signal);
	private:
		Core::RingBuffer<uint8_t,Application::Config::MidiInputRingBufferSize>& m_ringBuf;
	};
}

#include "InputMidiSignalUseCase_Impl.hpp"
