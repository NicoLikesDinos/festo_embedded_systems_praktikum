#include <iostream>
#include <stdint.h>
#include <chrono>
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

		Calibrator calibrator(& motorContext);
		LOG("[Main] calibrator created");

		ConnectionDaemonHandler connectionDeamonHandler;
		LOG("[Main] connectionDeamonHandler created");

		while (true) sleep(1);
	}
	LOG("[Main] end");
}
