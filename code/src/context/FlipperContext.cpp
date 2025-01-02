/*
 * FlipperContext.cpp
 *
 *  Created on: 10.12.2024
 *      Author: Nico
 */

#include "FlipperContext.h"
#include "../Actors.h"
#include "../util.h"

#include <iostream>

FlipperContext::FlipperContext() : m_isPusher(false) {
	m_flipperHandlingThread = std::thread(&FlipperContext::flipperHandlingRoutine, this);
}

FlipperContext::~FlipperContext() {
	kill();
	m_flipperHandlingThread.join();
}

void FlipperContext::removeItemPusher() {
	g_actors->activateJunction();
	g_actors->update();

	//m_timer.set(m_coid, ITEM_LENGTH * TICKS_PER_SEC /*kalibrierung muss hierfür fertig sein*/, -1);
}

void FlipperContext::passItemFlipper() {
	g_actors->activateJunction();
	g_actors->update();

	//m_timer.set(m_coid, ITEM_LENGTH * 2 * TICKS_PER_SEC /*kalibrierung muss hierfür fertig sein*/, -1);
}

void FlipperContext::deactivate() {
	// TODO nico
	// belt count checken und gucken ob es wirklich schließen soll
	// wenn es noch bleiben muss dann neuen timer setzen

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

	m_isPusher = event.value == 0;

	LOG("[FlipperContext] Machine has a " << (m_isPusher ? "pusher" : "flipper"))

	unsubscribe(JUNCTION_SENSOR);

	g_actors->deactivateJunction();
	g_actors->update();

}

void FlipperContext::flipperHandlingRoutine() {
	subscribe(CALIBRATE_FLIPPER);
	subscribe(SORTER);

	while (true) {
		DispatcherClient::Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}

		if (event.type == CALIBRATE_FLIPPER) {
			calibrateFlipper();
		}
		else if (event.type == SORTER && event.value == 0) {
			removeItem();
		}
		else if (event.type == SORTER && event.value == 1) {
			passItem();
		}
		else if (event.type == STD_TIMER_EXPIRED) {
			deactivate();
		}
		else {
			std::cout << "[FlipperContext] Got disallowed message: " << event.type << std::endl;
			exit(EXIT_FAILURE);
		}
	}
}
