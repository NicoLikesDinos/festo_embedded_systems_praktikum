/*
 * ActionsConnectionDaemon.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ActionsConnectionDaemon.h"
#include "../DispatcherClient.h"


ActionsConnectionDaemon::ActionsConnectionDaemon(){
	m_conCheckTimer = new Timer();
	m_waitTimeoutTimer = new Timer();
}

ActionsConnectionDaemon::~ActionsConnectionDaemon() {
	delete m_conCheckTimer, m_waitTimeoutTimer;
}

void ActionsConnectionDaemon::sendConnectionLost(){
	sendEvent(CONNECTION_LOST,0);
}

void ActionsConnectionDaemon::sendConnectionEst(){
	sendEvent(CONNECTION_EST,0);
}

void ActionsConnectionDaemon::sendExtCheckCon(){
	sendEvent(EXT_CHECK_CON,0);
}

void ActionsConnectionDaemon::setConCheckTimer(){
	m_conCheckTimer->set(m_coid, TIMER_PERIOD_MS, -1, TIMER_EVENT_CONCHECK, 0);
}

void ActionsConnectionDaemon::setConCheckWaitTimeoutTimer(){
	m_waitTimeoutTimer->set(m_coid, TIMER_PERIOD_MS, -1, TIMER_EVENT_CONCHECK_WAIT_TIMEOUT, 0);
}

void ActionsConnectionDaemon::stopConCheckWaitTimeoutTimer(){
	m_waitTimeoutTimer->stop();
}

