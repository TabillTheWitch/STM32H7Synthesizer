#pragma once
#include <concepts>
#include "Presentation/Common/E_ControllerResult.hpp"

namespace Presentation::Concept
{
	// PURPOSE:
	// インターフェース提供用のCRTP基底クラス
	template <typename Derived, typename UISpecDTO>
	struct IViewController
	{
		using UISpecDtoType = UISpecDTO;
		template<typename T>
		using UISpecDto_t = typename T::UISpecDtoType;

		Common::E_ControllerResult onUpButton() {return static_cast<Derived*>(this)->onUpButtonImpl();}
		Common::E_ControllerResult onDownButton() {return static_cast<Derived*>(this)->onDownButtonImpl();}
		Common::E_ControllerResult onLeftButton() {return static_cast<Derived*>(this)->onLeftButtonImpl();}
		Common::E_ControllerResult onRightButton() {return static_cast<Derived*>(this)->onRightButtonImpl();}
		void updateSpec(const UISpecDTO spec) {return static_cast<Derived*>(this)->updateSpecImpl(spec);}
	};

	// PURPOSE:
	// ViewController共通インターフェース契約
	template<typename T>
	concept ViewControllerConcept =
	requires
	{
	    typename T::UISpecDtoType;
	};
}
