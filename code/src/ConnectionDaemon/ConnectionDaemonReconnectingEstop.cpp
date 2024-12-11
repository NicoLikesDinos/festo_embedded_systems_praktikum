/*
 * ConnectionDaemonReconnectingEstop.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonReconnectingEstop.h"
#include "ConnectionDaemonReconnecting.h"

ConnectionDaemonReconnectingEstop::ConnectionDaemonReconnectingEstop() {}

ConnectionDaemonReconnectingEstop::~ConnectionDaemonReconnectingEstop() {}


void ConnectionDaemonReconnectingEstop::intEstop(uint32_t val){
	if(val == 0){
		leavingState();
		new(this) ConnectionDaemonReconnecting;
		enterByDefaultEntryPoint();
	}else{
		//ignored
	}
}
