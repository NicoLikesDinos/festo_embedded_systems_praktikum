/*
 * Item.cpp
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#include "Item.h"

Item::Item() {
	// TODO Auto-generated constructor stub

}

Item::~Item() {
	unsubscribeContext(CONTEXT_NAME_LB1);
}

void Item::evalState() {
	std::cout << "[Item:" << m_pieceID << "] evalState" << std::endl;
	/*
	subscribeContext(CONTEXT_NAME_LB1);
	Event event = listen();

	std::cout << "[Item:" << m_pieceID << "] received event. Type: " << event.type << std::endl;
	*/
}

void Item::unsubscribe() {
	unsubscribeContext(CONTEXT_NAME_LB1);
	std::cout << "[Item:" << m_pieceID << "] unsubscribed " << std::endl;
}
