/*
 * ConnectionDaemonHandler.cpp
 *
 *  Created on: 10.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonHandler.h"

ConnectionDaemonHandler::ConnectionDaemonHandler() {
	m_ConDaemonThread = std::thread(&ConnectionDaemonHandler::connectionDaemonRoutine, this);
}

ConnectionDaemonHandler::~ConnectionDaemonHandler() {
	kill();
	m_ConDaemonThread.join();
}

void ConnectionDaemonHandler::connectionDaemonRoutine(){
	DispatcherClient::subscribe(E_STOP);
	DispatcherClient::subscribe(EXT_CHECK_CON);

	ActionsConnectionDaemon *actions = new ActionsConnectionDaemon(this);
	ContextConnectionDaemon fsmConnectionDaemon(actions);
	while(true){
		DispatcherClient::Event event = listen();

		if(event.type == KILL_THREAD){
			return;
		}

		//LOG("[ConnectionDaemonHandler] Event: " << event.type)

		//call events of map according to event types
		(fsmConnectionDaemon.*(m_eventsMap[event.type]))(event.value);


	}

}
