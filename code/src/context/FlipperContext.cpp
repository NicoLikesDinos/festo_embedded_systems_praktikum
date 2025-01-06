/*
* FlipperContext.cpp
*
*  Created on: 10.12.2024
*      Author: Nico
*/

#include "FlipperContext.h"
#include "../Actors.h"
#include "../util.h"
#include "../global.h"

#include <iostream>

#define TICKS_PER_SEC 10

FlipperContext::FlipperContext(MotorContext* motorContext) : m_motorContext(motorContext), m_isPusher(false) {
	m_flipperHandlingThread = std::thread(&FlipperContext::flipperHandlingRoutine, this);
}

FlipperContext::~FlipperContext() {
	kill();
	m_flipperHandlingThread.join();
}

void FlipperContext::removeItemPusher() {
	g_actors->activateJunction();
	g_actors->update();

	m_timer.set(m_coid, g_calibrationValues.itemLength * 2 * TICKS_PER_SEC /*kalibrierung muss hierfür fertig sein*/, -1); //TODO: Anpassen auf sinnvoll niedrigen wert
	m_timerSetBeltCount = m_motorContext->getBeltCount();
}

void FlipperContext::passItemFlipper() {
	g_actors->activateJunction();
	g_actors->update();
	LOG("[FlipperContext] passItemFlipper")

	m_timer.set(m_coid, g_calibrationValues.itemLength * 2 * TICKS_PER_SEC /*kalibrierung muss hierfür fertig sein*/, -1);
	m_timerSetBeltCount = m_motorContext->getBeltCount();
}

void FlipperContext::deactivate(bool force) {
	// TODO nico
	// belt count checken und gucken ob es wirklich schließen soll
	// wenn es noch bleiben muss dann neuen timer setzen
	int traveledDistance = m_motorContext->getBeltCount() - m_timerSetBeltCount;
	int passedDistacne = g_calibrationValues.itemLength + g_calibrationValues.itemLength * 0.1f;
	LOG("[FlipperContext] traveledDistance: "<< traveledDistance << " passedDist: "<< passedDistacne)

	if (!force && traveledDistance < passedDistacne) {
		m_timer.set(m_coid, (passedDistacne - traveledDistance) * 2 * TICKS_PER_SEC, -1);
		return;
	}

	LOG("[FlipperContext] deactivate")

	g_actors->deactivateJunction();
	g_actors->update();

	m_timer.stop();
}

void FlipperContext::removeItem() {
	if (m_isPusher) {
		removeItemPusher();
	}
	else {
		deactivate();
	}
}

void FlipperContext::passItem() {
	if (m_isPusher) {
		deactivate();
	}
	else {
		passItemFlipper();
	}
}

void FlipperContext::calibrateFlipper() {
	subscribe(JUNCTION_SENSOR);
	g_actors->activateJunction();
	g_actors->update();

	Event event = {};
	while (event.type != JUNCTION_SENSOR) {
		event = listen();
	}

	g_actors->deactivateJunction();
	g_actors->update();

	event = {};
	while (event.type != JUNCTION_SENSOR) {
		event = listen();
	}

	m_isPusher = event.value != 0;

	LOG("[FlipperContext] Machine has a " << (m_isPusher ? "pusher" : "flipper"))

	unsubscribe(JUNCTION_SENSOR);

}

void FlipperContext::flipperHandlingRoutine() {
	subscribe(CALIBRATE_FLIPPER);
	subscribe(SORTER);
	subscribe(E_STOP);
	subscribe(EXT_ESTOP);
	subscribe(CONNECTION_LOST);

	while (true) {
		DispatcherClient::Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}
		if ((event.type == E_STOP) || (event.type == EXT_ESTOP) || (event.type == CONNECTION_LOST)){
			deactivate(true);
		}
		else if (event.type == CALIBRATE_FLIPPER) {
			calibrateFlipper();
		}
		else if (event.type == SORTER && event.value == 0) {
			removeItem();
			LOG("[FlipperContext] removeItem call")
		}
		else if (event.type == SORTER && event.value == 1) {
			passItem();
			LOG("[FlipperContext] passItem call")
		}
		else if (event.type == STD_TIMER_EXPIRED) {
			deactivate();
			LOG("[FlipperContext] timer expired")
		}
		else {
			std::cout << "[FlipperContext] Got disallowed message: " << event.type << std::endl;
			exit(EXIT_FAILURE);
		}
	}
}
