#pragma once
#include "Domain/Envelope/EnvelopeStateMachine.hpp"
#include "Domain/ADSR/ADSRParamPod.hpp"
#include "Domain/Note/NoteStatePod.hpp"
#include "Domain/Midi/NoteOnEventPod.hpp"
#include "Domain/WaveTable/TableIndexCache.hpp"

namespace Domain::Note
{
	namespace ADSR 		= Domain::ADSR;
	namespace Envelope 	= Domain::Envelope;
	namespace Midi 		= Domain::Midi;
	namespace WaveTable = Domain::WaveTable;

	// PURPOSE:
	// Note状態を管理するクラス
	// WAY:
	// NoteStatePodはdtcmに配置されるためポインタとして渡される
	// HOW:
	// NoteOnイベント生成時にNoteStatePoolからinitialize関数が呼び出されてNoteOn状態として初期化する
	// NoteOffイベント生成時にNoteStatePoolからnoteoff関数が呼びされてNoteOff状態にする
	// DSP処理内でNoteStatePoolからadvancePhase関数とupdate関数が呼び出されてフェーズとエンベロープ状態を更新する
	class NoteState
	{
	public:
		NoteState() = default;
		NoteState(NoteStatePod& notestate);
		bool isReleased() const;
		bool isRelease() const;
		void initialize(const Midi::NoteOnEventPod noteon,WaveTable::TableIndexCache tableIdx);
		void update(const ADSR::ADSRParamPod& adsr, float dt);
		void noteoff();
		void advancePhase(float phaseDelta);

		inline float 						getCurrentLevel() const			{ return m_noteState->m_envelope.m_currentLevel;}
		inline float 						getVelocity() const				{ return m_noteState->m_velocity;}
		inline uint8_t 						getChannel() const 				{ return m_noteState->m_channel; }
		inline uint8_t 						getNoteKey() const 				{ return m_noteState->m_noteKey; }
		inline float 						getPhase() const 				{ return m_noteState->m_phase; }
		inline float 						getFreq() const		 			{ return m_noteState->m_freq; }
		inline WaveTable::TableIndexCache 	getTableIdx() const	{ return m_noteState->m_tableIdxCache; }

	private:
		NoteStatePod* m_noteState;
		Envelope::EnvelopeStateMachine m_envelopeStateMachine;
	};
}
