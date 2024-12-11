/*
 * ConnectionDaemonRunningInEstop.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonRunningInEstop.h"
#include "BaseStateConnectionDaemon.h"
#include "ActionsConnectionDaemon.h"
#include "ConnectionDaemonRunning.h"
#include "ConnectionDaemonReconnectingEstop.h"

ConnectionDaemonRunningInEstop::ConnectionDaemonRunningInEstop() {}

ConnectionDaemonRunningInEstop::~ConnectionDaemonRunningInEstop() {}

void ConnectionDaemonRunningInEstop::timerEventConCheck(uint32_t val){
	leavingState();
	action->sendExtCheckCon();
	action->setConCheckWaitTimeoutTimer();
	new(this) ConnectionDaemonRunningInEstop;
	enterByDefaultEntryPoint();
}

void ConnectionDaemonRunningInEstop::timerEventConCheckWaitTimeout(uint32_t val){
	leavingState();
	action->sendConnectionLost();
	new(this) ConnectionDaemonReconnectingEstop;
	enterByDefaultEntryPoint();
}

void ConnectionDaemonRunningInEstop::intEstop(uint32_t val){
	if(val == 0){
		leavingState();
		new(this) ConnectionDaemonRunning;
		enterByDefaultEntryPoint();
	}else{
		//ignored
	}
}

void ConnectionDaemonRunningInEstop::extCheckCon(uint32_t val){
	leavingState();
	action->stopConCheckWaitTimeoutTimer();
	action->setConCheckTimer();
	new(this) ConnectionDaemonRunningInEstop;
	enterByDefaultEntryPoint();
}
