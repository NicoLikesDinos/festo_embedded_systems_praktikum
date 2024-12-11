/*
 * ConnectionDaemonReconnecting.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTING_H_
#define CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTING_H_

#include "BaseStateConnectionDaemon.h"

class ConnectionDaemonReconnecting : public BaseStateConnectionDaemon {
public:
	ConnectionDaemonReconnecting();
	virtual ~ConnectionDaemonReconnecting();

	void timerEventConCheck(uint32_t val) override;
	void intEstop(uint32_t val) override;
	void extCheckCon(uint32_t val) override;
	void entry() override;
};

#endif /* CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTING_H_ */
