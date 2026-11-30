#pragma once
#include <span>
#include <stdint.h>
#include <variant>
#include "Infrastructure/Midi/Usb/UsbMidiReader.hpp"
#include "Infrastructure/Midi/Uart/UartMidiReader.hpp"
#include <functional>
#include "Application/Ports/Gateway/IMidiReader.hpp"

namespace Infrastructure::Midi
{
	namespace GateWay = Application::Ports::GateWay;

	class MidiReaderManager:public GateWay::IMidiReader<MidiReaderManager>
	{
	public:
		MidiReaderManager(Uart::UartMidiReader& uartMidiReader,Usb::UsbMidiReader& usbMidiReader);
		bool readImpl(std::span<const uint8_t>& buf);
		void armReceiveImpl();
	private:
		Uart::UartMidiReader& m_uartMidiReader;
		Usb::UsbMidiReader& m_usbMidiReader;


		using ActiveReader_t = std::variant<
				std::reference_wrapper<Uart::UartMidiReader>,
				std::reference_wrapper<Usb::UsbMidiReader>>;

		ActiveReader_t m_activeReader;

	};
}
