/*
 * ActionsItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "ActionsItem.h"


ActionsItem::ActionsItem(ContextClient *handler, MotorContext *motorContext) {
    m_handler = handler;
    m_motorContext = motorContext;
//    m_itemID = itemID;
}

ActionsItem::~ActionsItem() {
}

void ActionsItem::send(int event, int value) {
    m_handler->sendEvent(event, value);
}

void ActionsItem::registerAtLB1() {
    m_handler->subscribeContext("LB1");
}
void ActionsItem::unregisterAtLB1() {
    m_handler->unsubscribeContext("LB1");
}
void ActionsItem::registerAtLB3() {
    m_handler->subscribeContext("LB3");
}
void ActionsItem::unregisterAtLB3() {
    m_handler->unsubscribeContext("LB3");
}
void ActionsItem::registerAtLB4() {
    m_handler->subscribeContext("LB4");
}
void ActionsItem::unregisterAtLB4() {
    m_handler->unsubscribeContext("LB4");
}
void ActionsItem::registerAtMD() {
    m_handler->subscribeContext("MD");
}
void ActionsItem::unregisterAtMD() {
    m_handler->unsubscribeContext("MD");
}
void ActionsItem::registerAtHS() {
    m_handler->subscribeContext("HS");
}
void ActionsItem::unregisterAtHS() {
    m_handler->unsubscribeContext("HS");
}
void ActionsItem::moveFast(uint16_t itemID) {
    BeltSpeedMessage payload = {itemID, FAST};
    m_handler->sendEvent(REQUEST_BELT_SPEED, payload);
}
void ActionsItem::moveSlow(uint16_t itemID) {
    BeltSpeedMessage payload = {itemID, SLOW};
    m_handler->sendEvent(REQUEST_BELT_SPEED, payload);
}
void ActionsItem::unregisterAtMotor(uint16_t itemID) {
    BeltSpeedMessage payload = {itemID, UNREGISTER};
    m_handler->sendEvent(REQUEST_BELT_SPEED, payload);
}
void ActionsItem::setPotentialDistanceTimer() {


}
void ActionsItem::deletePotentialDistanceTimer() {
}
bool ActionsItem::checkPotentialDistance() {
	//todo: was sinnvolles schreiben
	return true;
}
void ActionsItem::enterMetalValue() {
}
void ActionsItem::timerEvent() {
}
void ActionsItem::addSample() {
}
bool ActionsItem::validateDistance() {
	return true;
}
void ActionsItem::initItem() {

}
void ActionsItem::unregisterFromAll() {

}
