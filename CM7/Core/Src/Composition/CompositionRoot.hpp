#pragma once
#include "Infrastructure/I2S/I2SDmaBufferStorage.hpp"
#include "Application/UseCase/Midi/InputMidiSignalUseCase.hpp"
#include "Application/UseCase/Midi/MidiEventGeneratUseCase.hpp"
#include "Application/UseCase/Audio/AudioOutUseCase.hpp"
#include "Infrastructure/Event/MsgEventReceiver.hpp"
#include "Application/Event/MsgEventDispatcher.hpp"
#include "Infrastructure/Midi/MidiReaderManager.hpp"

namespace Composition
{
	using I2SStorage = Infrastructure::I2S::I2SDmaBufferStorage;
	using MidiReaderManager = Infrastructure::Midi::MidiReaderManager;

	void CompositInitialization();
	Infrastructure::Event::MsgEventReceiver& GetMsgEventReceiver();
	Infrastructure::I2S::I2SDmaBufferStorage& GetAudioOutBuffer();
	Application::UseCase::Audio::AudioOutUseCase<I2SStorage>& GetAudioOutUseCase();
	Application::UseCase::Midi::InputMidiSignalUseCase& GetInputMidiSignalUseCase();
	Application::UseCase::Midi::MidiEventGeneratUseCase<MidiReaderManager>& GetMidiEventGeneratUseCase();
	uint8_t* GetUARTRxByte();
}
