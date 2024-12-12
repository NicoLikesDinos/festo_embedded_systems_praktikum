/*
 * ConnectionDaemonRunning.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonRunning.h"
#include "BaseStateConnectionDaemon.h"
#include "ActionsConnectionDaemon.h"
#include "ConnectionDaemonReconnecting.h"
#include "ConnectionDaemonRunningInEstop.h"

ConnectionDaemonRunning::~ConnectionDaemonRunning() {}

void ConnectionDaemonRunning::timerEventConCheck(uint32_t val){
	leavingState();
	action->sendExtCheckCon();
	action->setConCheckTimer();

	new(this) ConnectionDaemonRunning;
	enterByDefaultEntryPoint();
}

void ConnectionDaemonRunning::timerEventConCheckWaitTimeout(uint32_t val){
	leavingState();
	action->sendConnectionLost();
	new(this) ConnectionDaemonReconnecting;
	enterByDefaultEntryPoint();
}

void ConnectionDaemonRunning::intEstop(uint32_t val){
	if(val == 1){
		leavingState();
		new(this) ConnectionDaemonRunningInEstop;
		enterByDefaultEntryPoint();
	}else{
		//ignored
	}
}

void ConnectionDaemonRunning::extCheckCon(uint32_t val){
	leavingState();
	LOG("ConnectionDaemonRunning::extCheckCon")
	//action->stopConCheckWaitTimeoutTimer();
	action->setConCheckWaitTimeoutTimer();
	new(this) ConnectionDaemonRunning;
	enterByDefaultEntryPoint();
}

