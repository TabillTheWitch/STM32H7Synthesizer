#pragma once

namespace Presentation::ControllerManager
{
	template<Presentation::Concept::ViewControllerConcept ADSRViewController>
	ViewControllerManager<ADSRViewController>::ViewControllerManager(ADSRViewController& adsrViewController)
	:m_ADSRViewController(adsrViewController),m_viewController(m_ADSRViewController)
	{}

	template<Presentation::Concept::ViewControllerConcept ADSRViewController>
	void ViewControllerManager<ADSRViewController>::onUpButton()
	{
		std::visit([this](auto& view)
				{
					return view.get().onUpButton();
				}, m_viewController);
	}

	template<Presentation::Concept::ViewControllerConcept ADSRViewController>
	void ViewControllerManager<ADSRViewController>::onDownButton()
	{
		std::visit([this](auto& view)
				{
					return view.get().onDownButton();
				}, m_viewController);
	}

	template<Presentation::Concept::ViewControllerConcept ADSRViewController>
	void ViewControllerManager<ADSRViewController>::onLeftButton()
	{
		std::visit([this](auto& view)
				{
					return view.get().onLeftButton();
				}, m_viewController);
	}

	template<Presentation::Concept::ViewControllerConcept ADSRViewController>
	void ViewControllerManager<ADSRViewController>::onRightButton()
	{
		std::visit([this](auto& view)
				{
					return view.get().onRightButton();
				}, m_viewController);
	}
}
