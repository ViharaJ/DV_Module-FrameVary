#include "ExampleModule.h"

#include <iostream>

void ExampleModule::run(const libcaer::events::EventPacketContainer &in) {
    long printInterval = config["printInterval"].getValue<dv::ConfigVariant::INTEGER>();

    auto packet = std::static_pointer_cast<const libcaer::events::PolarityEventPacket>(in.findEventPacketByType(POLARITY_EVENT));

    if (!packet) {
        return;
    }

    for (const auto &event : *packet) {
        if (!event.isValid()) {
            return;
        }

        if (event.getPolarity()) {
            numberOfPositiveEvents += 1;
        } else {
            numberOfNegativeEvents += 1;
        }

        if ((numberOfPositiveEvents + numberOfNegativeEvents) % printInterval == 0) {
            log.info << "Processed " << numberOfPositiveEvents << " positive events" << " and "
                << numberOfNegativeEvents << " negative events" << dv::logEnd;

            log.info.format("Positive to negative ratio: %.3f",
                            (((double)numberOfPositiveEvents) / ((double) numberOfNegativeEvents)));
        }
    }

}
