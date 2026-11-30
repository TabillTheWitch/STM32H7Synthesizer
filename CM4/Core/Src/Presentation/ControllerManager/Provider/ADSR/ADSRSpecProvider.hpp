#pragma once
#include "Application/Ports/OutPort/IOutPortSpecProvider.hpp"
#include "Presentation/ADSR/DTO/ADSRUIDTO.hpp"
#include "Presentation/ADSR/DTO/ADSRUISpecDTO.hpp"
#include "Domain/ADSR/ADSRSpecDTO.hpp"
#include "Presentation/ADSR/Controller/ADSRViewController.hpp"

namespace Presentation::ControllerManager::Provider::ADSR
{
	namespace GateWay 		= Application::Ports::GateWay;
	namespace OutPort 		= Application::Ports::OutPort;
	namespace Controller 	= Presentation::ADSR::Controller;

	// PURPOSE:
	// ADSRパラメータのスペック情報をコントローラーへ渡すクラス
	// HOW:
	// アプリケーション層からコントローラーへスペック情報を渡すために使用される
	// SCOPE:
	// データをUIコントローラー用のDTOに変換して渡す以外のことはしない
	template<GateWay::ADSRStorageAccessConcept StorageAccess,
			 GateWay::MsgEventSenderConcept MsgSender,
			 GateWay::DisplayDriverConcept DisplayDriver>
	class ADSRSpecProvider:
			public OutPort::IOutPortSpecProvider<ADSRSpecProvider<StorageAccess,MsgSender,DisplayDriver>,
			Domain::ADSR::ADSRSpecDTO>
	{
		using ViewController = Controller::ADSRViewController<StorageAccess,MsgSender,DisplayDriver>;
	public:
		ADSRSpecProvider(ViewController& viewController);
		void provideSpecImpl(const Domain::ADSR::ADSRSpecDTO& dto);
	private:
		ViewController& m_viewController;
	};
}
#include "ADSRSpecProvider_Impl.hpp"
