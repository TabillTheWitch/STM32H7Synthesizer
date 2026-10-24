#pragma once
#include "Infrastructure/Memory/SharedData/SharedADSRParamPod.hpp"
#include "Infrastructure/Memory/SharedData/SharedEventBuffer.hpp"

namespace Infrastructure::Memory
{
	extern volatile SharedData::SharedADSRParamPod shared_Adsr;
	extern volatile SharedData::SharedEventBuffer shared_EventBuffer;
}
