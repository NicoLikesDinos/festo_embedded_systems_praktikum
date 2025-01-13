/*
 * SubBaseStateCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "SubBaseStateCalibration.h"
#include "InitSubCali.h"
#include "../../util.h"

SubBaseStateCalibration::SubBaseStateCalibration(){
	LOG("[SubBaseStateCalibration] constructor called")
}

SubBaseStateCalibration::~SubBaseStateCalibration() {
	LOG("[SubBaseStateCalibration] destructor called")
}

void SubBaseStateCalibration::enterViaPseudoStart(){
    // entry to state machine
	new(this) InitSubCali;
    // Action
    enterByDefaultEntryPoint();              // Entry of initial state
}
