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

#define INTR_GPIO_PORT0 97
#define GPIO_PORT0 0x44E07000
#define GPIO_REGISTER_LENGHT 0x1000
#define GPIO_OE 0x134
#define GPIO_IN 0x138
#define GPIO_DEBOUNCENABLE 0x150
#define GPIO_DEBOUNCINGTIME 0x154

/* GPIO register offsets (spruh73l.pdf S.4877) */
#define GPIO_LEVELDETECT0 0x140
#define GPIO_LEVELDETECT1 0x144
#define GPIO_RISINGDETECT 0x148
#define GPIO_FALLINGDETECT 0x14C

//status welcher pin interrupt ausgeloest hat
#define GPIO_IRQSTATUS_0 0x2C
#define GPIO_IRQSTATUS_1 0x30
#define GPIO_IRQSTATUS_SET_0 0x34
#define GPIO_IRQSTATUS_SET_1 0x38

/* Sensors pin mapping (Aufgabenbeschreibung o. Schaltplan) */
#define LS_1 2
#define LS_2 5
#define LS_3 20
#define LS_4 15

#define METAL_DETECTOR 7
#define METAL_DETECTOR_JUNCTION 14

#define BUTTON_START 22
#define BUTTON_STOP 23
#define BUTTON_RESET 26
#define BUTTON_EMERGENCY 27

#define BIT_MASK(x) (0x1 << (x))

#define ALL_LIGHTBARRIERS BIT_MASK(LS_1)|BIT_MASK(LS_2)|BIT_MASK(LS_3)|BIT_MASK(LS_4)
#define ALL_BUTTONS BIT_MASK(BUTTON_START)|BIT_MASK(BUTTON_STOP)|BIT_MASK(BUTTON_RESET)|BIT_MASK(BUTTON_EMERGENCY)
#define ALL_SENSORS BIT_MASK(METAL_DETECTOR)|BIT_MASK(METAL_DETECTOR_JUNCTION)|ALL_LIGHTBARRIERS|ALL_BUTTONS

#define PULSE_STOP_THREAD _PULSE_CODE_MINAVAIL + 1
#define PULSE_INTR_ON_PORT0 _PULSE_CODE_MINAVAIL + 2


class InterruptDecoder {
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
	bool receivingRunning;
	int interruptID;
	void receivingRoutine(int channelID);
	void handleInterrupt(void);
	struct sigevent intr_event;
	std::thread receivingThread;
};

#endif /* SRC_INTERRUPTDECODER_H_ */
