/*
 * 	ItemHandoverFestoOneFsmHandler.cpp
 *
 *  Created on: 10.12.2024
 *  Author: Paul
 */

#include "ItemHandoverFestoOneFsmHandler.h"

ItemHandoverFestoOneFsmHandler::ItemHandoverFestoOneFsmHandler() {
	m_action = new ActionsItemHandoverFestoOne(this);
	m_context = ContextItemHandoverFestoOne(m_action);


}

void ItemHandoverFestoOneFsmHandler::initAction(){

}

ItemHandoverFestoOneFsmHandler::~ItemHandoverFestoOneFsmHandler() {
	delete m_action;
}

