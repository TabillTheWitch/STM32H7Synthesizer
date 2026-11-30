#pragma once
#include "Domain/Config/NoteStatePoolConfig.hpp"
#include "Domain/Note/NoteStatePod.hpp"
#include "Domain/Config/WaveTableConfig.hpp"
#include "Domain/ADSR/ADSRParamPod.hpp"
#include <array>
#include "Infrastructure/Config/MidiIOConfig.hpp"

namespace Infrastructure::Memory
{
	extern Domain::Note::NoteStatePod dtcm_NoteStatePods[Domain::Config::MAX_POLY];
	extern bool dtcm_blNoteActive[Domain::Config::MAX_POLY];

	using waveTablePod = std::array<float, Domain::Config::WaveTableSize>;
	extern std::array<waveTablePod, Domain::Config::BandLmitedTableSize> dtcm_waveTablePods;

	extern Domain::ADSR::ADSRParamPod dtcm_ADSRParamPod;

	extern std::array<uint8_t, Infrastructure::Config::UsbMidiBufSize> dtcm_usbMidiRx;
}
