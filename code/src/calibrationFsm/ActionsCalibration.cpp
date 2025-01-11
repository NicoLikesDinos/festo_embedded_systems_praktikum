/*
 * ActionsCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "ActionsCalibration.h"
#include "../context/LightContext.h"

#define INITIAL_FACTOR_BELTCOUNT 1
#define REPEATING_TIMER_TIME_MS 100

ActionsCalibration::ActionsCalibration(DispatcherClient *handler, ContextCalibrationData *data, MotorContext *motor) {
	m_repeatingTimer = new Timer();
	m_handler = handler;
	m_data = data;
	m_motor = motor;
}


ActionsCalibration::~ActionsCalibration() {
	delete m_repeatingTimer;
}


void ActionsCalibration::setCalibrationData(ContextCalibrationData *data) {
	m_data = data;
}

void ActionsCalibration::writeNokCalibrationFile(){
	m_data->cnt_beltValues = 0;
	m_data->cnt_flatValues = 0;
	writeInvalidCalibrationData();
}


void ActionsCalibration::writeCalibrationFileOK(){
	calculateBeltCalibration();
	LOG("[ActionsCalibration]got through calculation")
	m_data->cnt_beltValues = 0;
	m_data->cnt_flatValues = 0;
	writeCalibrationData();
	m_motor->setSpeedFast(g_calibrationValues.factor);
}


void ActionsCalibration::calculateBeltCalibration(){
	//beltSpeedFactor
	{
		if(g_isFesto1){
			uint32_t beltCountFast = m_data->festo1FastStraight.lb3Detected - m_data->festo1FastStraight.lb1Free;
			uint32_t beltCountSlow = m_data->festo1SlowStraight.lb3Detected - m_data->festo1SlowStraight.lb1Free;
			LOG("[ActionsCalibration] beltCountFast" << beltCountFast)
			g_calibrationValues.factor = (INITIAL_FACTOR_BELTCOUNT * beltCountSlow * 1.0) / beltCountFast;
		}else{
			uint32_t beltCountFast = m_data->festo2FastStraight.lb3Detected - m_data->festo2FastStraight.lb1Free;
			uint32_t beltCountSlow = m_data->festo2SlowStraight.lb3Detected - m_data->festo2SlowStraight.lb1Free;
			LOG("[ActionsCalibration] beltCountFast: " << beltCountFast << "  lb3Free: " << m_data->festo2FastStraight.lb3Detected << "  lb1Free: " << m_data->festo2FastStraight.lb1Free)
			g_calibrationValues.factor = (INITIAL_FACTOR_BELTCOUNT * beltCountSlow * 1.0) / beltCountFast;
		}
	}

	// itemLength:
	if(g_isFesto1){
		g_calibrationValues.itemLength = (m_data->festo1SlowStraight.lb2Free - m_data->festo1SlowStraight.lb2Detected);
	}else{
		g_calibrationValues.itemLength = (m_data->festo2SlowStraight.lb2Free - m_data->festo2SlowStraight.lb2Detected);
	}
	LOG("[ActionsCalibration] itemLength: " << g_calibrationValues.itemLength)

	//LB1:
	if(g_isFesto1){
		g_calibrationValues.minDistAtLb1 = 0;
		g_calibrationValues.maxDistAtLb1 = 0;
		g_calibrationValues.minDistLeaveLb1 = 0;
		g_calibrationValues.maxDistLeaveLb1 = 0;
	}else{
		uint32_t slow = (m_data->festo2SlowStraight.lb1Detected - m_data->festo2SlowStraight.lb3F1Detected);
		uint32_t fast = static_cast<int>(((float)(m_data->festo2FastStraight.lb1Detected - m_data->festo2FastStraight.lb3F1Detected) * g_calibrationValues.factor));

		g_calibrationValues.maxDistAtLb1 = (slow <= fast) ? fast : slow;
		g_calibrationValues.minDistAtLb1 = (slow <= fast) ? slow : fast;

		slow = (m_data->festo2SlowStraight.lb1Free - m_data->festo2SlowStraight.lb3F1Detected);
		fast = static_cast<int>(((float)(m_data->festo2FastStraight.lb1Free - m_data->festo2FastStraight.lb3F1Detected) * g_calibrationValues.factor));

		g_calibrationValues.maxDistLeaveLb1 = (slow <= fast) ? fast : slow;
		g_calibrationValues.minDistLeaveLb1 = (slow <= fast) ? slow : fast;
	}

	//differenceRail
	if(g_isFesto1){
		uint32_t slowStraight = (m_data->festo1SlowStraight.lb2Detected - m_data->festo1SlowStraight.lb1Free);
		uint32_t fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.lb2Detected - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
		uint32_t slowSorting = (m_data->sortingSlow.lb2Detected - m_data->sortingSlow.lb1Free);
		uint32_t fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb2Detected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));

		uint32_t straight = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		uint32_t sorting = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

		g_calibrationValues.differenceRail = sorting - straight;
	}else{
		uint32_t slowStraight = (m_data->festo2SlowStraight.lb2Detected - m_data->festo2SlowStraight.lb1Free);
		uint32_t fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.lb2Detected - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
		uint32_t slowSorting = (m_data->sortingSlow.lb2Detected - m_data->sortingSlow.lb1Free);
		uint32_t fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb2Detected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));

		uint32_t straight = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		uint32_t sorting = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

		g_calibrationValues.differenceRail = sorting - straight;
	}

	//HeightSensor:
	{
		uint32_t slowStraight;
		uint32_t fastStraight;
		uint32_t slowSorting;
		uint32_t fastSorting;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.hsDetected - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.hsDetected - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.hsDetected - m_data->sortingSlow.lb1Free);
			fastSorting = ((m_data->sortingFast.hsDetected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor);
		}else{
			slowStraight = (m_data->festo2SlowStraight.hsDetected - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.hsDetected - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.hsDetected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.hsDetected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistAtHs = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistAtHs = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.hsFree - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.hsFree - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.hsDetected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.hsDetected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}else{
			slowStraight = (m_data->festo2SlowStraight.hsFree - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.hsFree - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.hsDetected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.hsDetected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistLeaveHs = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistLeaveHs = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

		if((g_calibrationValues.minDistLeaveHs - g_calibrationValues.minDistAtHs) < g_calibrationValues.itemLength ){
			LOG("[Calibration FSM]::calculateBeltCali : HeightSensor have to change minDistLeaveHs bc minDistAt: "<< g_calibrationValues.minDistAtHs << " minDistLeave: " << g_calibrationValues.minDistLeaveHs)
			g_calibrationValues.minDistLeaveHs = g_calibrationValues.minDistAtHs + g_calibrationValues.itemLength;
		}

		if((g_calibrationValues.maxDistLeaveHs - g_calibrationValues.maxDistAtHs) < g_calibrationValues.itemLength ){
			LOG("[Calibration FSM]::calculateBeltCali : HeightSensor have to change maxDistLeaveHs bc maxDistAt: "<< g_calibrationValues.maxDistAtHs << " maxDistLeave: " << g_calibrationValues.maxDistLeaveHs)
			g_calibrationValues.maxDistLeaveHs = g_calibrationValues.maxDistAtHs + g_calibrationValues.itemLength;
		}

	}

	//MetalSensor:
	{
		uint32_t slowStraight;
		uint32_t fastStraight;
		uint32_t slowSorting;
		uint32_t fastSorting;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.MetalDetected - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.MetalDetected - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.MetalDetected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.MetalDetected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}else{
			slowStraight = (m_data->festo2SlowStraight.MetalDetected - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.MetalDetected - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.MetalDetected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.MetalDetected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistAtMetal = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistAtMetal = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.MetalFree - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.MetalFree - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.MetalFree - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.MetalFree - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}else{
			slowStraight = (m_data->festo2SlowStraight.MetalFree - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.MetalFree - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.MetalFree - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.MetalFree - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistLeaveMetal = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistLeaveMetal = (slowSorting <= fastSorting) ? fastSorting : slowSorting;
	}

	//LB2:
	{
		uint32_t slowStraight;
		uint32_t fastStraight;
		uint32_t slowSorting;
		uint32_t fastSorting;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.lb2Detected - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.lb2Detected - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.lb2Detected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb2Detected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}else{
			slowStraight = (m_data->festo2SlowStraight.lb2Detected - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.lb2Detected - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.lb2Detected - m_data->sortingSlow.lb1Free);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb2Detected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistAtLb2 = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistAtLb2 = (slowSorting <= fastSorting) ? fastSorting : slowSorting;


		//duration of sorting in BeltCount:
		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.lb2Free - m_data->festo1SlowStraight.lb2Detected);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.lb2Free - m_data->festo1FastStraight.lb2Detected) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.lb2Free - m_data->sortingSlow.lb2Detected);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb2Free - m_data->sortingFast.lb2Detected) * g_calibrationValues.factor));
		}else{
			slowStraight = (m_data->festo2SlowStraight.lb2Free - m_data->festo2SlowStraight.lb2Detected);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.lb2Free - m_data->festo2FastStraight.lb2Detected) * g_calibrationValues.factor));
			slowSorting = (m_data->sortingSlow.lb2Free - m_data->sortingSlow.lb2Detected);
			fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb2Free - m_data->sortingFast.lb2Detected) * g_calibrationValues.factor));
		}
		uint32_t min = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		min = (min <= slowSorting) ? min : slowSorting;
		min = (min <= fastSorting) ? min : fastSorting;

		uint32_t max = (slowStraight <= fastStraight) ? fastStraight : slowStraight;
		max = (max <= slowSorting) ? slowSorting : max;
		max = (max <= fastSorting) ? fastSorting : max;

		g_calibrationValues.minDistLeaveLb2 = g_calibrationValues.minDistAtLb2 + min;
		g_calibrationValues.maxDistLeaveLb2 = g_calibrationValues.maxDistAtLb2 + max;
	}

	//LB3:
	{
		uint32_t slowStraight;
		uint32_t fastStraight;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.lb3Detected - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.lb3Detected - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
		}else{
			slowStraight = (m_data->festo2SlowStraight.lb3Detected - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo2FastStraight.lb3Detected - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistAtLb3 = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistAtLb3 = (slowStraight <= fastStraight) ? fastStraight : slowStraight;
		g_calibrationValues.maxDistAtLb3 += g_calibrationValues.differenceRail;

		if(g_isFesto1){
			slowStraight = (m_data->festo1SlowStraight.lb3Free - m_data->festo1SlowStraight.lb1Free);
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.lb3Free - m_data->festo1FastStraight.lb1Free) * g_calibrationValues.factor));
		}else{
			slowStraight = ((m_data->festo2SlowStraight.lb3Detected + g_calibrationValues.itemLength) - m_data->festo2SlowStraight.lb1Free);
			fastStraight = static_cast<int>((((float)(m_data->festo2FastStraight.lb3Detected + g_calibrationValues.itemLength) - m_data->festo2FastStraight.lb1Free) * g_calibrationValues.factor));
		}
		g_calibrationValues.minDistLeaveLb3 = (slowStraight <= fastStraight) ? slowStraight : fastStraight;
		g_calibrationValues.maxDistLeaveLb3 = (slowStraight <= fastStraight) ? fastStraight : slowStraight;
		g_calibrationValues.maxDistLeaveLb3 += g_calibrationValues.differenceRail;
	}

	//LB4:
	{
		uint32_t slowSorting;
		uint32_t fastSorting;

		slowSorting = (m_data->sortingSlow.lb4Detected - m_data->sortingSlow.lb1Free);
		fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb4Detected - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));

		g_calibrationValues.minDistAtLb4 = (slowSorting <= fastSorting) ? slowSorting : fastSorting;
		g_calibrationValues.minDistAtLb4 -= g_calibrationValues.differenceRail;
		g_calibrationValues.maxDistAtLb4 = (slowSorting <= fastSorting) ? fastSorting : slowSorting;



		slowSorting = (m_data->sortingSlow.lb4Free - m_data->sortingSlow.lb1Free);
		fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb4Free - m_data->sortingFast.lb1Free) * g_calibrationValues.factor));

		g_calibrationValues.minDistLeaveLb4 = (slowSorting <= fastSorting) ? slowSorting : fastSorting;
		g_calibrationValues.minDistLeaveLb4 -= g_calibrationValues.differenceRail;
		g_calibrationValues.maxDistLeaveLb4 = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

	}

	//minBeltcount for new Item:
	{
		uint32_t slowSorting;
		uint32_t fastSorting;
		uint32_t greater;

		slowSorting = (m_data->sortingSlow.lb4Detected - m_data->sortingSlow.lb2Detected);
		fastSorting = static_cast<int>(((float)(m_data->sortingFast.lb4Detected - m_data->sortingFast.lb2Detected) * g_calibrationValues.factor));
		greater = (slowSorting <= fastSorting) ? fastSorting : slowSorting;

		g_calibrationValues.minBeltCountF1NextItem = (greater <= g_calibrationValues.differenceRail) ? g_calibrationValues.differenceRail : greater;

		uint32_t slowStraight;
		uint32_t fastStraight;
		if(g_isFesto1){
			slowStraight = m_data->festo1SlowStraight.lb1F2Free - m_data->festo1SlowStraight.lb3Detected;
			fastStraight = static_cast<int>(((float)(m_data->festo1FastStraight.lb1F2Free - m_data->festo1FastStraight.lb3Detected) * g_calibrationValues.factor));
			greater = (slowStraight <= fastStraight) ? fastStraight : slowStraight;
			g_calibrationValues.minBeltCountF1NextItem = (greater <= g_calibrationValues.minBeltCountF1NextItem) ? g_calibrationValues.minBeltCountF1NextItem : greater;
		}


	}
}

void ActionsCalibration::pusherFlipperCali(){
	m_handler->sendEvent(CALIBRATE_FLIPPER,0);
}


void ActionsCalibration::signalCalibrationWaiting(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_CALIBRATION_SYNCING);
}


void ActionsCalibration::signalCalibrationDoing(){
	m_handler->sendEvent(SET_LIGHT, LIGHT_CALIBRATION_RUNNING);
}


void ActionsCalibration::requestUnfilteredHeightValues(){
	m_handler->sendEvent(HS_RAW_DATA_MODE, 1);
}


void ActionsCalibration::requestFilteredHeightValues(){
	m_handler->sendEvent(HS_RAW_DATA_MODE, 0);
}


bool ActionsCalibration::processBeltSample(uint32_t val){
	if(m_data->cnt_beltValues == 0){
		m_data->m_heightBelt = 0;
	}
	if(m_data->cnt_beltValues < 100){
		m_data->cnt_beltValues += 1;
		m_data->m_heightBelt += val;
		//m_data->m_heightBelt = m_data->m_heightBelt + (int) ( (1.0/ (double)m_data->cnt_beltValues) * (val - (int) m_data->m_heightBelt));
	}else if(m_data->cnt_beltValues == 100){
		m_data->m_heightBelt = m_data->m_heightBelt / 100;
		m_data->cnt_beltValues += 1;
	}
	return (m_data->cnt_beltValues <= 100);
}


bool ActionsCalibration::processItemSample(uint32_t val){
	if(m_data->cnt_flatValues == 0){
		m_data->m_heightFlat = 0;
	}
	if(m_data->cnt_flatValues < 100){
		m_data->cnt_flatValues += 1;
		m_data->m_heightFlat += val;
		//m_data->m_heightFlat = m_data->m_heightFlat + (int) ( (1.0/ (double)m_data->cnt_beltValues) * (val - (int) m_data->m_heightFlat));
	}else if(m_data->cnt_flatValues == 100){
		m_data->m_heightFlat = m_data->m_heightFlat / 100;
		m_data->cnt_flatValues += 1;
	}
	return (m_data->cnt_flatValues <= 100);
}


void ActionsCalibration::calibrateHeightSensorBelt(){
	g_calibrationValues.beltHeight = m_data->m_heightBelt;
}


void ActionsCalibration::calibrateHeightSensorItem(){
	g_calibrationValues.itemHeight = m_data->m_heightFlat;
	g_calibrationValues.digitPerMillimeter = (g_calibrationValues.beltHeight-g_calibrationValues.itemHeight)/21;
	LOG("[ActionsCalibration] calibrateHeightSensorBelt belt: " << g_calibrationValues.beltHeight << "  item: " << g_calibrationValues.itemHeight << "digit/mm: "<< g_calibrationValues.digitPerMillimeter)
}


void ActionsCalibration::setRepeatingTimer(){
	int coidHandler = m_handler->m_coid;
	m_repeatingTimer->set(coidHandler, REPEATING_TIMER_TIME_MS, REPEATING_TIMER_TIME_MS, STD_TIMER_EXPIRED, 0);
}


void ActionsCalibration::stopRepeatingTimer(){
	m_repeatingTimer->stop();
}


void ActionsCalibration::send(int event, int value){
	m_handler->sendEvent(event, value);
}


void ActionsCalibration::motorFast(){
	m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::FAST));
	//m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage::FAST);
}


void ActionsCalibration::motorSlow(){
	m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::SLOW));
	//m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage::SLOW);
}


void ActionsCalibration::motorStop(){
	m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::STOP));
	//m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage::STOP);
}


void ActionsCalibration::motorUnregister(){
	m_handler->sendEvent(REQUEST_BELT_SPEED, BeltSpeedMessage(g_calibrationFsmId,BeltSpeedMessage::UNREGISTER));
}


void ActionsCalibration::letItemPass(){
	m_handler->sendEvent(SORTER, 1);
}


void ActionsCalibration::sortItemOut(){
	m_handler->sendEvent(SORTER, 0);
	LOG("[ActionsCalibration] ::sortItemOut --  Sorter 0")
}




void ActionsCalibration::initBeltFactors(){
	m_motor->setSpeedFast(INITIAL_FACTOR_BELTCOUNT);
	m_motor->setSpeedSlow(INITIAL_FACTOR_BELTCOUNT);
	m_data->festo1FastStraight = {};
	m_data->festo1SlowStraight = {};
	m_data->festo2FastStraight = {};
	m_data->festo2SlowStraight = {};
	m_data->sortingFast = {};
	m_data->sortingSlow = {};
}




void ActionsCalibration::handleBinarySensor(uint32_t val, uint32_t* pointerDetected, uint32_t* pointerFree){
	if(val == 1){
		if(*pointerDetected == 0){
			*pointerDetected = m_motor->getBeltCount();
			LOG("[ActionsCalibration::handleBinarySensor] val 1: beltcount "<< *pointerDetected)
		}
	}else if(val == 0){
		if(*pointerFree == 0){
			*pointerFree = m_motor->getBeltCount();
			LOG("[ActionsCalibration::handleBinarySensor] val 0: beltcount "<< *pointerFree)
		}
	}
}


void ActionsCalibration::handleHeightSensor(uint32_t val, uint32_t* pointerDetected, uint32_t* pointerFree){
	if(isInToleranceAbs<uint32_t>(val, g_calibrationValues.beltHeight, 150, 150)){
		if((*pointerDetected != 0) && (*pointerFree == 0)){
			*pointerFree = m_motor->getBeltCount();
			LOG("[ActionsCalibration::handleHeightSensor] free: beltcount "<< *pointerFree)
		}
	}else if(! isInToleranceAbs<uint32_t>(val, g_calibrationValues.beltHeight, 150, 150)){
		if(*pointerDetected == 0){
			*pointerDetected = m_motor->getBeltCount();
			LOG("[ActionsCalibration::handleHeightSensor] detected: beltcount "<< *pointerDetected)
		}
	}
	LOG("[ActionsCalibration]::handleHeightSensor got Height Value: "<< val)
}



void ActionsCalibration::handleFastLightBarrier1(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1FastStraight.lb1Detected, &m_data->festo1FastStraight.lb1Free);
	}else{
		handleBinarySensor(val, &m_data->festo2FastStraight.lb1Detected, &m_data->festo2FastStraight.lb1Free);
	}
}


void ActionsCalibration::handleFastHeightSample(uint32_t val){
	if(g_isFesto1){
		handleHeightSensor(val, &m_data->festo1FastStraight.hsDetected, &m_data->festo1FastStraight.hsFree);
	}else{
		handleHeightSensor(val, &m_data->festo2FastStraight.hsDetected, &m_data->festo2FastStraight.hsFree);
	}
}


void ActionsCalibration::handleFastLightBarrier2(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1FastStraight.lb2Detected, &m_data->festo1FastStraight.lb2Free);
	}else{
		handleBinarySensor(val, &m_data->festo2FastStraight.lb2Detected, &m_data->festo2FastStraight.lb2Free);
	}
}


void ActionsCalibration::handleFastMetal(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1FastStraight.MetalDetected, &m_data->festo1FastStraight.MetalFree);
	}else{
		handleBinarySensor(val, &m_data->festo2FastStraight.MetalDetected, &m_data->festo2FastStraight.MetalFree);
	}
}


void ActionsCalibration::handleFastLightBarrier3(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1FastStraight.lb3Detected, &m_data->festo1FastStraight.lb3Free);
	}else{
		handleBinarySensor(val, &m_data->festo2FastStraight.lb3Detected, &m_data->festo2FastStraight.lb3Free);
	}
}


void ActionsCalibration::handleFastExtLightBarrier1(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1FastStraight.lb1F2Detected, &m_data->festo1FastStraight.lb1F2Free);
	}
}


void ActionsCalibration::handleFastExtLightBarrier3(uint32_t val){
	if(g_isFesto2){
		handleBinarySensor(val, &m_data->festo2FastStraight.lb3F1Detected, &m_data->festo2FastStraight.lb3F1Free);
	}
}





void ActionsCalibration::handleSlowLightBarrier1(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1SlowStraight.lb1Detected, &m_data->festo1SlowStraight.lb1Free);
	}else{
		handleBinarySensor(val, &m_data->festo2SlowStraight.lb1Detected, &m_data->festo2SlowStraight.lb1Free);
	}
}


void ActionsCalibration::handleSlowHeightSample(uint32_t val){
	if(g_isFesto1){
		handleHeightSensor(val, &m_data->festo1SlowStraight.hsDetected, &m_data->festo1SlowStraight.hsFree);
	}else{
		handleHeightSensor(val, &m_data->festo2SlowStraight.hsDetected, &m_data->festo2SlowStraight.hsFree);
	}
}


void ActionsCalibration::handleSlowLightBarrier2(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1SlowStraight.lb2Detected, &m_data->festo1SlowStraight.lb2Free);
	}else{
		handleBinarySensor(val, &m_data->festo2SlowStraight.lb2Detected, &m_data->festo2SlowStraight.lb2Free);
	}
}


void ActionsCalibration::handleSlowMetal(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1SlowStraight.MetalDetected, &m_data->festo1SlowStraight.MetalFree);
	}else{
		handleBinarySensor(val, &m_data->festo2SlowStraight.MetalDetected, &m_data->festo2SlowStraight.MetalFree);
	}
}


void ActionsCalibration::handleSlowLightBarrier3(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1SlowStraight.lb3Detected, &m_data->festo1SlowStraight.lb3Free);
	}else{
		handleBinarySensor(val, &m_data->festo2SlowStraight.lb3Detected, &m_data->festo2SlowStraight.lb3Free);
	}
}


void ActionsCalibration::handleSlowExtLightBarrier1(uint32_t val){
	if(g_isFesto1){
		handleBinarySensor(val, &m_data->festo1SlowStraight.lb1F2Detected, &m_data->festo1SlowStraight.lb1F2Free);
	}
}


void ActionsCalibration::handleSlowExtLightBarrier3(uint32_t val){
	if(g_isFesto2){
		handleBinarySensor(val, &m_data->festo2SlowStraight.lb3F1Detected, &m_data->festo2SlowStraight.lb3F1Free);
	}
}




void ActionsCalibration::handleFastSortingLightBarrier1(uint32_t val){
	handleBinarySensor(val, &m_data->sortingFast.lb1Detected, &m_data->sortingFast.lb1Free);
}


void ActionsCalibration::handleFastSortingHeightSample(uint32_t val){
	handleHeightSensor(val, &m_data->sortingFast.hsDetected, &m_data->sortingFast.hsFree);
}


void ActionsCalibration::handleFastSortingLightBarrier2(uint32_t val){
	handleBinarySensor(val, &m_data->sortingFast.lb2Detected, &m_data->sortingFast.lb2Free);
}


void ActionsCalibration::handleFastSortingMetal(uint32_t val){
	handleBinarySensor(val, &m_data->sortingFast.MetalDetected, &m_data->sortingFast.MetalFree);
}


void ActionsCalibration::handleFastSortingLightBarrier4(uint32_t val){
	handleBinarySensor(val, &m_data->sortingFast.lb4Detected, &m_data->sortingFast.lb4Free);
}




void ActionsCalibration::handleSlowSortingLightBarrier1(uint32_t val){
	handleBinarySensor(val, &m_data->sortingSlow.lb1Detected, &m_data->sortingSlow.lb1Free);
}


void ActionsCalibration::handleSlowSortingHeightSample(uint32_t val){
	handleHeightSensor(val, &m_data->sortingSlow.hsDetected, &m_data->sortingSlow.hsFree);
}


void ActionsCalibration::handleSlowSortingLightBarrier2(uint32_t val){
	handleBinarySensor(val, &m_data->sortingSlow.lb2Detected, &m_data->sortingSlow.lb2Free);
}


void ActionsCalibration::handleSlowSortingMetal(uint32_t val){
	handleBinarySensor(val, &m_data->sortingSlow.MetalDetected, &m_data->sortingSlow.MetalFree);
}


void ActionsCalibration::handleSlowSortingLightBarrier4(uint32_t val){
	handleBinarySensor(val, &m_data->sortingSlow.lb4Detected, &m_data->sortingSlow.lb4Free);
}
