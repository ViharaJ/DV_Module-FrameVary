#include <dv-sdk/module.hpp>

class FrameVaryModule : public dv::ModuleBase {
private:
	static int getColorHex(const std::string &hexColor) {
		auto c = std::stoi(hexColor, nullptr, 16);
		if ((c < 0) || (c > 255)) {
			c = 0;
		}
		return c;
	}

	dv::EventStreamSlicer slicer;
	cv::Mat frame;
	cv::Vec3b backgroundColor;
	cv::Vec3b positiveColor;
	cv::Vec3b negativeColor;
	int64_t lastTimestamp{0};
	float frameRate = 30;
	int sliceJob;

	void renderFrame(const dv::EventStore &store) {
		frame = backgroundColor;

		for (const auto &event : store) {
			frame.at<cv::Vec3b>(event.y(), event.x()) = event.polarity() ? positiveColor : negativeColor;
		}

		lastTimestamp = (store.isEmpty()) ? (lastTimestamp) : (store.getLowestTime());
		
		auto frameOutput = outputs.getFrameOutput("frames").frame();
		frameOutput.setTimestamp(lastTimestamp);
		frameOutput.setExposure(std::chrono::milliseconds{static_cast<int64_t>(1000.0f / frameRate)});
		log.info << frameOutput.exposure() << dv::logEnd;
		log.info << frameOutput.timestamp() << dv::logEnd;
		frameOutput.setPosition(0, 0);
		frameOutput.setSource(dv::FrameSource::VISUALIZATION);
		frameOutput.setMat(frame);
		frameOutput.commit();
	}

public:
	static void initInputs(dv::InputDefinitionList &in) {
		in.addEventInput("events");
	}

	static void initOutputs(dv::OutputDefinitionList &out) {
		out.addFrameOutput("frames");
	}

	static const char *initDescription() {
		return ("Event visualizer, where you can modify the FPS.");
	}

	static void initConfigOptions(dv::RuntimeConfig &config) {
		config.add("backgroundColor",
			dv::ConfigOption::stringOption("Background color in hex format #RRGGBB.", "1E2534", 6, 6));
		config.add("positiveColor",
			dv::ConfigOption::stringOption("Positive (ON) event color in hex format #RRGGBB.", "FFFFFF", 6, 6));
		config.add("negativeColor",
			dv::ConfigOption::stringOption("Negative (OFF) event color in hex format #RRGGBB.", "407EC8", 6, 6));
		config.add("frameRate", 
			dv::ConfigOption::intOption("Frame rate (FPS)", 30, 1, 3000));
	}

	FrameVaryModule() {
		sliceJob = slicer.doEveryTimeInterval(std::chrono::milliseconds{static_cast<int64_t>(1000.0f / frameRate)},
			std::function<void(const dv::EventStore &)>(
				std::bind(&FrameVaryModule::renderFrame, this, std::placeholders::_1)));

		frame = cv::Mat{inputs.getEventInput("events").size(), CV_8UC3};
		log.info << "Frame rate in constructor" << frameRate << dv::logEnd;

		outputs.getFrameOutput("frames").setup(inputs.getEventInput("events"));

	}

	void run() override {
		slicer.accept(inputs.getEventInput("events").events());
	}

	void configUpdate() override {
		backgroundColor(0) = static_cast<unsigned char>(getColorHex(config.getString("backgroundColor").substr(4, 2)));
		backgroundColor(1) = static_cast<unsigned char>(getColorHex(config.getString("backgroundColor").substr(2, 2)));
		backgroundColor(2) = static_cast<unsigned char>(getColorHex(config.getString("backgroundColor").substr(0, 2)));

		positiveColor(0) = static_cast<unsigned char>(getColorHex(config.getString("positiveColor").substr(4, 2)));
		positiveColor(1) = static_cast<unsigned char>(getColorHex(config.getString("positiveColor").substr(2, 2)));
		positiveColor(2) = static_cast<unsigned char>(getColorHex(config.getString("positiveColor").substr(0, 2)));

		negativeColor(0) = static_cast<unsigned char>(getColorHex(config.getString("negativeColor").substr(4, 2)));
		negativeColor(1) = static_cast<unsigned char>(getColorHex(config.getString("negativeColor").substr(2, 2)));
		negativeColor(2) = static_cast<unsigned char>(getColorHex(config.getString("negativeColor").substr(0, 2)));
		frameRate = static_cast<float>(config.getInt("frameRate"));
		int64_t interval = (1000/frameRate)*1000;

		slicer.modifyTimeInterval(sliceJob, dv::Duration{interval});
		log.info << "Frame rate in sliceJob " << frameRate << dv::logEnd;
		log.info << "Interval in sliceJob " << interval << dv::logEnd;
		
	}
};

registerModuleClass(FrameVaryModule)
