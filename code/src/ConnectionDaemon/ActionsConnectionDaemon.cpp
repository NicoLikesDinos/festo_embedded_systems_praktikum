/*
 * ActionsConnectionDaemon.cpp
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#include "ActionsConnectionDaemon.h"
#include "../DispatcherClient.h"
#include "../util.h"


ActionsConnectionDaemon::ActionsConnectionDaemon(DispatcherClient *connectionDaemonHandler){
	this->m_conCheckTimer = new Timer();
	this->m_waitTimeoutTimer = new Timer();
	this->m_connectionDaemonHandler = connectionDaemonHandler;
	this->m_connectionDaemonCoid = this->m_connectionDaemonHandler->m_coid;
}

ActionsConnectionDaemon::~ActionsConnectionDaemon() {
	delete m_conCheckTimer;
	delete m_waitTimeoutTimer;
}

void ActionsConnectionDaemon::sendConnectionLost(){
	m_connectionDaemonHandler->sendEvent(CONNECTION_LOST,0);
	//LOG("ActionsConnectionDaemon SENDS: CONNECTION LOST")
}

void ActionsConnectionDaemon::sendConnectionEst(){
	m_connectionDaemonHandler->sendEvent(CONNECTION_EST,0);
}

void ActionsConnectionDaemon::sendExtCheckCon(){
	m_connectionDaemonHandler->sendEvent(EXT_CHECK_CON,0);
}

void ActionsConnectionDaemon::setConCheckWaitTimeoutTimer(){
	m_waitTimeoutTimer->stop();
	m_waitTimeoutTimer->set(m_connectionDaemonCoid, TIMER_PERIOD_TIMEOUT_MS, -1, TIMER_EVENT_CONCHECK_WAIT_TIMEOUT, 0);
}

void ActionsConnectionDaemon::stopConCheckWaitTimeoutTimer(){
	m_waitTimeoutTimer->stop();
}

void ActionsConnectionDaemon::setRepeatingConCheckTimer(){
	m_conCheckTimer->stop();
	m_conCheckTimer->set(m_connectionDaemonCoid, TIMER_PERIOD_CON_CHECK_MS, TIMER_PERIOD_CON_CHECK_MS, TIMER_EVENT_CONCHECK, 0);
}
