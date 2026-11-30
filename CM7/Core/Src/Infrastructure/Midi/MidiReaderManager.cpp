#include "Infrastructure/Midi/MidiReaderManager.hpp"

namespace Infrastructure::Midi
{
	MidiReaderManager::MidiReaderManager(Uart::UartMidiReader& uartMidiReader,Usb::UsbMidiReader& usbMidiReader)
	:m_uartMidiReader(uartMidiReader),m_usbMidiReader(usbMidiReader),m_activeReader(usbMidiReader)
	{}

	bool MidiReaderManager::readImpl(std::span<const uint8_t>& buf)
	{
		return std::visit([&buf](auto& reader)
						{
							return reader.get().read(buf);
						}, m_activeReader);
	}

	void MidiReaderManager::armReceiveImpl()
	{
	    if (auto* reader =
	            std::get_if<std::reference_wrapper<Usb::UsbMidiReader>>(&m_activeReader))
	    {
	        reader->get().armReceive();
	    }
	}
}
