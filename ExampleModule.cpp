#include <dv-sdk/module.hpp>

class ExampleModule : public dv::ModuleBase {
private:
	long numberOfEvents = 0;

public:
	static void addInputs(dv::InputDefinitionList &in) {
		in.addEventInput("events");
	}

	static const char *getDescription() {
		return (
				"This is an example module that counts positive events and logs the number to DV logging.");
	}

	static void getConfigOptions(dv::RuntimeConfig &config) {
		config.add("printInterval",
				   dv::ConfigOption::intOption(
						   "Interval in number of events between consecutive printing of the event number.", 10000));
	}

	void run() override {
        auto inData = inputs.getEventInput("events").events();

        auto printInterval = config.get<dv::Config::AttributeType::INT>("printInterval");

        for (const auto &event : inData) {
            if (event.polarity()) {
                numberOfEvents += 1;

                if (numberOfEvents % printInterval == 0) {
                    log.info << "Processed " << numberOfEvents << " positive events" << dv::logEnd;
                }
            }
        }
    }
};

registerModuleClass(ExampleModule)
