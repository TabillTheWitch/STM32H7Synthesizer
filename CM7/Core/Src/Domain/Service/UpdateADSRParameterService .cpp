#include "UpdateADSRParameterService.hpp"
namespace Domain::Service
{
	UpdateADSRParameterService::UpdateADSRParameterService(ADSR::ADSRParamPod& adsr)
			:m_adsr(adsr){};

	void UpdateADSRParameterService::execute(const ADSR::ADSRParam& adsr)
	{
		m_adsr.m_attackTime = adsr.attack();
		m_adsr.m_decayTime = adsr.decay();
		m_adsr.m_sustainLevel = adsr.sustain();
		m_adsr.m_sustainResetTime = adsr.sustainReset();
		m_adsr.m_releaseTime = adsr.release();
	}

	void UpdateADSRParameterService::execute(GateWay::Tags::ADSRAttack,const float data)
	{
		m_adsr.m_attackTime = data;
	}

	void UpdateADSRParameterService::execute(GateWay::Tags::ADSRDecay,const float data)
	{
		m_adsr.m_decayTime = data;
	}

	void UpdateADSRParameterService::execute(GateWay::Tags::ADSRSustain,const float data)
	{
		m_adsr.m_sustainLevel = data;
	}

	void UpdateADSRParameterService::execute(GateWay::Tags::ADSRSustainReset,const float data)
	{
		m_adsr.m_sustainResetTime = data;
	}

	void UpdateADSRParameterService::execute(GateWay::Tags::ADSRRelease,const float data)
	{
		m_adsr.m_releaseTime = data;
	}

}
