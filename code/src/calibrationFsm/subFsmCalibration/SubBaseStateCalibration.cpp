/*
 * SubBaseStateCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "SubBaseStateCalibration.h"
#include "InitSubCali.h"

SubBaseStateCalibration::SubBaseStateCalibration()
: data(nullptr), action(nullptr){
}

SubBaseStateCalibration::~SubBaseStateCalibration() {
}

void SubBaseStateCalibration::enterViaPseudoStart(){
    // entry to state machine
	new(this) InitSubCali;
    // Action
    enterByDefaultEntryPoint();              // Entry of initial state
}
