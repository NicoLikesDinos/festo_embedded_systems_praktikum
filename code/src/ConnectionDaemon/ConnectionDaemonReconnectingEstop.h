/*
 * ConnectionDaemonReconnectingEstop.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTINGESTOP_H_
#define CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTINGESTOP_H_

class ConnectionDaemonReconnectingEstop : public BaseStateConnectionDaemon{
public:
	ConnectionDaemonReconnectingEstop();
	virtual ~ConnectionDaemonReconnectingEstop();
};

#endif /* CONNECTIONDAEMON_CONNECTIONDAEMONRECONNECTINGESTOP_H_ */
