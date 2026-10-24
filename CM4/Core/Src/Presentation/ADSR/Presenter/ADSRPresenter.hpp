#pragma once
#include "Application/Ports/OutPort/IOutPortPresenter.hpp"
#include "Domain/ADSR/ADSRParamDTO.hpp"
#include "Presentation/ADSR/DTO/ADSRUIDTO.hpp"
#include "Presentation/ADSR/View/ADSRView.hpp"

namespace Presentation::ADSR::Presenter
{
	namespace GateWay = Application::Ports::GateWay;
	namespace OutPort = Application::Ports::OutPort;

	// PURPOSE:
	// ADSRパラメータとカーソル位置情報をビューへ渡すクラス
	// HOW:
	// アプリケーション層からビューへパラメータ情報を渡すために使用される
	// コントローラーからビューへカーソル位置情報を渡すために使用される
	// SCOPE:
	// データをUIコントローラー用のDTOに変換して渡す以外のことはしない
	template<GateWay::DisplayDriverConcept DisplayDriver>
	class ADSRPresenter:
			public OutPort::IOutPortPresenter<ADSRPresenter<DisplayDriver>,Domain::ADSR::ADSRParamDTO>
	{
		using ADSRView = Presentation::ADSR::View::ADSRView<DisplayDriver>;
	public:
		ADSRPresenter(ADSRView& view) : m_view(view) {};
		void presentOutPortImpl(const Domain::ADSR::ADSRParamDTO& dto);
		void presentCursor(uint8_t cursorCol,uint8_t cursorRow);
	private:
		ADSRView& m_view;
	};
}
#include "ADSRPresenter_impl.hpp"
