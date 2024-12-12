/*
 * ErrorWhileInLightBarrier1ItemHandoverFestoTwo.cpp
 *
 *  Created on: 11.12.2024
 *      Author: infwfn966
 */

#include "ErrorWhileInLightBarrier1ItemHandoverFestoTwo.h"
#include "InLightBarrier1ItemHandoverFestoTwo.h"

void ErrorWhileInLightBarrier1ItemHandoverFestoTwo::errorClr(uint32_t val) {
	leavingState();
	action->send(EXT_SYNC_BELT_CONT);
	new(this) InLightBarrier1ItemHandoverFestoTwo;
	enterByDefaultEntryPoint();
}
