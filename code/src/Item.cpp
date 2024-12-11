/*
 * Item.cpp
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#include "Item.h"

Item::Item() : m_pieceID(0), m_pieceType(0) {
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
