/*
 * ActionsMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "ActionsMachine.h"

ActionsMachine::ActionsMachine(SensorContextReferences references) : m_references(references){
}

ActionsMachine::~ActionsMachine(){
}

void ActionsMachine::send(Event event, int value = 0){
	sendEvent(event, value);
}


void ActionsMachine::deleteItem(Event event){
	sendEvent(event);//send to delete Item
}


bool ActionsMachine::checkErrorSolved(ErrorPayload payload){
	switch(payload.position){
	case ErrorPayload::LB1:
		return m_references.lb1->checkIfClear();
		break;
	case ErrorPayload::LB2:
		return m_references.lb2->checkIfClean();
		break;
	case ErrorPayload::LB3:
		return m_references.lb3->checkIfClean();
		break;
	case ErrorPayload::LB4:
		return m_references.lb4->checkIfClean();
		break;
	case ErrorPayload::HEIGHT_SENSOR:
		return m_references.heightSensor->checkIfClean();
		break;
	default:
		std::cout << "checkErrorSolved no sensor to check!!!" << std::endl;
		return true;
	}
}
