/*
 * ConnectionDaemonRunning.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONNECTIONDAEMONRUNNING_H_
#define CONNECTIONDAEMON_CONNECTIONDAEMONRUNNING_H_

#include "BaseStateConnectionDaemon.h"

class ConnectionDaemonRunning : public BaseStateConnectionDaemon{
public:
	ConnectionDaemonRunning();
	virtual ~ConnectionDaemonRunning();

	void timerEventConCheck(uint32_t val) override;
	void timerEventConCheckWaitTimeout(uint32_t val) override;
	void intEstop(uint32_t val) override;
	void extCheckCon(uint32_t val) override;
};

#endif /* CONNECTIONDAEMON_CONNECTIONDAEMONRUNNING_H_ */
