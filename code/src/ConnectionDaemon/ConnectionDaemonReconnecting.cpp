/*
 * ConnectionDaemonReconnecting.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonReconnecting.h"
#include "ConnectionDaemonReconnectingEstop.h"
#include "ConnectionDaemonRunning.h"
#include "ActionsConnectionDaemon.h"

ConnectionDaemonReconnecting::ConnectionDaemonReconnecting() {}

ConnectionDaemonReconnecting::~ConnectionDaemonReconnecting() {}

void ConnectionDaemonReconnecting::entry() {
	LOG("[ConnectionDaemonReconnecting] entry")
	action->setConCheckTimer();
}

void ConnectionDaemonReconnecting::timerEventConCheck(uint32_t val){
	leavingState();
	action->sendExtCheckCon();
	new(this) ConnectionDaemonReconnecting;
	enterByDefaultEntryPoint();
}

void ConnectionDaemonReconnecting::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) ConnectionDaemonReconnectingEstop;
		enterByDefaultEntryPoint();
	}else{
		//ignored
	}
}

void ConnectionDaemonReconnecting::extCheckCon(uint32_t val){
	LOG("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX[ConnectionDaemonReconnecting] entry")
	leavingState();
	action->setConCheckTimer();
	action->sendConnectionEst();
	new(this) ConnectionDaemonRunning;
	enterByDefaultEntryPoint();
}
