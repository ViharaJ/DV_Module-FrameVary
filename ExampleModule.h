#ifndef DV_EXAMPLE_MODULE_CPP_LIBRARY_H
#define DV_EXAMPLE_MODULE_CPP_LIBRARY_H

#include <caer-sdk/module.hpp>

class ExampleModule : public caer::BaseModule {
private:
    long numberOfPositiveEvents = 0;
    long numberOfNegativeEvents = 0;


public:
    static const caer_event_stream_in inputStreams[];
    static const caer_event_stream_out *outputStreams;

    static const char* getName() {
        return "ExampleModule";
    }

    static const char* getDescription() {
        return "This is an example module that counts events and logs the number of events to dv";
    }

    static void getConfigOptions(std::map<std::string, caer::ConfigOption> &config) {
        config["printInterval"] = caer::ConfigOption::integerOption(
                "Interval in number of events in which the count should be printed", 10000);
    }

    void run(const libcaer::events::EventPacketContainer &in);
};

const caer_event_stream_in ExampleModule::inputStreams[] = {
        {POLARITY_EVENT, 1, true}
};

const caer_event_stream_out *ExampleModule::outputStreams = nullptr;


registerModuleClass(ExampleModule)
#endif