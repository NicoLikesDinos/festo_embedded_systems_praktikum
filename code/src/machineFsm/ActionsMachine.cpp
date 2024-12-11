/*
 * ActionsMachine.cpp
 *
 *  Created on: 04.12.2024
 *      Author: pfks9
 */

#include "ActionsMachine.h"

ActionsMachine::ActionsMachine(SensorContextReferences references, DispatcherClient* handler) :
m_references(references), m_handler(handler){
}

ActionsMachine::~ActionsMachine(){
}

void ActionsMachine::send(int event, int value){
	m_handler->sendEvent(event, value);
}


void ActionsMachine::deleteItem(ErrorPayload payload){
	//sendEvent(event);//send to delete Item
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
	case ErrorPayload::HEIGHT_SENSOR:
		return m_references.heightSensor->checkIfClear();
		break;
	default:
		std::cout << "checkErrorSolved no sensor to check!!!" << std::endl;
		return true;
	}
}
