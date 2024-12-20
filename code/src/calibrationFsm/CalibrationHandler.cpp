/*
 * CalibrationHandler.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "CalibrationHandler.h"

CalibrationHandler::CalibrationHandler(MotorContext *motor) {
	m_machineThread = std::thread(&CalibrationHandler::calibrationRoutine, this, motor);

}

CalibrationHandler::~CalibrationHandler() {
	kill();
	m_machineThread.join();
}

void CalibrationHandler::calibrationRoutine(MotorContext *motor){
	for(auto pair : m_eventsMap){
		DispatcherClient::subscribe(pair.first);
	}
	DispatcherClient::unsubscribe(STD_TIMER_EXPIRED);

	ContextCalibrationData * data = nullptr;
	ActionsCalibration *actions = new ActionsCalibration(this, data, motor);
	ContextCalibration fsmCalibration(actions);
	while(true){
		DispatcherClient::Event event = listen();

		if(event.type == KILL_THREAD){
			return;
		}

		//call events of map according to event types
		(fsmCalibration.*(m_eventsMap[event.type]))(event.value);

	}


}
