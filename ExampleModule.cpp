#include "ExampleModule.hpp"

#include <dv-sdk/data/event.hpp>

void ExampleModule::run() {
	auto packet = inputs.get<dv::EventPacket>("events");

	auto printInterval = config.get<dv::Config::AttributeType::INT>("printInterval");

	for (const auto &event : packet) {
		if (event.polarity()) {
			numberOfPositiveEvents += 1;
		}
		else {
			numberOfNegativeEvents += 1;
		}

		if (((numberOfPositiveEvents + numberOfNegativeEvents) % printInterval) == 0) {
			log.info << "Processed " << numberOfPositiveEvents << " positive events and " << numberOfNegativeEvents
					 << " negative events." << dv::logEnd;

			log.info.format("Positive to negative ratio: %.3f",
				(static_cast<double>(numberOfPositiveEvents) / static_cast<double>(numberOfNegativeEvents)));
		}
	}
}
