#pragma once
#include <span>
#include "Domain/Note/NoteState.hpp"
#include "Domain/Midi/NoteOnEventPod.hpp"
#include "Domain/Midi/NoteOffEventPod.hpp"
#include "Domain/ADSR/ADSRParamPod.hpp"
#include "Domain/Config/NoteStatePoolConfig.hpp"

namespace Domain::Pool
{
	namespace Note 		= Domain::Note;
	namespace Midi 		= Domain::Midi;
	namespace ADSR 		= Domain::ADSR;
	namespace WaveTable = Domain::WaveTable;
	namespace Config	= Domain::Config;

	// PURPOSE:
	// 最大発音数分のNote状態を集約するクラス
	// WAY:
	// NoteStatePodやActive判定用のbool値はdtcmに配置されるためコンストラクタでポインタとして渡される
	// HOW:
	// NoteOnイベント生成時にMidiEventDispatchUseCaseからcreateNoteState関数が呼ばれる
	// NoteOffイベント生成時にMidiEventDispatchUseCaseからnoteoff関数が呼ばれる
	// DSP処理内でadvancePhase関数とupdate関数が呼び出されてNoteStateのフェーズと状態を更新する
	class NoteStatePool
	{
	public:
		NoteStatePool() = delete;
		NoteStatePool(std::span<bool, Config::MAX_POLY> noteIsActive,std::span<Note::NoteStatePod, Config::MAX_POLY> notepod);
		void createNoteState(Midi::NoteOnEventPod noteon,WaveTable::TableIndexCache tableIdx);
		void update(const ADSR::ADSRParamPod& adsr, float dt);
		void noteoff(Midi::NoteOffEventPod noteoff);
		void advancePhaseByItNo(uint16_t no,float phaseDelta);


		inline float   getCurrentLevelByItNo(uint16_t no) const						{return m_slots[no].note.getCurrentLevel();}
		inline float   getVelocityByItNo(uint16_t no) const							{return m_slots[no].note.getVelocity();}
		inline uint8_t getChannelByItNo(uint16_t no) const							{return m_slots[no].note.getChannel();}
		inline uint8_t getNoteKeyByItNo(uint16_t no) const							{return m_slots[no].note.getNoteKey();}
		inline float   getPhaseByItNo(uint16_t no) const								{return m_slots[no].note.getPhase();}
		inline float   getFreqByItNo(uint16_t no) const								{return m_slots[no].note.getFreq();}
		inline WaveTable::TableIndexCache getTableIdxByItNo(uint16_t no) const		{return m_slots[no].note.getTableIdx();}

		bool isActive(uint16_t no) const;
	private:
		struct Slot
		{
			bool*     active;
			Note::NoteState note;
		};
		std::array<Slot, Config::MAX_POLY> m_slots;
	};
}
