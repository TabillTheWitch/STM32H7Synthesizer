#pragma once
#include <stdint.h>
namespace Presentation::Common
{
	// PURPOSE:
	// ボタンイベント処理結果としてViewControllerManagerへ通知するアクション
	enum class E_ControllerResult
	{
	    None,
	    NextScreen,
	    PreviousScreen
	};
}
