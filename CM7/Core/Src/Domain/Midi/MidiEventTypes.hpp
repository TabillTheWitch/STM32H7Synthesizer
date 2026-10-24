#pragma once
#include <stdint.h>
#include <variant>
#include <string>
#include "Domain/Midi/NoteOnEventPod.hpp"
#include "Domain/Midi/NoteOffEventPod.hpp"

namespace Domain::Midi
{
	using ErrResult = std::string;
	// PURPOSE:
	// Midiイベントジェネレータから生成されるデータの型エイリアス
	using EventData = std::variant<std::monostate,NoteOnEventPod, NoteOffEventPod, ErrResult>;
	inline constexpr uint8_t NOTEON = 0x90;
	inline constexpr uint8_t NOTEOFF = 0x80;
}
