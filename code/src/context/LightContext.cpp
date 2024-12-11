/*
 *  LightContext.cpp
 *
 *  Created on: 06.12.2024
 *  Author: Paul
 */

#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <iostream>

#include "../Events.h"
#include "LightContext.h"

#define MILLISECONDS_500 500
#define MILLISECONDS_1000 1000
#define RED 0
#define YELLOW 1
#define GREEN 2
#define TURN_OFF 0
#define TURN_ON 1
#define MILLI_TO_MICROSECONDS(x) (x*1000)

LightContext::LightContext(Actors *actors)
    :   m_runningEventHandlingRoutine(true), 
        m_runningLightHandlingRoutine(false),
        m_actors(actors),
        m_setLight{
            &LightContext::lampsShowEstop,
            &LightContext::setLampsCheckSensorsClr,
            &LightContext::setLampsWaitingEstopReset,
            &LightContext::setLampsEstopCleared, 
            &LightContext::lampsShowWaitingFirstReset,
            &LightContext::lampsShowSolvedNoReset,
            &LightContext::lampsShowWaitingErrorSolved,
            &LightContext::lampsShowWaitingResetContinue,
            &LightContext::lampsShowErrorClr,
            &LightContext::lampsShowConnectionLost,
            &LightContext::lampsShowCalibrationError,
            &LightContext::lampsShowSlideFull
        } 
{
	m_eventHandlingThread = std::thread(&LightContext::eventHandlingRoutine, this);
}

LightContext::~LightContext() {
	unsubscribe(SET_LIGHT);
	m_runningEventHandlingRoutine = false;
	kill();
	m_eventHandlingThread.join();
}

void LightContext::eventHandlingRoutine() {
	subscribe(SET_LIGHT);
	while (m_runningEventHandlingRoutine) {
		DispatcherClient::Event event = listen();

        if (m_runningLightHandlingRoutine){
            m_runningLightHandlingRoutine = false;
            m_lightHandlingThread.join();
        }
		if (event.type == KILL_THREAD) {
			return;
		}
		if (LightSetting::START < event.type && event.type < LightSetting::END) {
			m_lightHandlingThread = std::thread(m_setLight[event.type], this);
            m_runningLightHandlingRoutine = true;
		}else {
            perror("LightContext: Invalid light setting");
        }
	}
}

void LightContext::turnOffAllLights(){
    m_actors->lightGreenOff();
    m_actors->lightYellowOff();
    m_actors->lightRedOff();

    m_actors->lampQ1Off();
    m_actors->lampQ2Off();
    //m_actors->lampResetOff;       NOT USED
    //m_actors->lampStartOff;       NOT USED
}

void LightContext::blinkSingleLamp(int light_color, int frequency){
	int next_action = TURN_OFF;
	auto start = std::chrono::steady_clock::now();
	while (m_runningLightHandlingRoutine){
		auto now = std::chrono::steady_clock::now();
		auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
		if (diff > MILLISECONDS_1000){
			if (next_action == TURN_OFF){
				switch (light_color) {
				case GREEN:
					m_actors->lightGreenOff();
					break;
				case YELLOW:
					m_actors->lightYellowOff();
					break;
				case RED:
					m_actors->lightRedOff();
					break;
				default:
					break;
				}
				next_action = TURN_ON;
			}else if (next_action == TURN_ON){
				switch (light_color) {
				case GREEN:
					m_actors->lightGreenOn();
					break;
				case YELLOW:
					m_actors->lightYellowOn();
					break;
				case RED:
					m_actors->lightRedOn();
					break;
				default:
					break;
				}
				next_action = TURN_OFF;
			}
			start = now;
		}
		usleep(MILLI_TO_MICROSECONDS(100));
	}
}

void LightContext::blinkTwoLampsAlternating(int light_color_1, int light_color_2, int frequency){
	int next_action = TURN_OFF;
	auto start = std::chrono::steady_clock::now();
	while (m_runningLightHandlingRoutine){
		auto now = std::chrono::steady_clock::now();
		auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
		if (diff > MILLISECONDS_1000){
			if (next_action == TURN_OFF){
				switch (1) {
				case GREEN:
					m_actors->lightGreenOff();
					break;
				case YELLOW:
					m_actors->lightYellowOff();
					break;
				case RED:
					m_actors->lightRedOff();
					break;
				default:
					break;
				}
				next_action = TURN_ON;
			}else if (next_action == TURN_ON){
				switch (1) {
				case GREEN:
					m_actors->lightGreenOn();
					break;
				case YELLOW:
					m_actors->lightYellowOn();
					break;
				case RED:
					m_actors->lightRedOn();
					break;
				default:
					break;
				}
				next_action = TURN_OFF;
			}
			start = now;
		}
		usleep(MILLI_TO_MICROSECONDS(100));
	}
}

void LightContext::lampsShowEstop() {
    turnOffAllLights();

    auto start = std::chrono::steady_clock::now();
    m_actors->lightRedOn();
}

void LightContext::setLampsCheckSensorsClr() {
    turnOffAllLights();

    m_actors->lightRedOn();
}

void LightContext::setLampsWaitingEstopReset() {
    turnOffAllLights();

    m_actors->lightRedOn();
    m_actors->lampQ1On();
}

void LightContext::setLampsEstopCleared() {
    turnOffAllLights();

    m_actors->lightGreenOn();
}

void LightContext::lampsShowWaitingFirstReset() {
    turnOffAllLights();

    m_actors->lampQ2On();
    blinkSingleLamp(RED, MILLISECONDS_1000);
}

void LightContext::lampsShowSolvedNoReset() {
    turnOffAllLights();

    blinkSingleLamp(RED, MILLISECONDS_500);
}

void LightContext::lampsShowWaitingErrorSolved() {
    turnOffAllLights();

    m_actors->lightRedOn();
}

void LightContext::lampsShowWaitingResetContinue() {
    turnOffAllLights();

    m_actors->lightRedOn();
    m_actors->lampQ1On();
}

void LightContext::lampsShowErrorClr() {
    turnOffAllLights();

    m_actors->lightGreenOn();
}

void LightContext::lampsShowConnectionLost() {
    turnOffAllLights();

    //alternateRedYellow2hz
}

void LightContext::lampsShowCalibrationError() {
    turnOffAllLights();

    //not yet decided
}

void LightContext::lampsShowSlideFull() {
	turnOffAllLights();

	m_actors->lightGreenOn();
	blinkSingleLamp(YELLOW, MILLISECONDS_1000);
}

