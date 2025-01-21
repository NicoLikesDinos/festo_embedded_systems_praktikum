/*
 * ActionsItem.cpp
 *
 *  Created on: 06.12.2024
 *      Author: LH
 */

#include "ActionsItem.h"
#include <math.h>
//#include <string>

ActionsItem::ActionsItem(ContextClient *handler, MotorContext *motorContext) {
    m_handler = handler;
    m_motorContext = motorContext;
    m_potentialDistanceTimer = new Timer();
    m_inSensorTimer = new Timer();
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
    m_handler->subscribeContext("LB2");
}
void ActionsItem::unregisterAtMD() {
    m_handler->unsubscribeContext("MD");
    m_handler->unsubscribeContext("LB2");

}
void ActionsItem::registerAtHS() {
    m_handler->subscribeContext("HS");
}
void ActionsItem::unregisterAtHS() {
    m_handler->unsubscribeContext("HS");
}
void ActionsItem::moveFast(uint16_t itemID) {
    BeltSpeedMessage payload = {itemID, BeltSpeedMessage::FAST};
    m_handler->sendEvent(REQUEST_BELT_SPEED, payload);
}
void ActionsItem::moveSlow(uint16_t itemID) {
    BeltSpeedMessage payload = {itemID, BeltSpeedMessage::SLOW};
    m_handler->sendEvent(REQUEST_BELT_SPEED, payload);
}
void ActionsItem::unregisterAtMotor(uint16_t itemID) {
    BeltSpeedMessage payload = {itemID, BeltSpeedMessage::UNREGISTER};
    m_handler->sendEvent(REQUEST_BELT_SPEED, payload);
}
void ActionsItem::setPotentialDistanceTimer(ContextItemData *data, uint32_t maxDistAtNextSensor) {
	int currentPosition = m_motorContext->getBeltCount() - data->m_startBeltCount;

	//LOG("[ActionsItem::setPotentialDistanceTimer] currentPosition: " << currentPosition)

	maxDistAtNextSensor = maxDistAtNextSensor + (g_calibrationValues.itemLength);

	//LOG("[ActionsItem::setPotentialDistanceTimer] maxDistAtNextSensor: " << maxDistAtNextSensor)

	int beltCountToNextSensor = maxDistAtNextSensor - currentPosition;

	//LOG("[ActionsItem::setPotentialDistanceTimer] beltCountToNextSensor: " << beltCountToNextSensor)

	//LOG("[ActionsItem::setPotentialDistanceTimer] beltCountToNextSensor: " << beltCountToNextSensor)
	if(beltCountToNextSensor > 0){
	uint32_t time = m_motorContext->beltCountToMSEstimate(beltCountToNextSensor);

	//LOG("[ActionsItem::setPotentialDistanceTimer] time for Sensor in MS: " << time)
	m_potentialDistanceTimer->stop();
	m_potentialDistanceTimer->set(m_handler->m_coid, time,-1, STD_TIMER_EXPIRED, 0);
	} else {
		m_potentialDistanceTimer->set(m_handler->m_coid, 1,-1, STD_TIMER_EXPIRED, 0);

	}
}
void ActionsItem::deletePotentialDistanceTimer() {
	m_potentialDistanceTimer->stop();
}
bool ActionsItem::checkPotentialDistance(ContextItemData *data, uint32_t maxDistAtNextSensor){
	maxDistAtNextSensor = maxDistAtNextSensor + (g_calibrationValues.itemLength );
	if(m_motorContext->getBeltCount() - data->m_startBeltCount > maxDistAtNextSensor){
		LOG("[ActionsItem]::checkPotentialDistance: false")
		return false;
	}else {
		return true;
	}
}
void ActionsItem::enterMetalValue(ContextItemData *data) {
	data->m_metalValue = true;
	data->m_itemType = evalItemType(data->m_heightSensorSamples, data->m_metalValue);
	LOG("[ActionsItem] enterMetalValue Type now: "<< data->m_itemType)
}
void ActionsItem::addSample(ContextItemData *data, uint32_t val) {
	data->m_heightSensorSamples.push_back(val);
}
bool ActionsItem::validateDistance(ContextItemData *data, uint32_t minDistAtNextSensor) {
	uint32_t beltCount = m_motorContext->getBeltCount();
	minDistAtNextSensor = minDistAtNextSensor - (g_calibrationValues.itemLength / 2) ;
	LOG("ActionsItem::validateDistance currentBeltCount; " << beltCount)
	LOG("ActionsItem::validateDistance minDistAtNextSensor: " << minDistAtNextSensor)

	if(beltCount - data->m_startBeltCount <= minDistAtNextSensor){
		return false;
	}else{
		return true;
	}
}
void ActionsItem::initItem(ContextItemData *data) {
	data->m_startBeltCount = m_motorContext->getBeltCount();
}
void ActionsItem::unregisterFromAll(uint16_t itemID) {
	LOG("[ActionsItem] unregisterFromAll ItemId: " << itemID)
	unregisterAtMotor(itemID);
	m_handler->unsubscribeAllContexts();
}
void ActionsItem::evalType(ContextItemData *data){
	data->m_itemType = evalItemType(data->m_heightSensorSamples, data->m_metalValue);
	uint32_t avereageHight = 0;
	for(auto val : data->m_heightSensorSamples){
		avereageHight += abs(g_calibrationValues.beltHeight - val);
	}
	data->m_height = (uint8_t)((avereageHight / data->m_heightSensorSamples.size()) / g_calibrationValues.digitPerMillimeter);
	LOG("[AtcionsItem] validateType Type: " << data->m_itemType);
	LOG("[AtcionsItem] avgHeight: " << (int)data->m_height);

}
void ActionsItem::validatedType(ContextItemData *data){
	if(g_isFesto1){
		data->m_itemTypeValidated = data->m_itemType;
		LOG("[AtcionsItem] validateType Type: " << data->m_itemTypeValidated);

	} else {
		if(data->m_itemType==data->m_itemTypeFestoOne){
			data->m_itemTypeValidated = data->m_itemType;
		} else {
			if(data->m_itemType <= 7){
				if((data->m_itemType + data->m_itemTypeFestoOne) % 2 == 0){
					data->m_itemTypeValidated = (data->m_itemType % 2 == 0 ? ItemPayload::ITEM_TYPE_MISMATCH_BINARY_EVEN : ItemPayload::ITEM_TYPE_MISMATCH_BINARY_ODD);
					data->m_itemType = (data->m_itemType % 2 == 0 ? ItemPayload::ITEM_TYPE_MISMATCH_BINARY_EVEN : ItemPayload::ITEM_TYPE_MISMATCH_BINARY_ODD);

				}else {
					data->m_itemTypeValidated = ItemPayload::ITEM_TYPE_MISMATCH_BINARY;
					data->m_itemType = ItemPayload::ITEM_TYPE_MISMATCH_BINARY;
				}
			} else {
				data->m_itemTypeValidated = ItemPayload::ITEM_TYPE_MISMATCH;
				data->m_itemType = ItemPayload::ITEM_TYPE_MISMATCH;

			}
		}
	}
}
void ActionsItem::setBeltCountInSensor(ContextItemData *data){
	data->m_startBeltCountInSensor = m_motorContext->getBeltCount();
}
void ActionsItem::setInSensorTimer(ContextItemData *data){

	int time = (data->m_startBeltCountInSensor+(g_calibrationValues.itemLength*2)) - m_motorContext->getBeltCount();
	time = time * 12;
	time = time / 10;
	time = m_motorContext->beltCountToMSEstimate(time);
	//LOG("[ActionsItem] Time for inSensorTimer in ms: " << time);

	if(time > 0){
		m_inSensorTimer->set(m_handler->m_coid, time,-1, IN_SENSOR_TIMER, 0);
	} else {
		m_inSensorTimer->set(m_handler->m_coid, 1,-1, IN_SENSOR_TIMER, 0);
	}

}
void ActionsItem::deleteInSensorTimer(){
	m_inSensorTimer->stop();
}
bool ActionsItem::checkInSensorDistance(ContextItemData *data){
	//LOG("[ActionsItem] checkInSensorDistance BeltCount: " << m_motorContext->getBeltCount());
	//LOG("[ActionsItem] checkInSensorDistance StartBeltCount + ItemLenght: " <<data->m_startBeltCountInSensor + g_calibrationValues.itemLength);
	uint32_t currentBeltCount =m_motorContext->getBeltCount();
	if(currentBeltCount >  data->m_startBeltCountInSensor + (g_calibrationValues.itemLength*2)){
		//LOG("[ActionsItem] checkInSensorDistance: false")
		return false;
	} else {
	//	LOG("[ActionsItem] checkInSensorDistance: true")
		return true;
	}
}

bool ActionsItem::checkTooHigh(uint32_t value, ContextItemData *data){
	if(((g_calibrationValues.beltHeight - value) / g_calibrationValues.digitPerMillimeter) > 40){
		LOG("Item height in mm: " << (g_calibrationValues.beltHeight - value) / g_calibrationValues.digitPerMillimeter);
		ErrorPayload error;
		error.itemID = data->m_itemId;
		error.position = ErrorPayload::HEIGHT_SENSOR;
		send(ERROR_TOO_HIGH, error);
		ItemPayload itemPayload =  ItemPayload(data->m_itemId, data->m_itemType, data->m_height);
		send(LEAVING_MSG, itemPayload);
		return true;
	}else{
		return false;
	}
}
