#pragma once
#include <concepts>
#include <span>

namespace Application::Ports::GateWay
{
	// PURPOSE:
	// インターフェース提供用のCRTP基底クラス
	template <typename Derived>
	struct IMidiReader
	{
		bool read(std::span<const uint8_t>& buf) {return static_cast<Derived*>(this)->readImpl(buf);}
		void armReceive() {return static_cast<Derived*>(this)->armReceiveImpl();}
	};

	// PURPOSE:
	// Midi信号読み取りの共通インターフェース契約
	template <typename T>
	concept MidiReaderConcept =
		std::is_base_of_v<IMidiReader<T>, T>;
}
