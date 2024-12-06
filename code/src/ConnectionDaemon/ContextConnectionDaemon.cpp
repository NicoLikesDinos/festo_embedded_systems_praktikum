/*
 * ContextConnectionDaemon.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ContextConnectionDaemon.h"
#include "ConnectionDaemonPseudoStartState.h"
#include "ContextConnectionDaemonData.h"

ContextConnectionDaemon::ContextConnectionDaemon(Actions *shared_action) : action(shared_action) {
	state = new ConnectionDaemonPseudoStartState();
	state->setData(&data);
	state->setAction(shared_action);

	state->enterViaPseudoStart();
}

ContextConnectionDaemon::~ContextConnectionDaemon() {
	delete state;
}




