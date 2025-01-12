/*
 * SubBaseStateEstop.cpp
 *
 *  Created on: 06.12.2024
 *      Author: pfks9
 */

#include "SubBaseStateEstop.h"
#include "SubIntEstopInit.h"
#include "SubExtEstopInit.h"
#include "SubCheckSensorsClear.h"

SubBaseStateEstop::SubBaseStateEstop()
: data(nullptr), action(nullptr){
}

SubBaseStateEstop::~SubBaseStateEstop() {
}

void SubBaseStateEstop::enterViaPseudoStart(){
    // entry to state machine
	new(this) SubIntEstopInit;
    // Action
    enterByDefaultEntryPoint();              // Entry of initial state
}

void SubBaseStateEstop::enterByConEstEntryPoint(){
	new(this) SubCheckSensorsClear;
	enterByDefaultEntryPoint();
}

void SubBaseStateEstop::enterByExternalEstopEntryPoint(){
	new(this) SubExtEstopInit;
	enterByDefaultEntryPoint();
}


