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
#include "context/SensorContext.h"
#include "Item.h"
#include "Timer.h"

#include "global.h"
#include "util.h"

#include "machineFsm/MachineFsmHandler.h"
#include "ConnectionDaemon/ConnectionDaemonHandler.h"
#include "context/LightContext.h"

void handleMainArguments(int argc, char** argv) {
	if (argc < 2) {
		printf("Usage %s -festo1 | -festo2\nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]);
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
		printf("Usage %s -festo1 | -festo2 \nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]);
		exit(EXIT_FAILURE);
	}
}

int main(int argc, char** argv) {
	/*
	handleMainArguments(argc, argv);

	LOG("[Main] Hello World from FESTO_" << festoNumber << "!");

	Dispatcher dispatcher;
	InterruptDecoder decoder;
	decoder.initInerruptDecoder();
	decoder.runInterruptDecoder();

	g_actors = new Actors();

	LightContext lightContext(g_actors);

	SensorContextReferences sensorContextReferences;

	MachineFsmHandler machineFsmHandler(sensorContextReferences);
	ConnectionDaemonHandler connectionDeamonHandler;
	*/
}
