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
#include "../util.h"

#define MILLISECONDS_500 500
#define MILLISECONDS_1000 1000
#define MILLISECONDS_2000 2000
#define MILLI_TO_MICROSECONDS(x) (x*1000)

LightContext::LightContext(Actors *actors)
    :   m_currentLightSetting(START),
		m_runningEventHandlingRoutine(true),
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
            &LightContext::lampsShowSlideFull,
			&LightContext::lampsShowRunning,
            &LightContext::lampsShowCalibrationRunning,
            &LightContext::lampsShowCalibrationSyncing,
            &LightContext::lampsShowIdle,
            &LightContext::lampsShowStop,
            &LightContext::lampsShowNewItem,
            &LightContext::lampsShowWaitNewItem,
            &LightContext::lampsShowWaitingExternalReset,
        },
        m_showNewItem(false),
		m_errorPresent(false),
		m_idle(false)
{
	turnOffAllLights();
	m_eventHandlingThread = std::thread(&LightContext::eventHandlingRoutine, this);
}

LightContext::~LightContext() {
	kill();
	unsubscribe(SET_LIGHT);

	m_runningLightHandlingRoutine = false;
	if (m_lightHandlingThread.joinable()) {
        m_lightHandlingThread.join();
    }

	//unsubscribe(KILL_THREAD);
	m_runningEventHandlingRoutine = false;
	if (m_eventHandlingThread.joinable()) {
        m_eventHandlingThread.join();
    }
}

void LightContext::eventHandlingRoutine() {
	subscribe(SET_LIGHT);
	//subscribe(KILL_THREAD);
	while (m_runningEventHandlingRoutine) {
		Event event = listen();

		/*
        if (m_runningLightHandlingRoutine) {
            m_runningLightHandlingRoutine = false;
            m_lightHandlingThread.join();
        }
        */

		if (event.type == KILL_THREAD) {
			m_runningEventHandlingRoutine = false;
			return;
		}

		if (event.value == LightSetting::LIGHT_NEW_ITEM || event.value == LightSetting::LIGHT_WAIT_NEW_ITEM){
			(this->*m_setLight[event.value])();
			continue;
		}else if (LightSetting::START < event.value && event.value < LightSetting::END) {
			/*
            if (m_currentLightSetting != event.value) {
				m_currentLightSetting = event.value;
				if (m_lightHandlingThread.joinable()) {
					m_lightHandlingThread.join();
				}
				m_lightHandlingThread = std::thread(m_setLight[event.value], this);
                m_runningLightHandlingRoutine = true;
			}
            */
			if (m_runningLightHandlingRoutine || m_lightHandlingThread.joinable()) {
				m_runningLightHandlingRoutine = false;
				m_lightHandlingThread.join();
			}

			/*
            if (m_lightHandlingThread.joinable()) {
            	 m_runningLightHandlingRoutine = false;
            	 m_lightHandlingThread.join();
			}
			*/
            m_runningLightHandlingRoutine = true;
            m_lightHandlingThread = std::thread(m_setLight[event.value], this);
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
    m_actors->lampResetOff();
    m_actors->lampStartOff();
}

void LightContext::toggleLamp(LightColor color, Action action) {
	auto toggle = (action == Action::TURN_ON);
    switch (color) {
        case LightColor::GREEN:
			toggle ? m_actors->lightGreenOn() : m_actors->lightGreenOff();
			break;
        case LightColor::YELLOW:
			toggle ? m_actors->lightYellowOn() : m_actors->lightYellowOff();
			break;
        case LightColor::RED:
			toggle ? m_actors->lightRedOn() : m_actors->lightRedOff();
			break;
        default:
			break;
    }
}

void LightContext::blinkLamp(LightColor color, int frequency) {
    toggleLamp(color, TURN_ON);
    Action next_action = Action::TURN_OFF;
    auto start = std::chrono::steady_clock::now();

    while (m_runningLightHandlingRoutine) {
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();

        if (diff > frequency) {
            toggleLamp(color, next_action);
            next_action = (next_action == Action::TURN_OFF) ? Action::TURN_ON : Action::TURN_OFF;
            start = now;
        }
        usleep(MILLI_TO_MICROSECONDS(100));
    }
}

void LightContext::blinkTwoLamps(LightColor color_1, LightColor color_2, int frequency) {
	toggleLamp(color_1, TURN_ON);
	toggleLamp(color_2, TURN_ON);
    Action next_action = Action::TURN_OFF;
    auto start = std::chrono::steady_clock::now();

    while (m_runningLightHandlingRoutine) {
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();

        if (diff > frequency) {
            toggleLamp(color_1, next_action);
            toggleLamp(color_2, next_action);
            next_action = (next_action == Action::TURN_OFF) ? Action::TURN_ON : Action::TURN_OFF;
            start = now;
        }
        usleep(MILLI_TO_MICROSECONDS(100));
    }
}

void LightContext::blinkThreeLamps(LightColor color_1, LightColor color_2, LightColor color_3, int frequency) {
	toggleLamp(color_1, TURN_ON);
	toggleLamp(color_2, TURN_ON);
	toggleLamp(color_3, TURN_ON);
    Action next_action = Action::TURN_OFF;
    auto start = std::chrono::steady_clock::now();

    while (m_runningLightHandlingRoutine) {
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();

        if (diff > frequency) {
            toggleLamp(color_1, next_action);
            toggleLamp(color_2, next_action);
            toggleLamp(color_3, next_action);
            next_action = (next_action == Action::TURN_OFF) ? Action::TURN_ON : Action::TURN_OFF;
            start = now;
        }
        usleep(MILLI_TO_MICROSECONDS(100));
    }
}

void LightContext::blinkTwoLampsAlternating(LightColor color_1, LightColor color_2, int frequency){
    bool toggle = false;
    auto start = std::chrono::steady_clock::now();

    while (m_runningLightHandlingRoutine) {
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();

        if (diff > frequency) {
            toggleLamp(color_1, toggle ? Action::TURN_OFF : Action::TURN_ON);
            toggleLamp(color_2, toggle ? Action::TURN_ON : Action::TURN_OFF);
            toggle = !toggle;
            start = now;
        }
        usleep(MILLI_TO_MICROSECONDS(100));
    }
}

void LightContext::runFlashSequence(LightColor color, FlashSequence seq) {
    auto start = std::chrono::steady_clock::now();

    while (m_runningLightHandlingRoutine) {
        auto now = std::chrono::steady_clock::now();
        auto elapsed_time = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();

        /*
        if (elapsed_time < seq.SHORT_ON) {
            toggleLamp(color, Action::TURN_ON);
        } else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF) {
            toggleLamp(color, Action::TURN_OFF);
        } else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF + seq.SHORT_ON) {
            toggleLamp(color, Action::TURN_ON);
        } else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF + seq.SHORT_ON + seq.LONG_OFF) {
            toggleLamp(color, Action::TURN_OFF);
        }  else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF + seq.SHORT_ON + seq.LONG_OFF + seq.LONG_ON) {
            toggleLamp(color, Action::TURN_ON);
        } else {
            start = now;
        }
        */

        if (elapsed_time < seq.SHORT_ON) {
			toggleLamp(color, Action::TURN_ON);
		} else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF) {
			toggleLamp(color, Action::TURN_OFF);
		} else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF + seq.LONG_ON) {
			toggleLamp(color, Action::TURN_ON);
		} else if (elapsed_time < seq.SHORT_ON + seq.SHORT_OFF + seq.LONG_ON + seq.LONG_OFF) {
			toggleLamp(color, Action::TURN_OFF);
		} else {
			start = now;
		}
        usleep(MILLI_TO_MICROSECONDS(50));
    }
}


void LightContext::lampsShowEstop() {
//	LOG("[LightContext] lampsShowEstop")
    turnOffAllLights();
	m_errorPresent = true;
	m_showNewItem = false;

	FlashSequence seq = {200, 200, 500, 500};
	runFlashSequence(LightColor::RED, seq);
}

void LightContext::setLampsCheckSensorsClr() {
//	LOG("[LightContext] setLampsCheckSensorsClr")
    turnOffAllLights();

    m_actors->lightRedOn();
}

void LightContext::setLampsWaitingEstopReset() {
//	LOG("[LightContext] setLampsWaitingEstopReset")
    turnOffAllLights();
    m_errorPresent = true;

    m_actors->lightRedOn();
    m_actors->lampQ1On();
}

void LightContext::setLampsEstopCleared() {
//	LOG("[LightContext] setLampsEstopCleared")
    turnOffAllLights();
	m_errorPresent = false;
	m_showNewItem = false;
    m_actors->lightGreenOn();
}

void LightContext::lampsShowWaitingFirstReset() {
//	LOG("[LightContext] lampsShowWaitingFirstReset")
    turnOffAllLights();
    m_errorPresent = true;

    m_actors->lampQ2On();
    blinkLamp(LightColor::RED, MILLISECONDS_1000);
}

void LightContext::lampsShowSolvedNoReset() {
//	LOG("[LightContext] lampsShowSolvedNoReset")
    turnOffAllLights();
    m_errorPresent = true;

    m_actors->lampQ1On();   
    blinkLamp(LightColor::RED, MILLISECONDS_2000);
}

void LightContext::lampsShowWaitingErrorSolved() {
//	LOG("[LightContext] lampsShowWaitingErrorSolved")
    turnOffAllLights();
    m_errorPresent = true;

    //m_actors->lampQ1On();
    m_actors->lightRedOn();
}

void LightContext::lampsShowWaitingResetContinue() {
//	LOG("[LightContext] lampsShowWaitingResetContinue")
    turnOffAllLights();
    m_errorPresent = true;

    m_actors->lightRedOn();
    m_actors->lampQ1On();
}

void LightContext::lampsShowErrorClr() {
//	LOG("[LightContext] lampsShowErrorClr")
    turnOffAllLights();
	m_errorPresent = false;
    m_actors->lightGreenOn();
    toggleShowNewItem();
}

void LightContext::lampsShowConnectionLost() {
//	LOG("[LightContext] lampsShowConnectionLost")
    turnOffAllLights();
	m_showNewItem = false;
	m_errorPresent = true;

    blinkTwoLampsAlternating(LightColor::RED, LightColor::YELLOW, MILLISECONDS_500);
}

void LightContext::lampsShowCalibrationError() {
//	LOG("[LightContext] lampsShowCalibrationError")
    turnOffAllLights();

    blinkTwoLampsAlternating(LightColor::RED, LightColor::GREEN, MILLISECONDS_500);
}

void LightContext::lampsShowSlideFull() {
//	LOG("[LightContext] lampsShowSlideFull")
	turnOffAllLights();

	m_actors->lightGreenOn();
    toggleShowNewItem();
	blinkLamp(LightColor::YELLOW, MILLISECONDS_1000);
}


void LightContext::lampsShowRunning() {
//	LOG("[LightContext] lampsShowRunning")
    turnOffAllLights();
	m_errorPresent = false;
	m_idle = false;

    m_actors->lightGreenOn();
    toggleShowNewItem();
}

void LightContext::lampsShowCalibrationRunning(){
//	LOG("[LightContext] lampsShowCalibrationRunning")
	turnOffAllLights();

	blinkLamp(LightColor::GREEN, MILLISECONDS_1000);
}

void LightContext::lampsShowCalibrationSyncing() {
//	LOG("[LightContext] lampsShowCalibrationSyncing")
	turnOffAllLights();

    blinkTwoLamps(LightColor::RED, LightColor::YELLOW, MILLISECONDS_500);
}

void LightContext::lampsShowIdle(){
//	LOG("[LightContext] lampsShowIdle")
	turnOffAllLights();
	//m_showNewItem = true;
	m_errorPresent = false;
	m_idle = true;

	m_actors->lightGreenOn();
    m_actors->lightYellowOn();
    m_actors->lightRedOn();
}

void LightContext::lampsShowStop() {
//	LOG("[LightContext] lampsShowStop")
	turnOffAllLights();

	m_actors->lightGreenOn();
    m_actors->lightRedOn();
}

void LightContext::lampsShowWaitingExternalReset() {
//	LOG("[LightContext] lampsShowStop")
	turnOffAllLights();

	blinkThreeLamps(LightColor::RED, LightColor::YELLOW, LightColor::GREEN, MILLISECONDS_500);
}

void LightContext::lampsShowNewItem(){
//    LOG("[LightContext] lampsShowNewItem")
	m_showNewItem = true;
    if (m_errorPresent || m_idle) return;
    m_actors->lampStartOn();

}

void LightContext::lampsShowWaitNewItem(){
//    LOG("[LightContext] lampsShowWaitNewItem")
	m_showNewItem = false;
    if (m_errorPresent || m_idle) return;
    m_actors->lampStartOff();
}

void LightContext::toggleShowNewItem(){
    m_showNewItem ? lampsShowNewItem() : lampsShowWaitNewItem();
}
