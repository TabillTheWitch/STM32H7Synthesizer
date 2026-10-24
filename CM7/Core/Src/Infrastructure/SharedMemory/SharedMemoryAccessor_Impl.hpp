

namespace Infrastructure::SharedMemory
{
	inline volatile SharedData::SharedADSRParamPod* SharedMemoryAccessor::adsr()
	{
		return m_AdsrShared;
	}

	inline volatile SharedData::SharedEventBuffer* SharedMemoryAccessor::msgbuf()
	{
		return m_MsgBufShared;
	}

}
