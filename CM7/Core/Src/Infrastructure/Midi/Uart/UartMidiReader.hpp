#pragma once
#include <stdint.h>
#include <span>
#include "Core/RingBuffer.hpp"
#include "Infrastructure/Config/MidiIOConfig.hpp"

namespace Infrastructure::Midi::Uart
{
	namespace MidiIOConfig = Infrastructure::Config;
	class UartMidiReader
	{
	public:
		UartMidiReader(Core::RingBuffer<uint8_t,MidiIOConfig::UartMidiBufSize>& buffer);

		bool read(std::span<const uint8_t>& buf);
	private:
		Core::RingBuffer<uint8_t,MidiIOConfig::UartMidiBufSize>& m_ringBuf;
		std::array<uint8_t, MidiIOConfig::UartMidiBufSize> m_midiRx;
	};
}
