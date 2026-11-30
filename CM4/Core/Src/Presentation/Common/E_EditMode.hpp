#pragma once
#include <stdint.h>
namespace Presentation::Common
{
	// PURPOSE:
	// 画面の選択モードの判定用に使用される
	enum class E_EditMode : uint8_t
	{
		Idle,		// 画面切り替え可能
		Select,		// 編集対象パラメータ選択中
		Edit		// パラメータ編集中
	};
}
