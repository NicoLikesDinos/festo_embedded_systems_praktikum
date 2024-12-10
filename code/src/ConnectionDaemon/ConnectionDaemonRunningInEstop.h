/*
 * ConnectionDaemonRunningInEstop.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONNECTIONDAEMONRUNNINGINESTOP_H_
#define CONNECTIONDAEMON_CONNECTIONDAEMONRUNNINGINESTOP_H_

#include "BaseStateConnectionDaemon.h"

class ConnectionDaemonRunningInEstop : public BaseStateConnectionDaemon{
public:
	ConnectionDaemonRunningInEstop();
	virtual ~ConnectionDaemonRunningInEstop();

	void timerEventConCheck(uint32_t val) override;
	void timerEventConCheckWaitTimeout(uint32_t val) override;
	void intEstop(uint32_t val) override;
	void extCheckCon(uint32_t val) override;
};

#endif /* CONNECTIONDAEMON_CONNECTIONDAEMONRUNNINGINESTOP_H_ */
