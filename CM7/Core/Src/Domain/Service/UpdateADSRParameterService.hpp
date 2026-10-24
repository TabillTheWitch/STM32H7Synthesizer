#pragma once
#include "Domain/ADSR/ADSRParamPod.hpp"
#include "Domain/ADSR/ADSRParam.hpp"
#include "Application/Ports/Gateway/Tags/ADSRGateWayTag.hpp"

namespace Domain::Service
{
	namespace GateWay = Application::Ports::GateWay;
	namespace ADSR	  = Domain::ADSR;
	// PURPOSE:
	// エンベロープ状態遷移で使用するADSRパラメータを更新するサービスクラス
	// WAY:
	// サービスクラスためサービスに関わるもの以外は実態を持たない
	class UpdateADSRParameterService
	{
	public:
		UpdateADSRParameterService(ADSR::ADSRParamPod& adsr);
		void execute(const ADSR::ADSRParam& adsr);
		void execute(GateWay::Tags::ADSRAttack,const float data);
		void execute(GateWay::Tags::ADSRDecay,const float data);
		void execute(GateWay::Tags::ADSRSustain,const float data);
		void execute(GateWay::Tags::ADSRSustainReset,const float data);
		void execute(GateWay::Tags::ADSRRelease,const float data);
	private:
		ADSR::ADSRParamPod& m_adsr;
	};
}
