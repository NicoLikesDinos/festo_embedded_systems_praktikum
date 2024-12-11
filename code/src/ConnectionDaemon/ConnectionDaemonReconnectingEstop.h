/*
 * ConnectionDaemonReconnectingEstop.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTINGESTOP_H_
#define CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTINGESTOP_H_

#include <iostream>
#include "BaseStateConnectionDaemon.h"

class ConnectionDaemonReconnectingEstop : public BaseStateConnectionDaemon{
public:
	ConnectionDaemonReconnectingEstop();
	virtual ~ConnectionDaemonReconnectingEstop();

	void intEstop(uint32_t val) override;
};

#endif /* CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTINGESTOP_H_ */
