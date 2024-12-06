/*
 * ConnectionDaemonPseudoStartState.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ConnectionDaemonPseudoStartState.h"
#include "ConnectionDaemonRunning.h"

ConnectionDaemonPseudoStartState::ConnectionDaemonPseudoStartState() {
	// TODO Auto-generated constructor stub

}

ConnectionDaemonPseudoStartState::~ConnectionDaemonPseudoStartState() {}

void entry(){
	//TODO: set First timer!
	new(this) ConnectionDaemonRunning;
	enterByDeafultEntryPoint();
}

