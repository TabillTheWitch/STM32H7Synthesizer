#include <stdint.h>

namespace Application::UseCase::Midi
{
	template<GateWay::MidiReaderConcept MidiReader>
	MidiEventGeneratUseCase<MidiReader>::MidiEventGeneratUseCase(
						MidiReader& midiReader,
						Midi::MidiEventGenerator& generator,
						MidiEventDispatchUseCase& dispatcher
						):m_midiReader(midiReader),m_midiEventGenerator(generator),m_midiEventDispatchUseCase(dispatcher){}

	template<GateWay::MidiReaderConcept MidiReader>
	void MidiEventGeneratUseCase<MidiReader>::execute()
	{
		std::span<const uint8_t> buf;

		 if(m_midiReader.read(buf))
		 {
			 for(auto data:buf)
			 {
				 m_midiEventGenerator.inputData(data);
				 if (m_midiEventGenerator.isGeneratcomp())
				 {
					 Midi::EventData eventData;
					 eventData = m_midiEventGenerator.createEventGenerat();
					 m_midiEventDispatchUseCase.execute(eventData);
				 }
			 }
			 m_midiReader.armReceive();
		  }
	}
}
