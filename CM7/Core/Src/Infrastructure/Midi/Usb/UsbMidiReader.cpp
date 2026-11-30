#include "Infrastructure/Midi/Usb/UsbMidiReader.hpp"
#include "usb_host.h"

namespace Infrastructure::Midi::Usb
{
	UsbMidiReader::UsbMidiReader(std::array<uint8_t, MidiIOConfig::UsbMidiBufSize>& buffer):m_midiRx(buffer){};
	/*
	bool UsbMidiReader::read(std::span<const uint8_t>& buf)
	{
		USBH_StatusTypeDef usbh_status;
		usbh_status = MX_USB_HOST_Process();

		uint8_t out = 0;

		switch(usbh_status)
		{
			case USBH_MIDI_START:
				MX_USBH_BulkReceiveData(m_midiRx.data(),MidiIOConfig::UsbMidiBufSize);
				break;
			case USBH_MIDI_RECEIVE_COMPLETE:
				for(size_t i=0; i < MidiIOConfig::UsbMidiBufSize; i+=4)
				{
				    if(m_midiRx[i] == 0) continue;
				    m_midiStream[out++] = m_midiRx[i+1];
				    m_midiStream[out++] = m_midiRx[i+2];
				    m_midiStream[out++] = m_midiRx[i+3];
				}
				buf = std::span(m_midiStream.data(), out);
				return true;
			default:
				break;
		}
		return false;
	}
	*/
	bool UsbMidiReader::read(std::span<const uint8_t>& buf)
	{
		USBH_StatusTypeDef usbh_status;
		static bool startflag = false;
		uint8_t out = 0;
		if(!startflag)
		{
			usbh_status = MX_USB_HOST_Process();
			if (usbh_status != USBH_MIDI_START) return false;
		}
		else
		{
			usbh_status = MX_USBH_LL_GetURBState();
		}
		switch(usbh_status)
		{
			case USBH_MIDI_START:
				MX_USBH_BulkReceiveData(m_midiRx.begin(),64);
				startflag = true;
				break;
			case USBH_URB_DONE:
				for(size_t i=0; i < MidiIOConfig::UsbMidiBufSize; i+=4)
				{
					if(m_midiRx[i] == 0) continue;
					m_midiStream[out++] = m_midiRx[i+1];
					m_midiStream[out++] = m_midiRx[i+2];
					m_midiStream[out++] = m_midiRx[i+3];
				}
				buf = std::span(m_midiStream.data(), out);
				return true;
			default:
				break;
		}
		return false;
	}

	void UsbMidiReader::armReceive()
	{
		MX_USBH_BulkReceiveData(m_midiRx.data(),MidiIOConfig::UsbMidiBufSize);
	}


}
