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

bool ConnectionDaemonPseudoStartState::isPseudoStartState(){
	return true;
}

void ConnectionDaemonPseudoStartState::entry(){
	leavingState();
	new(this) ConnectionDaemonRunning;
	enterByDefaultEntryPoint();
}

void ConnectionDaemonPseudoStartState::exit(){
	action->setRepeatingConCheckTimer();
}
