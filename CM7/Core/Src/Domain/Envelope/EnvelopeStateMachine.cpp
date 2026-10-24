#include "Domain/Envelope/EnvelopeStateMachine.hpp"
#include "Domain/Envelope/UpdateImpl/EnvelopeUpdate.hpp"

namespace Domain::Envelope
{
	namespace UpdateImpl = Domain::Envelope::UpdateImpl;

	__attribute__((section(".itcm"), noinline))
	EnvelopeStateMachine::EnvelopeStateMachine(){};

	__attribute__((section(".itcm"), noinline))
	void EnvelopeStateMachine::noteOff(EnvelopeStatePod& envelope)
	{
		if (!isRelease(envelope) && !isReleased(envelope))
		{
			envelope.m_prevStateLevel = envelope.m_currentLevel;
			envelope.m_elapsed = 0.0f;
			envelope.m_state = E_EnvelopeState::Release;
		}
	}

	__attribute__((section(".itcm"), noinline))
	void EnvelopeStateMachine::reset(EnvelopeStatePod& envelope,E_EnvelopeState state)
	{
		envelope.m_prevStateLevel = envelope.m_currentLevel;
		envelope.m_elapsed = 0.0f;
		envelope.m_state = state;
	}

	__attribute__((section(".itcm"), noinline))
	void EnvelopeStateMachine::update(EnvelopeStatePod& envelope,const Domain::ADSR::ADSRParamPod& adsr, float dt)
	{

		switch (envelope.m_state)
		{
		case E_EnvelopeState::Attack:    UpdateImpl::updateAttack(envelope, adsr, dt); break;
		case E_EnvelopeState::Decay:     UpdateImpl::updateDecay(envelope, adsr, dt); break;
		case E_EnvelopeState::Sustain:   UpdateImpl::updateSustain(envelope, adsr, dt); break;
		case E_EnvelopeState::Sustained: UpdateImpl::updateSustained(envelope, adsr, dt); break;
		case E_EnvelopeState::Release:   UpdateImpl::updateRelease(envelope, adsr, dt); break;
		case E_EnvelopeState::Released:  UpdateImpl::updateReleased(envelope, adsr, dt); break;
		}
	}

	__attribute__((section(".itcm"), noinline))
	bool EnvelopeStateMachine::isReleased(EnvelopeStatePod& envelope) const
	{
		return envelope.m_state == E_EnvelopeState::Released;
	}

	__attribute__((section(".itcm"), noinline))
	bool EnvelopeStateMachine::isRelease(EnvelopeStatePod& envelope) const
	{
		return envelope.m_state == E_EnvelopeState::Release;
	}
}
