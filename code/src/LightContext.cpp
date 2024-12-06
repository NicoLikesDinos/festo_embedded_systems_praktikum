/*
 *  LightContext.cpp
 *
 *  Created on: 06.12.2024
 *  Author: Paul
 */
/*
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include "Events.h"
#include "LightContext.h"

#define MILISECONDS_500 500
#define MILISECONDS_1000 1000
#define TURN_OFF 0
#define TURN_ON 1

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
	m_runningEventHandlingRoutine = false;
	kill();
	m_runningEventHandlingRoutine.join();
}

void LightContext::eventHandlingRoutine() {
    LightSetting req_setting;
	while (m_runningEventHandlingRoutine) {
		DispatcherClient::Event event = listen();

        if (m_runningLightHandlingRoutine){
            m_runningLightHandlingRoutine = false;
            m_lightHandlingThread.join();
        }

		if (event.type == KILL_THREAD) {
			return;
		}

        req_setting = (LightSetting) event.type;
		if (LightSetting::START < req_setting && req_setting < LightSetting::END) {
			m_lightHandlingThread = std::thread(m_setLight[req_setting], this);
            m_runningLightHandlingRoutine = true;
		}else {
            perror("LightContext: Invalid light setting");
        }
	}
}

void LightContext::turnOffAllLights(){
    m_actors->lightGreenOff;
    m_actors->lightYellowOff;
    m_actors->lightRedOff;

    m_actors->lampQ1Off;
    m_actors->lampQ2Off;
    //m_actors->lampResetOff;       NOT USED
    //m_actors->lampStartOff;       NOT USED
}

void LightContext::lampsShowEstop() {
    turnOffAllLights();

    auto start = std::chrono::steady_clock::now();
    m_actors->lightRedOn;
    long long sequence[] = {250, 500};
    while (m_runningLightHandlingRoutine){
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
        if (diff > sequence[idx]){
            m_actors->lightRedOn;
            idx = (idx+1) % 2;
        }else{
            m_actors->lightRedOff;
        }
        usleep(100 * 1000);
    }
    
}

void LightContext::setLampsCheckSensorsClr() {
    turnOffAllLights();

    m_actors->lightRedOn;
}

void LightContext::setLampsWaitingEstopReset() {
    turnOffAllLights();

    m_actors->lightRedOn;
    m_actors->lampQ1On;
}

void LightContext::setLampsEstopCleared() {
    turnOffAllLights();

    m_actors->lightGreenOn;
}

void LightContext::lampsShowWaitingFirstReset() {
    turnOffAllLights();

    m_actors->lampQ1On;
    m_actors->lightRedOn;

    int next_action = TURN_OFF;
    auto start = std::chrono::steady_clock::now();
    while (m_runningLightHandlingRoutine){
        auto now = std::chrono::steady_clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
        if (diff > MILISECONDS_1000){
            if (next_action == TURN_OFF){
                m_actors->lightRedOff;
                next_action = TURN_ON;
            }else if (next_action == TURN_ON){
                m_actors->lightRedOn;
                next_action = TURN_OFF;
            }
        }
        usleep(100 * 1000);
    }
}

void LightContext::lampsShowSolvedNoReset() {
    turnOffAllLights();
}

void LightContext::lampsShowWaitingErrorSolved() {
    turnOffAllLights();
}

void LightContext::lampsShowWaitingResetContinue() {
    turnOffAllLights();
}

void LightContext::lampsShowErrorClr() {
    turnOffAllLights();
}

void LightContext::lampsShowConnectionLost() {
    turnOffAllLights();
}

void LightContext::lampsShowCalibrationError() {
    turnOffAllLights();
}

void LightContext::lampsShowSlideFull() {

}
*/
