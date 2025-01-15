/*
 * ContextMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: philipp
 */

#include "ContextMachine.h"

ContextMachine::ContextMachine(ActionsMachine *shared_action) {
	action = shared_action;

    state = new PseudoStartStateRootMachine();

    state->initSubStateMachines();

    // all state pointer should be initialised now
    state->setData(&data);
    state->setAction(shared_action);

    // ready to go ...
    state->enterViaPseudoStart();  // Start state machine with initial transition
}

ContextMachine::~ContextMachine() {
    delete state;
}

// forward all events
void ContextMachine::startLong(uint32_t val) {
	state->startLong(val);
}

void ContextMachine::startShort(uint32_t val) {
	state->startShort(val);
}

void ContextMachine::errorItemLost(uint32_t val) {
	state->errorItemLost(val);
}

void ContextMachine::errorUnexpectedEvent(uint32_t val) {
	state->errorUnexpectedEvent(val);
}

void ContextMachine::errorSwitchedItem(uint32_t val) {
	state->errorSwitchedItem(val);
}

void ContextMachine::errorSorting(uint32_t val) {
	state->errorSorting(val);
}

void ContextMachine::errorStuckItem(uint32_t val) {
	state->errorStuckItem(val);
}

void ContextMachine::errorTooHigh(uint32_t val) {
	state->errorTooHigh(val);
}

void ContextMachine::stopShort(uint32_t val) {
	state->stopShort(val);
}

void ContextMachine::resetLong(uint32_t val) {
	state->resetLong(val);
}

void ContextMachine::resetShort(uint32_t val) {
	state->resetShort(val);
}

void ContextMachine::connectionLost(uint32_t val) {
	state->connectionLost(val);
}

void ContextMachine::connectionEst(uint32_t val) {
	state->connectionEst(val);
}

void ContextMachine::calibration(uint32_t val) {
	state->calibration(val);
}

void ContextMachine::extReset(uint32_t val) {
	state->extReset(val);
}


void ContextMachine::intEstop(uint32_t val) {
	state->intEstop(val);
}

void ContextMachine::extEstop(uint32_t val) {
	state->extEstop(val);
}

void ContextMachine::extEstopReset(uint32_t val) {
	state->extEstopReset(val);
}


void ContextMachine::timerEvent(uint32_t val) {
	state->timerEvent(val);
}

//events für Calibration fehlt noch
