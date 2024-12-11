/*
 * ConnectionDaemonPseudoStartState.h
 *
 *  Created on: 06.12.2024
 *      Author: ftnk1
 */

#ifndef CONNECTIONDAEMON_CONNECTIONDAEMONPSEUDOSTARTSTATE_H_
#define CONNECTIONDAEMON_CONNECTIONDAEMONPSEUDOSTARTSTATE_H_

#include "BaseStateConnectionDaemon.h"

class ConnectionDaemonPseudoStartState : public BaseStateConnectionDaemon {
public:
	ConnectionDaemonPseudoStartState();
	virtual ~ConnectionDaemonPseudoStartState();

	bool isPseudoStartState() override;
	void entry() override;
	void exit() override;
};

#endif /* CONNECTIONDAEMON_CONNECTIONDAEMONPSEUDOSTARTSTATE_H_ */
