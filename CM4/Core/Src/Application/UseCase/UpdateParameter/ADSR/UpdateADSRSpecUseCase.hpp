#pragma once
#include "Application/Ports/OutPort/IOutPortSpecProvider.hpp"
#include "Domain/ADSR/ADSRParam.hpp"
#include "Domain/ADSR/ADSRSpecDTO.hpp"

namespace Application::UseCase::UpdateParameter::ADSR
{
	namespace OutPort = Application::Ports::OutPort;

	// PURPOSE:
	//　プレゼンテーション層へADSRパラメータのスペック情報を渡すユースケースクラス
	// SCOPE:
	// スペック情報を渡すのみでデータ本体は渡さない
	template<OutPort::OutPortSpecProviderConcept<Domain::ADSR::ADSRSpecDTO> SpecProvider>
	class UpdateADSRSpecUseCase
	{
	public:
		UpdateADSRSpecUseCase(SpecProvider& specprovider)
			: m_SpecProvider(specprovider) {}

		void execute();

		SpecProvider& m_SpecProvider;
	};
}

#include "UpdateADSRSpecUseCase_Impl.hpp"
