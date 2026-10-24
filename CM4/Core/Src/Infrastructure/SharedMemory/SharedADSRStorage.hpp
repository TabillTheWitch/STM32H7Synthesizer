#pragma once
#include "Domain/ADSR/ADSRParam.hpp"
#include "Infrastructure/Memory/SharedData/SharedADSRParamPod.hpp"
#include "Application/Ports/Gateway/IADSRStorageAccess.hpp"
#include "Infrastructure/SharedMemory/SharedMemoryAccessor.hpp"

namespace Infrastructure::SharedMemory
{
	namespace GateWay = Application::Ports::GateWay;

	// PURPOSE:
	// 共有メモリに配置されるADSRパラメータの取得/更新を実行するクラス
	// WAY:
	// タグで取得/更新するフィールドの識別を可能とする
	// sharedMemoryInitializationをコンストラクタから分離する意図は
	// 起動直後に共有メモリの値を参照すると処理が停止するため
	//　CONSTRAINT：
	// sharedMemoryInitializationは起動後少なくとも10ms経過した後に実行すること
	class SharedADSRStorage : public GateWay::IADSRStorageAccess<SharedADSRStorage>
	{
	public:
		SharedADSRStorage(SharedMemoryAccessor& accessor)
			: m_Accessor(accessor) {}

		bool loadImpl(Domain::ADSR::ADSRParam& param);
		bool loadFieldImpl(GateWay::Tags::ADSRAttack,float& data);
		bool loadFieldImpl(GateWay::Tags::ADSRDecay,float& data);
		bool loadFieldImpl(GateWay::Tags::ADSRSustain,float& data);
		bool loadFieldImpl(GateWay::Tags::ADSRSustainReset,float& data);
		bool loadFieldImpl(GateWay::Tags::ADSRRelease,float& data);
		bool storeImpl(const Domain::ADSR::ADSRParam& param);
		bool updateFieldImpl(GateWay::Tags::ADSRAttack,const float data);
		bool updateFieldImpl(GateWay::Tags::ADSRDecay,const float data);
		bool updateFieldImpl(GateWay::Tags::ADSRSustain,const float data);
		bool updateFieldImpl(GateWay::Tags::ADSRSustainReset,const float data);
		bool updateFieldImpl(GateWay::Tags::ADSRRelease,const float data);
		bool sharedMemoryInitialization();
	private:
		Domain::ADSR::ADSRParam m_AdsrCache{};
		SharedMemoryAccessor& m_Accessor;

	};
}

#include "SharedADSRStorage_Impl.hpp"
