/*
 * MotorContext.c
 *
 *  Created on: 24.11.2024
 *      Author: Paul und Nico
 */

#include "../Actors.h"
#include "../Events.h"
#include "../global.h"
#include "MotorContext.h"
#include "../Timer.h"

#include <iostream>
#include <chrono>
#include <cmath>

#define TICK_INTERVAL_MS 10
#define TICK_PER_SEC 1000 / TICK_INTERVAL
#define REPEATING_TIMER_TIME_MS 2

//#define OWN_REQUEST 0xAFFE //for E-STOP / Connection Lost

MotorContext::MotorContext() : m_speed(BeltSpeedMessage::STOP), m_speedFastInt(0), m_speedFastFraction(0.0f), m_speedSlow(0), m_distance(0), m_fractionDistance(0.0f), m_running(true) {
	m_motorHandlingThread = std::thread(&MotorContext::motorHandlingRoutine, this);
	//m_motorTickThread = std::thread(&MotorContext::motorTickRoutine, this);
}

MotorContext::~MotorContext() {
	unsubscribe(REQUEST_BELT_SPEED);
	m_running = false;
	kill();
	m_motorHandlingThread.join();
	m_motorTickThread.join();
}

uint32_t MotorContext::beltCountToMSEstimate(uint32_t beltCount) {
	//int currentSpeed = getCurrentSpeed();
	//LOG("[MotorContext::beltCountToMSEstimate] Beltcount: " << beltCount << " getCurrentSpeed: " << currentSpeed << " REPEATING_TIMER_TIME_MS" << REPEATING_TIMER_TIME_MS)
//	LOG("[MotorContext::beltCountToMSEstimate] Beltcount: " << beltCount << " factor: " << g_calibrationValues.factor << " REPEATING_TIMER_TIME_MS" << REPEATING_TIMER_TIME_MS)
	uint32_t calculatedTime = static_cast<uint32_t>((((float) beltCount / g_calibrationValues.factor) * REPEATING_TIMER_TIME_MS));
	if(calculatedTime < 3){
		calculatedTime = 3;
	}
	return calculatedTime;

	/*if(currentSpeed == 0){
		return static_cast<uint32_t>((((float) beltCount / g_calibrationValues.factor) * REPEATING_TIMER_TIME_MS));
	} else {
		return static_cast<uint32_t>((((float) beltCount / currentSpeed) * REPEATING_TIMER_TIME_MS));
	}*/

}

void MotorContext::setSpeedFast(float speedFast) {
	m_speedFastInt = static_cast<int>(speedFast);
	m_speedFastFraction = fmod(speedFast, 1.0);
}

void MotorContext::setSpeedSlow(uint32_t speedSlow) {
	m_speedSlow = speedSlow;
}

uint32_t MotorContext::getBeltCount(){
	return m_distance;
}

uint32_t MotorContext::getSpeedFast() {
	return m_speedFastInt;
}

float MotorContext::getCurrentSpeed() {
	if (m_speed == BeltSpeedMessage::FAST) {
		LOG("m_speedFastFraction: " << m_speedFastFraction)
		LOG("m_speedFastInt: "<< m_speedFastInt)
		return m_speedFastFraction + m_speedFastInt;
	}

	if (m_speed == BeltSpeedMessage::SLOW) {
		LOG("m_speedSlow: "<< m_speedSlow)
		return m_speedSlow;
	}

	return 0;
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
    LOG("[MotorContext]::registerItem ItemID:" << message.itemId)
	unregisterItem(message.itemId);
	if (message.speed >= BeltSpeedMessage::STOP && message.speed <= BeltSpeedMessage::FAST) {
		m_requests[message.speed].push_back(message.itemId);
	}
}

void MotorContext::setMotorSpeed() {


	if (!m_requests[BeltSpeedMessage::STOP].empty()) {
		m_speed = BeltSpeedMessage::STOP;
		g_actors->driveStop();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeedMessage::STOP);
		LOG("[MotorContext]::setMotorSpeed STOP")
	}
	else if (!m_requests[BeltSpeedMessage::SLOW].empty()) {
		m_speed = BeltSpeedMessage::SLOW;
		g_actors->driveForwardSlow();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeedMessage::SLOW);
		LOG("[MotorContext]::setMotorSpeed SLOW")
	}
	else if (!m_requests[BeltSpeedMessage::FAST].empty()) {

		LOG("FAST")
		m_speed = BeltSpeedMessage::FAST;
		g_actors->driveForward();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeedMessage::FAST);
		LOG("[MotorContext]::setMotorSpeed FAST m_requests[FAST][0]: " << m_requests[BeltSpeedMessage::FAST][0])
	}
	else {
		m_speed = BeltSpeedMessage::STOP;
		g_actors->driveStop();
		sendEvent(MOTOR_SPEED_CHANGE, BeltSpeedMessage::STOP);
		LOG("[MotorContext]::setMotorSpeed STOP")
	}
}

void MotorContext::motorHandlingRoutine() {
	subscribe(REQUEST_BELT_SPEED);
	subscribe(E_STOP);
	subscribe(EXT_ESTOP);
	subscribe(CONNECTION_LOST);
	subscribe(RESET_MACHINE);
	subscribe(E_STOP_CLR);
	subscribe(PAUSE);
	subscribe(RUNNING);
	subscribe(CALIBRATION);

	// subscribe to all errors
	for(int i = ERROR_EVENT_START + 1; i < ERROR_EVENT_END; i++) {
		subscribe(i);
	}
	Timer timer;
	timer.set(DispatcherClient::m_coid, REPEATING_TIMER_TIME_MS, REPEATING_TIMER_TIME_MS, STD_TIMER_EXPIRED, 0);
	while (m_running) {
		DispatcherClient::Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}

		if (event.type == E_STOP || event.type == EXT_ESTOP || event.type == CONNECTION_LOST){
			estopConLost();
			continue;
		}

		if(event.type == PAUSE){
			BeltSpeedMessage speedMessage = { g_motorContextId, BeltSpeedMessage::STOP };
			registerItem(speedMessage);
			setMotorSpeed();
			continue;
		}

		if(event.type == RUNNING){
			unregisterItem(g_motorContextId);
			setMotorSpeed();
			continue;
		}

		if(event.type == E_STOP_CLR || event.type == RESET_MACHINE) {
			m_requests[BeltSpeedMessage::FAST].clear();
			m_requests[BeltSpeedMessage::SLOW].clear();
			m_requests[BeltSpeedMessage::STOP].clear();
			continue;
		}

		if (ERROR_EVENT_START < event.type && event.type < ERROR_EVENT_END) {
			LOG("[MotorContext] ErrorEvent: "<< event.type)
			if (event.type == ERROR_CLR) {
				unregisterItem(g_motorContextId);
			}
			else {
				BeltSpeedMessage speedMessage = { g_motorContextId, BeltSpeedMessage::STOP };
				registerItem(speedMessage);
			}
			setMotorSpeed();
			continue;
		}

		if (event.type == STD_TIMER_EXPIRED){
			increaseBeltcount();
		}

		if (event.type == REQUEST_BELT_SPEED) {
			BeltSpeedMessage* message = (BeltSpeedMessage*)&event.value;
			LOG("[MotorContext] got speed Request: " << message->speed << " from: " << message->itemId)
			if (message->speed == BeltSpeedMessage::UNREGISTER) {
				unregisterItem(message->itemId);
			}
			else {
				registerItem(*message);
			}
			setMotorSpeed();
		}

		if(event.type == CALIBRATION){
			if(event.value == 1){
				unregisterItem(g_motorContextId);
				setMotorSpeed();
				continue;
			}else{
				BeltSpeedMessage speedMessage = { g_motorContextId, BeltSpeedMessage::STOP };
				registerItem(speedMessage);
				setMotorSpeed();
			}
		}
	}
}

void MotorContext::motorTickRoutine() {
	auto startTime = std::chrono::system_clock::now();
	while (m_running) {
		usleep(1000*TICK_INTERVAL_MS);
		auto stopTime = std::chrono::system_clock::now();
		//auto periode = std::chrono::duration_cast<std::chrono::milliseconds>(stopTime - startTime).count();
		startTime = stopTime;
		increaseBeltcount();
		/*
		switch (m_speed) {
		case BeltSpeedMessage::SLOW:
			m_distance += m_speedSlow; // * periode;
			//LOG("MotorContext::motorTickRoutine distance: " << m_distance)

			break;
		case BeltSpeedMessage::FAST:
			m_distance += m_speedFast;// * periode;
			//LOG("MotorContext::motorTickRoutine distance: " << m_distance)
			break;
		default:
			break;
		}
		*/
	}
}

void MotorContext::estopConLost(){
	g_actors->driveStop();
	sendEvent(MOTOR_SPEED_CHANGE, BeltSpeedMessage::STOP);

	m_requests[BeltSpeedMessage::FAST].clear();
	m_requests[BeltSpeedMessage::SLOW].clear();
	m_requests[BeltSpeedMessage::STOP].clear();
	m_requests[BeltSpeedMessage::STOP].push_back(g_motorContextId);
}

void MotorContext::increaseBeltcount(){
	switch (m_speed) {
	case BeltSpeedMessage::SLOW:
		m_distance += m_speedSlow; //* periode;
		break;
	case BeltSpeedMessage::FAST:
		//increase Beltcout just by int values and keep internal the fractions
		{
			m_distance += m_speedFastInt;// * periode;
			m_fractionDistance += m_speedFastFraction;
			if(m_fractionDistance >= 1.0){
				m_distance += 1;
				m_fractionDistance -= 1;
			}
		}
		break;
	default:
		break;
	}
}
