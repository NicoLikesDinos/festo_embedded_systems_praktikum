/*
 * ActionsCalibration.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_ACTIONSCALIBRATION_H_
#define SRC_CALIBRATIONFSM_ACTIONSCALIBRATION_H_

#include "../Events.h"
#include "../DispatcherClient.h"
#include "../Timer.h"
#include "../global.h"
#include "../util.h"
#include "ContextCalibrationData.h"
#include "../context/MotorContext.h"
#include <iostream>

class ActionsCalibration {
protected:
	Timer *m_repeatingTimer;
	void handleBinarySensor(uint32_t val, uint32_t* pointerDetected, uint32_t* pointerFree);
	void handleHeightSensor(uint32_t val, uint32_t* pointerDetected, uint32_t* pointerFree);
	void calculateBeltCalibration();
public:
	DispatcherClient *m_handler;
	ContextCalibrationData *m_data;
	MotorContext *m_motor;

	void setCalibrationData(ContextCalibrationData *data);

	ActionsCalibration(DispatcherClient *handler, ContextCalibrationData *data, MotorContext *motor);
	virtual ~ActionsCalibration();

	virtual void writeNokCalibrationFile();
	virtual void writeCalibrationFileOK();
	virtual void pusherFlipperCali();
	virtual void signalCalibrationWaiting();
	virtual void signalCalibrationDoing();
	virtual void requestUnfilteredHeightValues();
	virtual void requestFilteredHeightValues();
	virtual bool processBeltSample(uint32_t val);
	virtual bool processItemSample(uint32_t val);
	virtual void calibrateHeightSensorBelt();
	virtual void calibrateHeightSensorItem();
	virtual void setRepeatingTimer();
	virtual void stopRepeatingTimer();
	virtual void send(int event, int value = 0);
	virtual void motorFast();
	virtual void motorSlow();
	virtual void motorStop();
	virtual void motorUnregister();
	virtual void letItemPass();
	virtual void sortItemOut();

	virtual void initBeltFactors();
	virtual void handleFastLightBarrier1(uint32_t val);
	virtual void handleFastHeightSample(uint32_t val);
	virtual void handleFastLightBarrier2(uint32_t val);
	virtual void handleFastMetal(uint32_t val);
	virtual void handleFastLightBarrier3(uint32_t val);
	virtual void handleFastExtLightBarrier1(uint32_t val);
	virtual void handleFastExtLightBarrier3(uint32_t val);

	virtual void handleSlowLightBarrier1(uint32_t val);
	virtual void handleSlowHeightSample(uint32_t val);
	virtual void handleSlowLightBarrier2(uint32_t val);
	virtual void handleSlowMetal(uint32_t val);
	virtual void handleSlowLightBarrier3(uint32_t val);
	virtual void handleSlowExtLightBarrier1(uint32_t val);
	virtual void handleSlowExtLightBarrier3(uint32_t val);

	virtual void handleFastSortingLightBarrier1(uint32_t val);
	virtual void handleFastSortingHeightSample(uint32_t val);
	virtual void handleFastSortingLightBarrier2(uint32_t val);
	virtual void handleFastSortingMetal(uint32_t val);
	virtual void handleFastSortingLightBarrier4(uint32_t val);

	virtual void handleSlowSortingLightBarrier1(uint32_t val);
	virtual void handleSlowSortingHeightSample(uint32_t val);
	virtual void handleSlowSortingLightBarrier2(uint32_t val);
	virtual void handleSlowSortingMetal(uint32_t val);
	virtual void handleSlowSortingLightBarrier4(uint32_t val);



};

#endif /* SRC_CALIBRATIONFSM_ACTIONSCALIBRATION_H_ */
