#include <iostream>
#include <stdint.h>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cmath>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <gtest/gtest.h>

#include "Actors.h"
#include "Sensors.h"
#include "InterruptDecoder.h"
#include "HeightSensor.h"
#include "Dispatcher.h"
#include "DispatcherClient.h"
#include "context/SensorContext.h"
#include "context/MotorContext.h"
#include "context/ButtonContext.h"
#include "context/SensorContext.h"
#include "context/FlipperContext.h"
#include "Timer.h"

#include "global.h"
#include "util.h"

#include "Calibrator.h"
#include "machineFsm/MachineFsmHandler.h"
#include "ConnectionDaemon/ConnectionDaemonHandler.h"
#include "context/LightContext.h"
#include "itemHandoverFsm/itemHandoverFestoOneFsm/ItemHandoverFestoOneFsmHandler.h"
#include "itemHandoverFsm/itemHandoverFestoTwoFsm/ItemHandoverFestoTwoFsmHandler.h"

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))

struct Section {
    int startIndex;
    int lenght;
    int height;
    int prominence;
};

void medianFilter(std::vector<int>& data, int kernelSize) {
    if (kernelSize % 2 == 0 || kernelSize <= 0) {
        printf("error kernel must be odd and positive\n");
        exit(EXIT_FAILURE);
    }

    int halfWindow = kernelSize / 2;
    std::vector<int> filteredData(data.size());

    for (size_t i = 0; i < data.size(); ++i) {
        std::vector<int> window;
        window.reserve(kernelSize);

        for (int j = -halfWindow; j <= halfWindow; ++j) {
            int idx = max(0, min(data.size() - 1, i + j));
            window.push_back(data[idx]);
        }

        std::sort(window.begin(), window.end());

        filteredData[i] = window[window.size() / 2];
    }

    data = filteredData;
}

int mean(const std::vector<int>& data, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
        printf("error mean start or end out of range\n");
        exit(EXIT_FAILURE);
	}

	int output = 0;
	int count = end - start;

	if (count < 1) {
        printf("error mean range must be at least 1\n");
        exit(EXIT_FAILURE);
	}

    for (int i = start; i < end; ++i) {
        output += data[i];
    }

	return output / count;
}

void fill(std::vector<int>& data, int value, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
		printf("error mean start or end out of range\n");
		exit(EXIT_FAILURE);
	}

	for (int i = start; i < end; ++i) {
		data[i] = value;
	}
}

std::vector<Section> findSections(std::vector<int>& data, int sectionHeightThreashold, int minSectionLenght) {
	std::vector<Section> sections;

	int startIndex = 0;
	int i = 0;
	for (; i < (int)data.size(); i++) {
		// check if a new section is starting by checking if the threshold is reached
		if (fabs(data[i] - data[startIndex]) > 75) {
			int sectionLength = i - startIndex;
			sections.push_back({startIndex, sectionLength, mean(data, startIndex, i)});
			startIndex = i;
		}
	}

	int sectionLength = i - startIndex;
	sections.push_back({startIndex, sectionLength, mean(data, startIndex, i - 1)});

	return sections;
}

void itemProfileTest() {
	std::ifstream file("Height_Log.csv");

	std::string cell;
	std::vector<int> values;

	if (!file.is_open()) {
		printf("couldn't open file\n");
		return;
	}

	while (std::getline(file, cell, ';')) {
		values.push_back(std::stoi(cell));
	}

	medianFilter(values, 61);
	std::vector<Section> sections = findSections(values, 75, 20);

	printf("sections count %d\n", sections.size());

	for (auto& section : sections) {
		if (section.lenght < 20) {
			continue;
		}

		// TODO

		printf("start: %d, length: %d, height %d, prominence: %d\n", section.startIndex, section.lenght, section.height, section.prominence);
	}

	std::ofstream fileOut("Height_Log_Filtered.csv");

	if (!fileOut.is_open()) {
		printf("couldn't open output file\n");
		return;
	}

	for (auto value : values) {
		fileOut << value << ";";
	}
}

#define USAGE "Usage %s -festo1 | -festo2\nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]

void handleMainArguments(int argc, char** argv) {
	if (argc < 2) {
		printf(USAGE);
		 exit(EXIT_FAILURE);
	}
	else if (strcmp(argv[1], "-festo1") == 0) {
		g_isFesto1 = true;
		g_isFesto2 = false;
		g_festoNumber = 1;
		system("gns -s -Q");
	}
	else if (strcmp(argv[1], "-festo2") == 0) {
		g_isFesto1 = false;
		g_isFesto2 = true;
		g_festoNumber = 2;
		system("gns -Q");
	}
	else {
		printf(USAGE);
		exit(EXIT_FAILURE);
	}
}

int main(int argc, char** argv) {
//	itemProfileTest();
//
//	printf("done\n");
//	return 0;

	handleMainArguments(argc, argv);
	{
		LOG("[Main] Hello World from FESTO_" << g_festoNumber << "!");

		Dispatcher dispatcher;
		LOG("[Main] dispatcher created");

		InterruptDecoder decoder;
		LOG("[Main] decoder created");

		g_actors = new Actors();
		LOG("[Main] Actors created");

		FlipperContext flipperContext;
		LOG("[Main] flipperContext created");

		// testing flipper. this will be in calibration //
		DispatcherClient client;
		client.sendEvent(CALIBRATE_FLIPPER, 0);
		// flipper test done //

		ButtonContext buttonContext;
		LOG("[Main] buttonContext created");

		LightContext lightContext(g_actors);
		LOG("[Main] lightContext created");

		// todo initialize the sensor cotexts
		SensorContextReferences sensorContextReferences;
		LOG("[Main] sensorContextReferences created");

		MachineFsmHandler machineFsmHandler(sensorContextReferences);
		LOG("[Main] machineFsmHandler created");

		MotorContext motorContext;
		LOG("[Main] motorContext created");

		//Calibrator calibrator(& motorContext);
		//LOG("[Main] calibrator created");

		//ConnectionDaemonHandler connectionDeamonHandler;
		//LOG("[Main] connectionDeamonHandler created");

		ItemHandoverFestoOneFsmHandler *itemHandoverFestoOneFsmHandler = nullptr;
		ItemHandoverFestoTwoFsmHandler *itemHandoverFestoTwoFsmHandler = nullptr;

		if (g_festoNumber == 1){
			itemHandoverFestoOneFsmHandler = new ItemHandoverFestoOneFsmHandler();
			LOG("[Main] itemHandoverFestoOneFsmHandler created");
		} else if (g_festoNumber == 2){
			itemHandoverFestoTwoFsmHandler = new ItemHandoverFestoTwoFsmHandler(& motorContext);
			LOG("[Main] itemHandoverFestoTwoFsmHandler created");
		}
		client.sendEvent(END_BELT_MSG, ItemPayload(0, ItemPayload::ITEM_TYPE_FLAT, 0));

		while (true) sleep(1);
	}
	LOG("[Main] end");
}
