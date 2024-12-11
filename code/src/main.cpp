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

#include "ConnectionDaemon/ConnectionDaemonHandler.h"
#include "context/LightContext.h"

int main(int argc, char** argv) {
	Dispatcher dispatcher;
	InterruptDecoder decoder;
	decoder.initInerruptDecoder();
	decoder.runInterruptDecoder();

	g_actors = new Actors();

	LightContext lightContext(g_actors);

	ConnectionDaemonHandler connectionDeamonHandler;
}
