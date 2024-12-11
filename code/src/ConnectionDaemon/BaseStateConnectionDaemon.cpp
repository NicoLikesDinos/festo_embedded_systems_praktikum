/*
 * BaseStateConnectionDaemon.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "BaseStateConnectionDaemon.h"
#include "ConnectionDaemonPseudoStartState.h"

BaseStateConnectionDaemon::BaseStateConnectionDaemon() {}

BaseStateConnectionDaemon::~BaseStateConnectionDaemon() {}

void BaseStateConnectionDaemon::setData(ContextConnectionDaemonData *data){
	this->data = data;
}

void BaseStateConnectionDaemon::setAction(ActionsConnectionDaemon *action){
    this->action = action;
}

void BaseStateConnectionDaemon::enterViaPseudoStart(){
    new(this) ConnectionDaemonPseudoStartState;
    enterByDefaultEntryPoint();
}
