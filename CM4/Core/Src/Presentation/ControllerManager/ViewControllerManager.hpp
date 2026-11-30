#pragma once
#include "Presentation/Concept/IviewController.hpp"
#include "Presentation/ADSR/DTO/ADSRUISpecDTO.hpp"
#include <variant>

namespace Presentation::ControllerManager
{
	template<Presentation::Concept::ViewControllerConcept ADSRViewController>
	class ViewControllerManager
	{
		// PURPOSE:
		// ViewControllerの共通インターフェース契約
		//template <typename... Ts>
		//requires(Presentation::Concept::ViewControllerConcept<Ts> &&...)
		//using ViewControllerVariant = std::variant<Ts*...>;

		//using ADSRViewController = ViewController::ADSRViewController<StorageAccess,MsgSender,DisplayDriver>;
	public:
		ViewControllerManager(ADSRViewController& adsrViewController);
		void onUpButton();
		void onDownButton();
		void onLeftButton();
		void onRightButton();
		void updateSpec(const Presentation::ADSR::DTO::ADSRUISpecDTO spec);
	private:
		ADSRViewController& m_ADSRViewController;
		using ActiveControler = std::variant<std::reference_wrapper<ADSRViewController>>;
		ActiveControler m_viewController;
	};
}

#include "Presentation/ControllerManager/ViewControllerManager_Impl.hpp"
