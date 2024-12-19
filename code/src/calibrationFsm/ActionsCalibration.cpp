/*
 * ActionsCalibration.cpp
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#include "ActionsCalibration.h"
#include "../context/LightContext.h"

#define INITIAL_FACTOR 1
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


void ActionsCalibration::writeNokCalibrationFile(){
	m_data->cnt_beltValues = 0;
	m_data->cnt_flatValues = 0;
	writeInvalidCalibrationData();
}


void ActionsCalibration::writeCalibrationFileOK(){
	//Todo: calculate calibration shit
	m_data->cnt_beltValues = 0;
	m_data->cnt_flatValues = 0;
	writeCalibrationData();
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
	if(m_data->cnt_beltValues <= 100){
		m_data->cnt_beltValues += 1;
		m_data->m_heightBelt = m_data->m_heightBelt + (int) ( (1.0/ (double)m_data->cnt_beltValues) * (val - (int) m_data->m_heightBelt));
	}
	return (m_data->cnt_beltValues < 100);
}


bool ActionsCalibration::processItemSample(uint32_t val){
	if(m_data->cnt_flatValues <= 100){
		m_data->cnt_beltValues += 1;
		m_data->m_heightFlat = m_data->m_heightFlat + (int) ( (1.0/ (double)m_data->cnt_beltValues) * (val - (int) m_data->m_heightFlat));
	}
	return (m_data->cnt_flatValues < 100);
}


void ActionsCalibration::calibrateHeightSensorBelt(){
	g_calibrationValues.beltHeight = m_data->m_heightBelt;
}


void ActionsCalibration::calibrateHeightSensorItem(){
	g_calibrationValues.itemHeight = m_data->m_heightFlat;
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
	m_handler->sendEvent(REQUEST_BELT_SPEED, FAST);
}


void ActionsCalibration::motorSlow(){
	m_handler->sendEvent(REQUEST_BELT_SPEED, SLOW);
}


void ActionsCalibration::motorStop(){
	m_handler->sendEvent(REQUEST_BELT_SPEED, STOP);
}


void ActionsCalibration::letItemPass(){
	m_handler->sendEvent(SORTER, 1);
}


void ActionsCalibration::sortItemOut(){
	m_handler->sendEvent(SORTER, 0);
}




void ActionsCalibration::initBeltFactors(){
	m_motor->setSpeedFast(INITIAL_FACTOR);
	m_motor->setSpeedSlow(INITIAL_FACTOR);
	m_data->festo1FastStraight = {};
	m_data->festo1SlowStraight = {};
	m_data->festo2FastStraight = {};
	m_data->festo2SlowStraight = {};
	m_data->sortingFast = {};
	m_data->sortingSlow = {};
}


void ActionsCalibration::handleFastLightBarrier1(uint32_t val){
	if(g_isFesto1){
		if(val == 1){
			if(m_data->festo1FastStraight.lb1Detected == 0){
				m_data->festo1FastStraight.lb1Detected = m_motor->getBeltCount();
			}
		}else if(val == 0){
			if(m_data->festo1FastStraight.lb1Free == 0){
				m_data->festo1FastStraight.lb1Free = m_motor->getBeltCount();
			}
		}
	}
}


void ActionsCalibration::handleFastHeightSample(uint32_t val){
	if(g_isFesto1){
		if(val == 1){
			if(m_data->festo1FastStraight.lb1Detected == g_calibrationValues.beltHeight){
				m_data->festo1FastStraight.lb1Detected = m_motor->getBeltCount();
			}
		}else if(val == 0){
			if(m_data->festo1FastStraight.lb1Free == 0){
				m_data->festo1FastStraight.lb1Free = m_motor->getBeltCount();
			}
		}
	}
}



