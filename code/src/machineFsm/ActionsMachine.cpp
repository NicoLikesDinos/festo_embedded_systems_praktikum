/*
 * ActionsMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "ActionsMachine.h"
#include "../context/LightContext.h"
#include "../util.h"
#include "../global.h"

#define REPEATING_TIMER_TIME_MS 100

ActionsMachine::ActionsMachine(SensorContextReferences references, DispatcherClient* handler, MotorContext* motor) :
m_motorContext(motor), m_references(references), m_handler(handler){
	m_repeatingTimer = new Timer();
}


ActionsMachine::~ActionsMachine(){
	delete(m_repeatingTimer);
}


void ActionsMachine::send(int event, int value){
	m_handler->sendEvent(event, value);
}


void ActionsMachine::deleteItem(ErrorPayload payload){
	if(payload.itemID != g_invalidItemId){
		m_handler->sendEvent(DELETE_ITEM, payload.itemID);//send to delete Item
	}
}

void ActionsMachine::deleteAllItems(){
	m_handler->sendEvent(DELETE_ALL_ITEMS, 0);
}

bool ActionsMachine::checkErrorSolved(ErrorPayload payload){
	switch(payload.position){
	case ErrorPayload::LB1:
		return m_references.lb1->checkIfClear();
		break;
	case ErrorPayload::LB2:
		return m_references.lb2->checkIfClear();
		break;
	case ErrorPayload::LB3:
		return m_references.lb3->checkIfClear();
		break;
	case ErrorPayload::LB4:
		return m_references.lb4->checkIfClear();
		break;
	case ErrorPayload::METAL_DETECTOR:
		return m_references.metalDetector->checkIfClear();
		break;
	case ErrorPayload::HEIGHT_SENSOR:
		return m_references.heightSensor->checkIfClear();
		break;
	default:
		std::cout << "checkErrorSolved no sensor to check!!!" << std::endl;
		return true;
	}
}

bool ActionsMachine::allSensorsClear(){
	bool result = true;
	result &= m_references.lb1->checkIfClear();
	result &= m_references.lb2->checkIfClear();
	result &= m_references.metalDetector->checkIfClear();
	result &= m_references.lb3->checkIfClear();
	result &= m_references.lb4->checkIfClear();
	result &= m_references.heightSensor->checkIfClear();
	//TODO wieder reinnehmen
	return result;
}

bool ActionsMachine::checkCalibrationData(){
	//return true; //TODO wieder reinnehmen nur für test auf return true
	return readCalibrationData();
}

void ActionsMachine::setBeltFactor(){
	m_motorContext->setSpeedSlow(1);
	m_motorContext->setSpeedFast(g_calibrationValues.factor);
}

void ActionsMachine::setRepeatingTimer(){
	int coidHandler = m_handler->m_coid;
	m_repeatingTimer->set(coidHandler, REPEATING_TIMER_TIME_MS, REPEATING_TIMER_TIME_MS, STD_TIMER_EXPIRED, 0);
}


void ActionsMachine::stopRepeatingTimer(){
	m_repeatingTimer->stop();
}


void ActionsMachine::lampsShowWaitingErrorSolved(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_WAITING_ERROR_SOLVED);
}


void ActionsMachine::lampsShowWaitingResetConinue(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_WAITING_RESET_CONTINUE);
}


void ActionsMachine::lampsShowErrorClr(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_ERROR_CLR);
}


void ActionsMachine::lampsShowCalibrationError(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_CALIBRATION_ERROR);
}

void ActionsMachine::lampsShowCalibrationErrClr(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_ERROR_CLR);
}

void ActionsMachine::lampsShowConnectionLost(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_CONNECTION_LOST);
	LOG("[ActionsMachine] connection lost")
}

void ActionsMachine::lampsShowSolvedNoReset(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_SOLVED_NO_RESET);
}

void ActionsMachine::lampsShowEstop(){
//	auto duration = std::chrono::system_clock::now().time_since_epoch();
//	auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
//	LOG("[ActionsMachine] lampsShowEstop Timestamp" << millis);
	m_handler->sendEvent(SET_LIGHT, LIGHT_ESTOP);
}

void ActionsMachine::setLampsEstopCleared(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_ESTOP_CLEARED);
}

void ActionsMachine::setLampsCheckSensorsClr(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_CHECK_SENSORS_CLR);
	LOG("[ActionsMachine] setLampsCheckSensorsClr")
}

void ActionsMachine::setLampsWaitingOtherMachineReset(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_CHECK_SENSORS_CLR);
}

void ActionsMachine::setLampsWaitingEstopReset(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_WAITING_ESTOP_RESET);
}

void ActionsMachine::lampsShowWaitingForFirstReset() {
	m_handler->sendEvent(SET_LIGHT, LIGHT_WAITING_FIRST_RESET);
}

