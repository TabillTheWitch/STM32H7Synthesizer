#pragma once
#include "Application/Ports/Gateway/IADSRStorageAccess.hpp"
#include "Domain/ADSR/ADSRParam.hpp"
#include "Domain/Service/UpdateADSRParameterService.hpp"

namespace Application::UseCase::UpdateParameter
{
	namespace GateWay = Application::Ports::GateWay;

	// PURPOSE:
	// ストレージのADSRパラメータ更新結果をDSP用ADSRパラメータに反映するユースケースクラス
	// HOW:
	// ストレージ更新後にMsgEventDispatcherからonMsgUpdateADSR等が呼ばれる
	// ORDER:
	// ストレージは事前に初期化されている必要がある
	template<GateWay::ADSRStorageAccessConcept Storage>
	class UpdateADSRUseCase
	{
	public:
		UpdateADSRUseCase(Storage& storage,Domain::Service::UpdateADSRParameterService& updateService);
		void onMsgUpdateADSR();
		void onMsgUpdateADSRAttack();
		void onMsgUpdateADSRDecay();
		void onMsgUpdateADSRSustain();
		void onMsgUpdateADSRSustainReset();
		void onMsgUpdateADSRRelease();
	private:
		Domain::ADSR::ADSRParam m_adsr;
		Storage& m_adsrStorage;
		Domain::Service::UpdateADSRParameterService& m_updateService;
	};
}

#include "UpdateADSRUseCase_Impl.hpp"
