/*
 * MachineFsmHandler.cpp
 *
 *  Created on: 10.12.2024
 *      Author: pfks9
 */

#include "MachineFsmHandler.h"


MachineFsmHandler::MachineFsmHandler(SensorContextReferences sensorContexts, MotorContext* motorContext) {
	m_machineThread = std::thread(&MachineFsmHandler::machineRoutine, this, sensorContexts, motorContext);

}

MachineFsmHandler::~MachineFsmHandler() {
	kill();
	m_machineThread.join();
}

void MachineFsmHandler::machineRoutine(SensorContextReferences sensorContexts, MotorContext* motorContext){
	for(auto pair : m_eventsMap){
		DispatcherClient::subscribe(pair.first);
	}
	DispatcherClient::unsubscribe(STD_TIMER_EXPIRED);


	ActionsMachine *actions = new ActionsMachine(sensorContexts, this, motorContext);
	ContextMachine fsmMachine(actions);
	while(true){
		DispatcherClient::Event event = listen();
		
		if(event.type == KILL_THREAD){
			return;
		}

		//call events of map according to event types
		(fsmMachine.*(m_eventsMap[event.type]))(event.value);

	}


}
