/*
 * CalibrationHandler.h
 *
 *  Created on: 13.12.2024
 *      Author: pfks9
 */

#ifndef SRC_CALIBRATIONFSM_CALIBRATIONHANDLER_H_
#define SRC_CALIBRATIONFSM_CALIBRATIONHANDLER_H_

#include "../DispatcherClient.h"
#include "ContextCalibration.h"
#include "ActionsCalibration.h"
#include "../context/MotorContext.h"
#include "../Events.h"
#include <thread>
#include <map>

class CalibrationHandler: public DispatcherClient {
private:
	typedef void (ContextCalibration::* fmptr)(uint32_t val);

	std::thread m_machineThread;

	std::map<int,fmptr> m_eventsMap = {
			{LB1, &ContextCalibration::lightBarrier1},
			{LB2, &ContextCalibration::lightBarrier2},
			{LB3, &ContextCalibration::lightBarrier3},
			{LB4, &ContextCalibration::lightBarrier4},
			{METAL, &ContextCalibration::metal},
			{HS_SAMPLE, &ContextCalibration::heightSensorSample},
			{EXT_LB1, &ContextCalibration::extLightBarrier1},
			{EXT_LB3, &ContextCalibration::extLightBarrier3},

			{START_SHORT, &ContextCalibration::startShort},
			{STD_TIMER_EXPIRED, &ContextCalibration::timerEvent},
			{EXT_CALIBRATION, &ContextCalibration::syncEvent},

			{CALIBRATION,  &ContextCalibration::startCalibration},
			{CONNECTION_LOST,  &ContextCalibration::connectionLost},
			{E_STOP,  &ContextCalibration::intEstop},
			{EXT_ESTOP,  &ContextCalibration::extEstop}

	};
	void calibrationRoutine(MotorContext *motor);
public:
	CalibrationHandler(MotorContext *motor);
	virtual ~CalibrationHandler();
};

#endif /* SRC_CALIBRATIONFSM_CALIBRATIONHANDLER_H_ */
