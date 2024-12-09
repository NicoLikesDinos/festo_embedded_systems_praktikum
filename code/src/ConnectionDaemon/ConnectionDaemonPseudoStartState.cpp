/*
 * ConnectionDaemonPseudoStartState.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonPseudoStartState.h"
#include "ConnectionDaemonRunning.h"
#include "ActionsConnectionDaemon.h"
#include "BaseStateConnectionDaemon.h"

ConnectionDaemonPseudoStartState::ConnectionDaemonPseudoStartState() {}
ConnectionDaemonPseudoStartState::~ConnectionDaemonPseudoStartState() {}

bool isPseudoStartState(){
	return true;
}

void entry(){
	leavingState();
	new(this) ConnectionDaemonRunning;
	enterByDeafultEntryPoint();
}

void exit(){
	setConCheckTimer();
}
