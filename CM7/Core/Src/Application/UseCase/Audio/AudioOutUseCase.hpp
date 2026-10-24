#pragma once
#include "Domain/Service/WaveOutputService.hpp"
#include "Application/Ports/Gateway/IAudioBufferAccess.hpp"
#include <span>

namespace Application::UseCase::Audio
{
	namespace GateWay = Application::Ports::GateWay;

	// PURPOSE:
	// 生成したオーディオ波形をオーディオバッファに書き込むユースケースクラス
	// HOW:
	// DSPループタスクにて本クラスのexecuteを繰り返し実行する
	// CONSTRAINT:
	// 処理負荷が高いため割り込みコンテキストで実行しては行けない
	// ORDER:
	// 事前にm_AudioBufferAccessの初期化が完了している必要がある
	template<GateWay::AudioBufferAccessConcept AudioBufferAccess>
	class AudioOutUseCase
	{
	public:
		AudioOutUseCase(Domain::Service::WaveOutputService& service,AudioBufferAccess& access);
		void execute();
	private:
		Domain::Service::WaveOutputService& m_WaveOutputService;
		AudioBufferAccess& m_AudioBufferAccess;
		//uint16_t test;
	};
}

#include "AudioOutUseCase_Impl.hpp"
