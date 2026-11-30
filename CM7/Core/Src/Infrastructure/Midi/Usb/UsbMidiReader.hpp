#pragma once
#include <stdint.h>
#include <span>
#include "Infrastructure/Config/MidiIOConfig.hpp"

namespace Infrastructure::Midi::Usb
{
	namespace MidiIOConfig = Infrastructure::Config;
	class UsbMidiReader
	{
	public:
		UsbMidiReader(std::array<uint8_t, MidiIOConfig::UsbMidiBufSize>& buffer);
		bool read(std::span<const uint8_t>& buf);
		void armReceive();
	private:
		uint8_t m_readIdx = 0;
		std::array<uint8_t, MidiIOConfig::UsbMidiBufSize>& m_midiRx;
		std::array<uint8_t, MidiIOConfig::UsbMidiBufSize> m_midiStream;
	};
}

