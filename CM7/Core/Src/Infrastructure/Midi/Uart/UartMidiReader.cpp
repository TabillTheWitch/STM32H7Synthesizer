#include "Infrastructure/Midi/Uart/UartMidiReader.hpp"

namespace Infrastructure::Midi::Uart
{
	UartMidiReader::UartMidiReader(Core::RingBuffer<uint8_t,MidiIOConfig::UartMidiBufSize>& buffer)
			:m_ringBuf(buffer){}

	bool UartMidiReader::read(std::span<const uint8_t>& buf)
	{
		uint8_t data = 0;
		uint8_t readCount = 0;

		while(m_ringBuf.dequeue(data))
		{
			m_midiRx[readCount] = data;
			readCount++;
		}

		buf = std::span(m_midiRx.data(),readCount);
		return true;
	}
}
