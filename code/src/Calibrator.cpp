/*
 * Calibrator.cpp
 *
 *  Created on: 07.12.2024
 *      Author: pfks9
 *
 *      not to be used, some ideas can be taken from here but don't use this class!!!
 */

#include "Calibrator.h"
#include "global.h"
#include "util.h"
#include "context/LightContext.h"

#include <unistd.h>
#include <stdint.h>
#include <vector>

#define FACTOR_BELTCOUNT 2
//#define ID_FOR_MOTOR 0xAAAA
#define SLEEPTIME 250000 //250 ms
#define EXPECTED_STRAIGHT_EVENTS 0x3FF
#define EXPECTED_SORTING_EVENTS 0x3FF
#define TOLLERANCE_TRANSITION_PERCENT 20

Calibrator::Calibrator(MotorContext *motorContext) :
m_running(true), m_waitingForAnswer(false), m_cycle(0), m_beltHeight(0), m_itemHeight(0), m_digitPerMillimeter(0), m_motorContext(motorContext)/*,
festo1Fast(0), festo1Slow(0), festo1FastSlide(0), festo1SlowSlide(0),
festo2Fast(0), festo2Slow(0), festo2FastSlide(0), festo2SlowSlide(0)*/ {


	m_calibrationThread = std::thread(&Calibrator::CalibrationRoutine, this);
}

Calibrator::~Calibrator() {
	kill();
	m_running = false;
	m_calibrationThread.join();

}


void Calibrator::CalibrationRoutine() {
	LOG("XXX[Calibrator]XXX calibrator created even though shouldn't please change code!!! XXXXXXX")
	subscribeEvents();
	m_motorContext->setSpeedFast(FACTOR_BELTCOUNT);
	m_motorContext->setSpeedSlow(FACTOR_BELTCOUNT);
	bool fast = false;
	bool slide = false;
	bool last = false;

	while (m_running) {
		DispatcherClient::Event event = listen();
		LOG("[Calibrator] received event: "<< (int)event.type << " with val: " << (int)event.value)
		if (event.type == KILL_THREAD) {
			return;
		}

		if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			continue;
		}

		if(event.type == CALIBRATION && event.value == 1){
			m_waitingForAnswer = true;
			m_syncCalibrationThread = std::thread(&Calibrator::syncCalibration, this);
			LOG("[CALIBRATOR] --- sync started")
			//sendEvent(SET_LIGHT,LIGHT_CALIBRATION_SYNCING);
		}
		if((event.type == EXT_CALIBRATION) && m_waitingForAnswer){
			m_waitingForAnswer = false;
			if(m_syncCalibrationThread.joinable()){
				m_syncCalibrationThread.join();
			}
			switch(m_cycle){
			case 0:
				writeInvalidCalibrationData();

				//heightCalibration();
				//TODO: muss wieder rein ^^

				fast = true;
				slide = false;
				last = false;
				routineSubs(fast, slide, last);
				/*
				//sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo1Fast, MotorContext::FAST);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFesto2Straight, this, &festo2Fast, MotorContext::FAST);
				}

				m_getDataThread.join();
				m_cycle++;
				sendEvent(CALIBRATION, 1);
				*/
				break;
			case 1:
				fast = false;
				slide = false;
				last = false;
				routineSubs(fast, slide, last);
				/*
				//sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFesto1Straight, this, &festo1Slow, MotorContext::SLOW);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFesto2Straight, this, &festo2Slow, MotorContext::SLOW);
				}
				m_getDataThread.join();
				m_cycle++;
				sendEvent(CALIBRATION, 1);
				*/
				break;
			case 2:
				fast = true;
				slide = true;
				last = false;
				routineSubs(fast, slide, last);
				/*
				//sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFestoSorting, this, &festo1FastSlide, MotorContext::FAST);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFestoSorting, this, &festo2FastSlide, MotorContext::FAST);
				}
				m_getDataThread.join();
				m_cycle++;
				sendEvent(CALIBRATION, 1);
				*/
				break;
			case 3:
				fast = false;
				slide = true;
				last = true;
				routineSubs(fast, slide, last);
				/*
				//sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
				if(isFesto1){
					m_getDataThread = std::thread(&Calibrator::calibrationFestoSorting, this, &festo1SlowSlide, MotorContext::SLOW);
				}else{
					m_getDataThread = std::thread(&Calibrator::calibrationFestoSorting, this, &festo2SlowSlide, MotorContext::SLOW);
				}
				m_getDataThread.join();
				evalCalibrationData();
				m_cycle = 0;
				sendEvent(CALIBRATION, 0);
				*/
				break;
			}
		}
	}
}

void Calibrator::routineSubs(bool fast, bool slide, bool last){
	//sendEvent(SET_LIGHT,LIGHT_CALIBRATION_RUNNING);
	if(g_isFesto1){
		if(fast){
			if(slide){
				calibrationFestoSorting(&festo1FastSlide, BeltSpeedMessage::FAST); // slide && fast
			}else{
				calibrationFesto1Straight(&festo1Fast, BeltSpeedMessage::FAST); // not slide && fast
			}
		}else{
			if(slide){
				calibrationFestoSorting(&festo1SlowSlide, BeltSpeedMessage::SLOW); // slide && slow
			}else{
				calibrationFesto1Straight(&festo1Slow, BeltSpeedMessage::SLOW); // not slide && slow
			}
		}
	}else{ //festo2
		if(fast){
			if(slide){
				calibrationFestoSorting(&festo2FastSlide, BeltSpeedMessage::FAST); // slide && fast
			}else{
				calibrationFesto2Straight(&festo2Fast, BeltSpeedMessage::FAST); // not slide && fast
			}
		}else{
			if(slide){
				calibrationFestoSorting(&festo2SlowSlide, BeltSpeedMessage::SLOW); // slide && slow
			}else{
				calibrationFesto2Straight(&festo2Slow, BeltSpeedMessage::SLOW); // not slide && slow
			}
		}
	}
	if(last){
		m_cycle = 0;
		evalCalibrationData();
		sendEvent(CALIBRATION, 0);
	}else{
		m_cycle++;
		sendEvent(CALIBRATION, 1);
	}

}

void Calibrator::syncCalibration(){
	do{
		usleep(SLEEPTIME);
		sendEvent(EXT_CALIBRATION, 0);
	}while(m_waitingForAnswer);
}

void Calibrator::subscribeEvents(){
	for(int ev: eventsToSubscribeCalibrator){
		subscribe(ev);
		LOG("[Calibrator] sub on " << (int)ev)
	}
}

void Calibrator::calibrationFesto1Straight(CalibrationFesto1Straight *calibrationData, BeltSpeedMessage::BeltSpeed speed){
	uint32_t flags = 0;
	bool estop = false;
	BeltSpeedMessage beltSpeed = {g_calibrationFsmId, speed};
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);

	while((flags != EXPECTED_STRAIGHT_EVENTS) && !estop){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			estop = true;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}

		switch(event.type){
		case LB1:
			if((event.value == 0) && ((flags & (0x1 << ST1_LB1_FREE)) == 0 )){
				calibrationData->lb1Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_LB1_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST1_LB1_DETECTED)) == 0 )){
				calibrationData->lb1Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_LB1_DETECTED);
			}
			break;

		case LB2:
			if((event.value == 0) && ((flags & (0x1 << ST1_LB2_FREE)) == 0 )){
				calibrationData->lb2Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_LB2_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST1_LB2_DETECTED)) == 0 )){
				//Todo: send(letItemPass)
				calibrationData->lb2Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_LB2_DETECTED);
			}
			break;

		case LB3:
			if((event.value == 0) && ((flags & (0x1 << ST1_LB3_FREE)) == 0 )){
				calibrationData->lb3Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_LB3_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST1_LB3_DETECTED)) == 0 )){
				calibrationData->lb3Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_LB3_DETECTED);
			}
			sendEvent(EXT_LB3, event.value);
			break;

		case HS_SAMPLE:
			if((event.value == 0) && ((flags & (0x1 << ST1_HS_FREE)) == 0 )){
				calibrationData->hsFree = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_HS_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST1_HS_DETECTED)) == 0 )){
				calibrationData->hsDetected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_HS_DETECTED);
			}
			break;

		case EXT_LB1:
			if((event.value == 0) && ((flags & (0x1 << ST1_EXT_LB1_FREE)) == 0 )){
				calibrationData->lb1F2Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_EXT_LB1_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST1_EXT_LB1_DETECTED)) == 0 )){
				calibrationData->lb1F2Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST1_EXT_LB1_DETECTED);
			}
			break;

		default:
			printf("got unexpected event while Calibration!!");
		}

	}
}


void Calibrator::calibrationFesto2Straight(CalibrationFesto2Straight *calibrationData, BeltSpeedMessage::BeltSpeed speed){
	uint32_t flags = 0;
	bool estop = false;
	BeltSpeedMessage beltSpeed = {g_calibrationFsmId, speed};
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);

	while((flags != EXPECTED_STRAIGHT_EVENTS) && !estop){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			estop = true;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}

		switch(event.type){
		case LB1:
			if((event.value == 0) && ((flags & (0x1 << ST2_LB1_FREE)) == 0 )){
				calibrationData->lb1Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_LB1_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST2_LB1_DETECTED)) == 0 )){
				calibrationData->lb1Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_LB1_DETECTED);
			}
			sendEvent(EXT_LB1, event.value);
			break;

		case LB2:
			if((event.value == 0) && ((flags & (0x1 << ST2_LB2_FREE)) == 0 )){
				calibrationData->lb2Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_LB2_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST2_LB2_DETECTED)) == 0 )){
				//Todo: send(letItemPass)
				calibrationData->lb2Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_LB2_DETECTED);
			}
			break;

		case LB3:
			if((event.value == 0) && ((flags & (0x1 << ST2_LB3_FREE)) == 0 )){
				calibrationData->lb3Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_LB3_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST2_LB3_DETECTED)) == 0 )){
				calibrationData->lb3Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_LB3_DETECTED);
			}
			break;

		case HS_SAMPLE:
			if((event.value == 0) && ((flags & (0x1 << ST2_HS_FREE)) == 0 )){
				calibrationData->hsFree = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_HS_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST2_HS_DETECTED)) == 0 )){
				calibrationData->hsDetected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_HS_DETECTED);
			}
			break;

		case EXT_LB3:
			if((event.value == 0) && ((flags & (0x1 << ST2_EXT_LB3_FREE)) == 0 )){
				calibrationData->lb3F1Free = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_EXT_LB3_FREE);
			}else if ((event.value == 1) && ((flags & (0x1 << ST2_EXT_LB3_DETECTED)) == 0 )){
				calibrationData->lb3F1Detected = m_motorContext->getBeltCount();
				flags |= (0x1 << ST2_EXT_LB3_DETECTED);
			}
			break;

		default:
			printf("got unexpected event while Calibration!!");
		}

	}
}


void Calibrator::calibrationFestoSorting(CalibrationFestoSorting *calibrationData, BeltSpeedMessage::BeltSpeed speed){
	uint32_t flags = EXPECTED_SORTING_EVENTS;
	bool estop = false;
	BeltSpeedMessage beltSpeed {g_calibrationFsmId, speed};
	sendEvent(REQUEST_BELT_SPEED, beltSpeed);

	while((flags != 0) && !estop){
		DispatcherClient::Event event = listen();
		if(event.type == KILL_THREAD){
			m_running = false;
			return;
		}

		if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			estop = true;
		}

		if(event.type == EXT_CALIBRATION){
			continue;
		}
		else{
			switch(event.type){
			case LB1:
				if((event.value == 0) && ((flags & (0x1 << SRT_LB1_FREE)) == 0 )){
					calibrationData->lb1Free = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_LB1_FREE);
				}else if ((event.value == 1) && ((flags & (0x1 << SRT_LB1_DETECTED)) == 0 )){
					calibrationData->lb1Detected = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_LB1_DETECTED);
				}
				break;

			case LB2:
				if((event.value == 0) && ((flags & (0x1 << SRT_LB2_FREE)) == 0 )){
					calibrationData->lb2Free = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_LB2_FREE);
				}else if ((event.value == 1) && ((flags & (0x1 << SRT_LB2_DETECTED)) == 0 )){
					//Todo: send(sortOutItem)
					calibrationData->lb2Detected = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_LB2_DETECTED);
				}
				break;

			case METAL:
				if((event.value == 0) && ((flags & (0x1 << SRT_METAL_FREE)) == 0 )){
					calibrationData->MetalFree = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_METAL_FREE);
				}else if ((event.value == 1) && ((flags & (0x1 << SRT_METAL_DETECTED)) == 0 )){
					calibrationData->MetalDetected = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_METAL_DETECTED);
				}
				break;

			case HS_SAMPLE:
				if((event.value == 0) && ((flags & (0x1 << SRT_HS_FREE)) == 0 )){
					calibrationData->hsFree = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_HS_FREE);
				}else if ((event.value == 1) && ((flags & (0x1 << SRT_HS_DETECTED)) == 0 )){
					calibrationData->hsDetected = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_METAL_DETECTED);
				}
				break;

			case LB4:
				if((event.value == 0) && ((flags & (0x1 << SRT_LB4_FREE)) == 0 )){
					calibrationData->lb4Free = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_LB4_FREE);
				}else if ((event.value == 1) && ((flags & (0x1 << SRT_LB4_DETECTED)) == 0 )){
					calibrationData->lb4Detected = m_motorContext->getBeltCount();
					flags |= (0x1 << SRT_LB4_DETECTED);
				}
				break;

			default:
				printf("got unexpected event while Calibration!! %d", event.type);
			}
		}

	}
}

void Calibrator::heightCalibration(){
	int cnt = 0;
	bool estop = false;
	DispatcherClient::Event event;

	//Todo: Request Unfiltered Height Values

	//take 100 belt samples and take average
	while((cnt < 100)&& !estop){
		event = listen();
		if(event.type == HS_SAMPLE){
			if (cnt != 0){
				m_beltHeight = event.value;
			}else{
				m_beltHeight = m_beltHeight + (int) ( (1.0/ (double)cnt) * (event.value - (int) m_beltHeight) );
			}
			cnt++;
		}else if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			estop = true;
		}
	}
	//wait for start button
	while((event.type != START_BUTTON)&& !estop){
		event = listen();

		if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			estop = true;
		}
	}
	//take 100 samples with item
	while((cnt < 100)&& !estop){
		event = listen();
		if(event.type == HS_SAMPLE){
			if (cnt == 0){
				m_itemHeight = event.value;
			}else{
				m_itemHeight = m_itemHeight + (int) ( (1.0/ (double)cnt) * (event.value - (int) m_itemHeight) );
			}
			cnt++;
		}else if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
			estop = true;
		}
	}
	m_digitPerMillimeter = (m_beltHeight - m_itemHeight) / 21;

	while((event.type != START_BUTTON)&& !estop){
			event = listen();

			if ((event.type == E_STOP)||(event.type == EXT_ESTOP)||(event.type == CONNECTION_LOST)){
				estop = true;
			}
		}

	printf("heightCalibration done");
	//Todo: set height Values for public to use
	//Todo: send HeightSensor calibration Value for belt

	//Todo: Request Filtered Height Values again

	//signal done

}

void Calibrator::pusherFlipper(){
	//sendEvent(calibrateFlipper);
}

void Calibrator::evalCalibrationData(){
	if(g_isFesto1){

		g_calibrationValues.minDistAtHs = festo1Slow.hsDetected - festo1Slow.lb1Free;
		g_calibrationValues.maxDistAtHs = festo1SlowSlide.hsDetected - festo1SlowSlide.lb1Free;
		g_calibrationValues.minDistAtLb2 = festo1Slow.lb1F2Detected - festo1Slow.lb1Free;
		g_calibrationValues.maxDistAtLb2 = festo1SlowSlide.lb1Detected - festo1SlowSlide.lb1Free;
		g_calibrationValues.differenceRail = g_calibrationValues.maxDistAtHs - g_calibrationValues.minDistAtHs;
		//g_calibrationValues.minDistMetal = festo1SlowSlide.MetalDetected - g_calibrationValues.differenceRail;
		g_calibrationValues.minDistAtLb3 = festo1Slow.lb3Detected - festo1Slow.lb1Free;
		g_calibrationValues.maxDistAtLb3 = g_calibrationValues.minDistAtLb3 + g_calibrationValues.differenceRail;
		g_calibrationValues.itemLength = festo1Slow.lb2Free - festo1Slow.lb2Detected;
		g_calibrationValues.maxDistAtLb1 = 0;

		uint32_t beltCountFast = festo1Fast.lb3Free - festo1Fast.lb1Free;
		uint32_t beltCountSlow = festo1Slow.lb3Free - festo1Slow.lb1Free;
		g_calibrationValues.factor = (FACTOR_BELTCOUNT * beltCountSlow) / beltCountFast;

	}else{//festo2

		g_calibrationValues.minDistAtHs = festo2Slow.hsDetected - festo2Slow.lb1Free;
		g_calibrationValues.maxDistAtHs = festo2SlowSlide.hsDetected - festo2SlowSlide.lb1Free;
		g_calibrationValues.minDistAtLb2 = festo2Slow.lb2Detected - festo2Slow.lb1Free;
		g_calibrationValues.maxDistAtLb2 = festo2SlowSlide.lb1Detected - festo2SlowSlide.lb1Free;
		g_calibrationValues.differenceRail = g_calibrationValues.maxDistAtHs - g_calibrationValues.minDistAtHs;
		//g_calibrationValues.minDistMetal = festo2SlowSlide.MetalDetected - g_calibrationValues.differenceRail;
		g_calibrationValues.minDistAtLb3 = festo2Slow.lb3Detected - festo2Slow.lb1Free;
		g_calibrationValues.maxDistAtLb3 = g_calibrationValues.minDistAtLb3 + g_calibrationValues.differenceRail;
		g_calibrationValues.itemLength = festo2Slow.lb2Free - festo2Slow.lb2Detected;
		g_calibrationValues.maxDistAtLb1 = ((festo2Slow.lb1Detected - festo2Slow.lb3F1Detected) * TOLLERANCE_TRANSITION_PERCENT)/100 + (festo2Slow.lb1Detected - festo2Slow.lb3F1Detected);

		uint32_t beltCountFast = festo2Fast.lb3Free - festo2Fast.lb1Free;
		uint32_t beltCountSlow = festo2Slow.lb3Free - festo2Slow.lb1Free;
		g_calibrationValues.factor = (FACTOR_BELTCOUNT * beltCountSlow) / beltCountFast;
	}


	m_motorContext->setSpeedFast(g_calibrationValues.factor);
	writeCalibrationData();
}
/*
void heightFinder(vector<int> resu, vector<int> vals){
	int dmin = g_calibrationValues.digitPerMillimeter * 2;
	bool lastMax = true;
	int pmax = vals[1];
	int pmin = vals[1];

	for(int val : &vals){
		if(lastMax){
			if(val > pmax){
				pmax = val;
			}else if(val + dmin < pmax){
				resu.pushback(pmax);
				pmin = val;
				lastMax = false;
			}
		}else{
			if(val < pmin){
				pmin = val;
			}else if(val - dmin > pmin){
				resu.pushback(pmin);
				pmax = val;
				lastMax = true;
			}
		}
	}
}
*/
