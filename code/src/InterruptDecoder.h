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
	int chanID;
	int conID;
	uintptr_t port0BaseAddr;
	uint32_t oldRegister;
	uint32_t newRegister;
	bool receivingRunning;
	int interruptID;
	int recvid;
	unsigned int intrStatusReg;
	struct sigevent intrEvent;
	std::thread receivingThread;

	void handleEvents();
	void handleInterrupt();
};

#endif /* SRC_INTERRUPTDECODER_H_ */
