/*
 * MotorContext.c
 *
 *  Created on: 24.11.2024
 *      Author: Paul und Nico
 */

#include "../Actors.h"
#include "../Events.h"
#include "MotorContext.h"

#include <iostream>
#include <chrono>

#define OWN_REQUEST 0xAFFE //for E-STOP / Connection Lost

MotorContext::MotorContext() : m_speed(STOP), m_speedFast(0), m_speedSlow(0), m_distance(0), m_running(true) {
	m_motorHandlingThread = std::thread(&MotorContext::motorHandlingRoutine, this);
	m_motorTickThread = std::thread(&MotorContext::motorTickRoutine, this);
}

MotorContext::~MotorContext() {
	unsubscribe(REQUEST_BELT_SPEED);
	m_running = false;
	kill();
	m_motorHandlingThread.join();
	m_motorTickThread.join();
}

void MotorContext::setSpeedFast(uint32_t speedFast) {
	m_speedFast = speedFast;
}

void MotorContext::setSpeedSlow(uint32_t speedSlow) {
	m_speedSlow = speedSlow;
}

void MotorContext::unregisterItem(uint16_t itemId) {
	// für jede geschwindigkeit
	for (auto& speedList : m_requests) {
		// liste der items rückwärts loopen
	    for (int i = speedList.size(); --i >= 0; ) {
	    	// und die itemId entfernen
	        if (speedList[i] == itemId) {
	        	speedList.erase(speedList.begin()+i);
	        	return;
	        }
	    }
	}
}

void MotorContext::registerItem(const BeltSpeedMessage& message) {
	unregisterItem(message.itemId);
	if (message.speed >= STOP && message.speed <= FAST) {
		m_requests[message.speed].push_back(message.itemId);
	}
}

void MotorContext::setMotorSpeed() {
	if (!m_requests[STOP].empty()) {
		m_speed = STOP;
		g_actors->driveStop();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeed::STOP);
	}
	else if (!m_requests[SLOW].empty()) {
		m_speed = SLOW;
		g_actors->driveForwardSlow();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeed::SLOW);
	}
	else if (!m_requests[FAST].empty()) {
		m_speed = FAST;
		g_actors->driveForward();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeed::FAST);
	}
	else {
		m_speed = BeltSpeed::STOP;
		g_actors->driveStop();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeed::STOP);
	}
}

void MotorContext::motorHandlingRoutine() {
	subscribe(REQUEST_BELT_SPEED);
	subscribe(E_STOP);
	subscribe(EXT_ESTOP);
	subscribe(CONNECTION_LOST);
	subscribe(RESET_MACHINE);
	subscribe(E_STOP_CLR);
	while (m_running) {
		DispatcherClient::Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}

		if ((event.type == E_STOP) | (event.type == EXT_ESTOP) | (event.type == CONNECTION_LOST)){
			estopConLost();
		}
		if(event.type == E_STOP_CLR){
			m_requests[STOP].clear();
		}

		if (event.type == REQUEST_BELT_SPEED) {
			BeltSpeedMessage* message = (BeltSpeedMessage*)&event.value;
			if (message->speed == UNREGISTER) {
				unregisterItem(message->itemId);
			}
			else {
				registerItem(*message);
			}
			setMotorSpeed();
		}
	}
}

void MotorContext::motorTickRoutine() {
	auto startTime = std::chrono::system_clock::now();
	while (m_running) {
		usleep(1000*10);
		auto stopTime = std::chrono::system_clock::now();
		auto periode = std::chrono::duration_cast<std::chrono::milliseconds>(stopTime - startTime).count();
		startTime = stopTime;

		switch (m_speed) {
		case SLOW:
			m_distance += m_speedSlow * periode;
			break;
		case FAST:
			m_distance += m_speedFast * periode;
			break;
		default:
			break;
		}
	}
}

void MotorContext::estopConLost(){
	g_actors->driveStop();
	sendEvent(MOTOR_SPEED_CHANGE, BeltSpeed::STOP);

	m_requests[FAST].clear();
	m_requests[SLOW].clear();
	m_requests[STOP].clear();
	m_requests[STOP].push_back(OWN_REQUEST);
}

uint32_t MotorContext::getBeltCount(){
	return m_distance;
}

uint32_t MotorContext::getSpeedFast() {
	return m_speedFast;
}
