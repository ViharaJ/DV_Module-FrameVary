#ifndef DV_EXAMPLE_MODULE_HPP_
#define DV_EXAMPLE_MODULE_HPP_

#include <dv-sdk/data/event.hpp>
#include <dv-sdk/module.hpp>

class ExampleModule : public dv::ModuleBase {
private:
	int64_t numberOfPositiveEvents = 0;
	int64_t numberOfNegativeEvents = 0;

public:
	static void addInputs(std::vector<dv::InputDefinition> &in) {
		in.emplace_back("events", dv::EventPacket::identifier, false);
	}

	static const char *getDescription() {
		return (
			"This is an example module that counts events and logs the number of events to DV's logging facilities.");
	}

	static void getConfigOptions(dv::RuntimeConfig &config) {
		config.add("printInterval",
			dv::ConfigOption::intOption(
				"Interval in number of events between consecutive printing of the event number.", 10000));
	}

	void run() override;
};

registerModuleClass(ExampleModule)

#endif // DV_EXAMPLE_MODULE_HPP_
