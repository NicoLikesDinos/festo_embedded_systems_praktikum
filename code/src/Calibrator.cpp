/*
 * Calibrator.cpp
 *
 *  Created on: 07.12.2024
 *      Author: pfks9
 */

#include "Calibrator.h"
#include "global.h"
#include "MotorContext.h"
#include "LightContext.h"

#include <unistd.h>

#define ID_FOR_MOTOR 0xAAAA
#define SLEEPTIME 250000 //250 ms
#define EXPECTED_STRAIGHT_EVENTS 10
#define EXPECTED_SORTING_EVENTS 10

Calibrator::Calibrator() :
m_running(true), m_waitingForAnswer(false), m_cycle(0),
festo1Fast(0), festo1Slow(0), festo1FastSlide(0), festo1SlowSlide(0),
festo2Fast(0), festo2Slow(0), festo2FastSlide(0), festo2SlowSlide(0) {

	if(isFesto1){
		m_CalibratorThread = std::thread(&Calibrator::CalibrationRoutine, this);
	}else{
		m_CalibratorThread = std::thread(&Calibrator::CalibrationFesto2, this);
	}
}

Calibrator::~Calibrator() {
	kill();
	m_running = false;
	m_calibrationThread.join();

}


void Calibrator::CalibrationRoutine() {
	while (m_running) {
		DispatcherClient::Event event = listen();

		if (event.type == KILL_THREAD) {
			return;
		}

		if(event.type == CALIBRATION && event.value == 1){
			m_waitingForAnswer = true;
			m_syncCalibrationThread = std::thread(&Calibrator::syncCalibration(), this);
			sendEvent(SET_LIGHT,LIGHT_CALIBRATION_SYNCING);
		}
		if(event.type == EXT_CALIBRATION){
			m_waitingForAnswer = false;
			m_syncCalibrationThread.join();
			switch(m_cycle){
			case 0:
				sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo1Fast, MotorContext::FAST);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo2Fast, MotorContext::FAST);
				}

				m_getDataThread.join();
				m_cycle++;
				sendEvent(CALIBRATION, 1);
				break;
			case 1:
				sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo1Slow, MotorContext::SLOW);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo2Slow, MotorContext::SLOW);
				}
				m_getDataThread.join();
				m_cycle++;
				sendEvent(CALIBRATION, 1);
				break;
			case 2:
				sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo1FastSlide, MotorContext::FAST);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo2FastSlide, MotorContext::FAST);
				}
				m_getDataThread.join();
				m_cycle++;
				sendEvent(CALIBRATION, 1);
				break;
			case 3:
				sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo1SlowSlide, MotorContext::SLOW);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo2SlowSlide, MotorContext::SLOW);
				}
				m_getDataThread.join();
				evalCalibrationData();
				m_cycle = 0;
				break;
			}
		}
	}
}

void Calibrator::syncCalibration(){
	do{
		usleep(SLEEPTIME);
		sendEvent(EXT_CALIBRATION, 0);
	}while(m_waitingForAnswer);
}

void Calibrator::calibrationFesto1Straight(CalibrationFesto1 *calibrationData, MotorContext::BeltSpeed speed){
	int cnt = 0;
	MotorContext::BeltSpeedMessage beltSpeed = MotorContext::BeltSpeedMessage((uint16_t) ID_FOR_MOTOR, speed);
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);
	while(cnt < EXPECTED_STRAIGHT_EVENTS){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}

		switch(event.type){
		case LB1:
			if(event.value == 0){
				calibrationData->lb1Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb1Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB2:
			if(event.value == 0){
				calibrationData->lb2Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb2Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB3:
			if(event.value == 0){
				calibrationData->lb3Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb3Detected = MotorContext::getBeltCount();
			}
			sendEvent(EXT_LB3, event.value);
			cnt++;
			break;

		case HS_SAMPLE:
			if(event.value == 0){
				calibrationData->hsFree = MotorContext::getBeltCount();
			}else{
				calibrationData->hsDetected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case EXT_LB1:
			if(event.value == 0){
				calibrationData->lb1F2Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb1F2Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		default:
			printf("got unexpected event while Calibration!!");
		}

	}
}

void Calibrator::calibrationFesto1Sorting(CalibrationFesto1 *calibrationData, MotorContext::BeltSpeed){
	int cnt = 0;
	MotorContext::BeltSpeedMessage beltSpeed = MotorContext::BeltSpeedMessage((uint16_t) ID_FOR_MOTOR, speed);
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);
	while(cnt < EXPECTED_SORTING_EVENTS){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}

		switch(event.type){
		case LB1:
			if(event.value == 0){
				calibrationData->lb1Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb1Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB2:
			if(event.value == 0){
				calibrationData->lb2Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb2Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case METAL:
			if(event.value == 0){
				calibrationData->MetalFree = MotorContext::getBeltCount();
			}else{
				calibrationData->MetalDetected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case HS_SAMPLE:
			if(event.value == 0){
				calibrationData->hsFree = MotorContext::getBeltCount();
			}else{
				calibrationData->hsDetected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB4:
			if(event.value == 0){
				calibrationData->lb4Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb4Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		default:
			printf("got unexpected event while Calibration!!");
		}
	}
}

void Calibrator::calibrationFesto2Straight(CalibrationFesto1 *calibrationData, MotorContext::BeltSpeed){
	int cnt = 0;
	MotorContext::BeltSpeedMessage beltSpeed = MotorContext::BeltSpeedMessage((uint16_t) ID_FOR_MOTOR, speed);
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);
	while(cnt < EXPECTED_STRAIGHT_EVENTS){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}

		switch(event.type){
		case LB1:
			if(event.value == 0){
				calibrationData->lb1Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb1Detected = MotorContext::getBeltCount();
			}
			sendEvent(EXT_LB1, event.value);
			cnt++;
			break;

		case LB2:
			if(event.value == 0){
				calibrationData->lb2Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb2Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB3:
			if(event.value == 0){
				calibrationData->lb3Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb3Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case HS_SAMPLE:
			if(event.value == 0){
				calibrationData->hsFree = MotorContext::getBeltCount();
			}else{
				calibrationData->hsDetected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case EXT_LB3:
			if(event.value == 0){
				calibrationData->lb3F1Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb3F1Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		default:
			printf("got unexpected event while Calibration!!");
		}

	}
}

void Calibrator::calibrationFesto2Sorting(CalibrationFesto1 *calibrationData, MotorContext::BeltSpeed){
	int cnt = 0;
	MotorContext::BeltSpeedMessage beltSpeed = MotorContext::BeltSpeedMessage((uint16_t) ID_FOR_MOTOR, speed);
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);
	while(cnt < EXPECTED_SORTING_EVENTS){
		DispatcherClient::Event event = listen();

		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}

		switch(event.type){
		case LB1:
			if(event.value == 0){
				calibrationData->lb1Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb1Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB2:
			if(event.value == 0){
				calibrationData->lb2Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb2Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case METAL:
			if(event.value == 0){
				calibrationData->MetalFree = MotorContext::getBeltCount();
			}else{
				calibrationData->MetalDetected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case HS_SAMPLE:
			if(event.value == 0){
				calibrationData->hsFree = MotorContext::getBeltCount();
			}else{
				calibrationData->hsDetected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		case LB4:
			if(event.value == 0){
				calibrationData->lb4Free = MotorContext::getBeltCount();
			}else{
				calibrationData->lb4Detected = MotorContext::getBeltCount();
			}
			cnt++;
			break;

		default:
			printf("got unexpected event while Calibration!!");
		}
	}
}

void Calibrator::evalCalibrationData(){
	//ToDo
}
