/*
 * ContextItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "ContextItem.h"
#include "itemFsmStates/PseudoStartStateItem.h"

ContextItem::ContextItem(ActionsItem *shared_action, MotorContext *motorContext, uint16_t itemID) {
	action = shared_action;
	state = new PseudoStartStateItem();
	data = new ContextItemData(motorContext, itemID);
	//no sub state machines
	//state->initSubStateMachines();

	// all state pointer should be initialised now
	state->setData(data);
	state->setAction(shared_action);

	// ready to go ...
	state->enterViaPseudoStart();  // Start state machine with initial transition
}

ContextItem::~ContextItem() {
	delete state;
}

// forward all events

void ContextItem::lightBarrier1(uint32_t val) {
	state->lightBarrier1(val);
}

void ContextItem::heightSensorSample(uint32_t val) {
	state->heightSensorSample(val);
}

void ContextItem::lightBarrier2(uint32_t val) {
	state->lightBarrier2(val);
}

void ContextItem::metal(uint32_t val) {
	state->metal(val);
}

void ContextItem::sortingAnswer(uint32_t val) {
	state->sortingAnswer(val);
}

void ContextItem::lightBarrier3(uint32_t val) {
	state->lightBarrier3(val);
}

void ContextItem::lightBarrier4(uint32_t val) {
	state->lightBarrier4(val);
}

void ContextItem::initItemMsg(uint32_t val){
	state->initItemMsg(val);
}

void ContextItem::timerEvent(uint32_t val) {
	state->timerEvent(val);
}
void ContextItem::inSensorTimer(uint32_t val){
	state->inSensorTimer(val);
}
//void ContextItem::errorItemLost(uint32_t val) {
