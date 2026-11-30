#pragma once
#include <cstddef>

namespace Infrastructure::Config
{
	// PURPOSE:
	// USBMidi受信用バッファーのサイズ定義
	inline constexpr std::size_t UsbMidiBufSize = 64;

	// PURPOSE:
	// UARTMidi受信用バッファーのサイズ定義
	inline constexpr std::size_t UartMidiBufSize = 32;
}
