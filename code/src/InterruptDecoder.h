/*
 * InterruptDecoder.h
 *
 *  Created on: 05.11.2024
 *      Author: pfks9
 */

#ifndef SRC_INTERRUPTDECODER_H_
#define SRC_INTERRUPTDECODER_H_

#include <stdio.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <iostream>
#include <thread>
#include <chrono>

#include <sys/mman.h>
#include <hw/inout.h>
#include "DispatcherClient.h"
#include "Events.h"


class InterruptDecoder:DispatcherClient {
public:
	InterruptDecoder();
	virtual ~InterruptDecoder();
	int initInerruptDecoder();
	int runInterruptDecoder();

private:
	int m_chanID;
	int m_conID;
	uintptr_t m_port0BaseAddr;
	uint32_t m_oldRegister;
	uint32_t m_newRegister;
	bool m_receivingRunning;
	int m_interruptID;
	int m_recvID;
	void handleEvents(void);
	void handleInterrupt(void);
	struct sigevent m_intrEvent;
	std::thread m_receivingThread;
};

#endif /* SRC_INTERRUPTDECODER_H_ */
