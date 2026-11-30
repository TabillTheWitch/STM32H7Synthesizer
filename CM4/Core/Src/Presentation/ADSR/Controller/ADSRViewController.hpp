#pragma once
#include "Domain/ADSR/ADSRParamDTO.hpp"
#include "Application/UseCase/UpdateParameter/ADSR/ADSRUpdateTag.hpp"
#include "Presentation/ADSR/Presenter/ADSRPresenter.hpp"
#include "Presentation/ADSR/DTO/ADSRUISpecDTO.hpp"
#include "Presentation/Common/E_EditMode.hpp"
#include "Presentation/Common/E_ControllerResult.hpp"
#include "Application/UseCase/UpdateParameter/ADSR/UpdateADSRUseCase.hpp"
#include "Presentation/Concept/IViewController.hpp"

namespace Presentation::ADSR::Controller
{
	namespace GateWay = Application::Ports::GateWay;
	namespace ADSRTag = Application::UseCase::UpdateParameter::ADSR;
	namespace Common  = Presentation::Common;

	// PURPOSE:
	// ボタン押下後にADSR画面更新とADSRパラメータ更新の実行を制御するクラス
	// HOW:
	// ボタン押下後にディスパッチャー(アプリケーション層)からイベントハンドラしてonUpButton等の関数が実行される
	// ORDER:
	// ハンドラ関数実行前にsetSpecでADSRパラメータのスペック情報をセットしている必要がある
	// SCOPE:
	// ADSR画面更新とADSRパラメータ更新を実行するかの判断のみで実際の更新処理はこのクラスでは実行しない
	template<GateWay::ADSRStorageAccessConcept StorageAccess,
			 GateWay::MsgEventSenderConcept MsgSender,
			 GateWay::DisplayDriverConcept DisplayDriver>
	class ADSRViewController :public Concept::IViewController<ADSRViewController<StorageAccess,MsgSender,DisplayDriver>,DTO::ADSRUISpecDTO>
	{
		using Presenter = Presentation::ADSR::Presenter::ADSRPresenter<DisplayDriver>;
		using UpdateUseCase = Application::UseCase::UpdateParameter::ADSR::UpdateADSRUseCase<StorageAccess,Presenter,MsgSender>;

	public:
		ADSRViewController(UpdateUseCase& updateUseCase,Presenter &presenter);
		Common::E_ControllerResult onUpButtonImpl();
		Common::E_ControllerResult onDownButtonImpl();
		Common::E_ControllerResult onLeftButtonImpl();
		Common::E_ControllerResult onRightButtonImpl();
		void updateSpecImpl(const DTO::ADSRUISpecDTO spec);
	private:

		UpdateUseCase& m_UpdateUseCase;
		Presenter& m_Presenter;

		uint8_t m_Row;
		uint8_t m_Col;
		Common::E_EditMode m_editmode;
		DTO::ADSRUISpecDTO m_spec;

		void addParameter();
		void subParameter();
		void advanceEditDigit();
	};
}

#include "ADSRViewController_Impl.hpp"
