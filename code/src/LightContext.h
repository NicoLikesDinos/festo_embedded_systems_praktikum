/*
 *  LightContext.h
 *
 *  Created on: 06.12.2024
 *  Author: Paul
 */
/*
#ifndef SRC_LIGHT_CONTEXT_
#define SRC_LIGHT_CONTEXT_

#include <thread>
#include <vector>
#include "DispatcherClient.h"
#include "Actors.h"

typedef void (LightContext::* fmptr)();

enum LightSetting {
    START = -1,

    ESTOP,
    CHECK_SENSORS_CLR,
    WAITING_ESTOP_RESET,
    ESTOP_CLEARED,
    WAITING_FIRST_RESET,
    SOLVED_NO_RESET,
    WAITING_ERROR_SOLVED,
    WAITING_RESET_CONTINUE,
    ERROR_CLR,
    CONNECTION_LOST,
    CONNECTION_ERROR,

    END
};

class LightContext : public DispatcherClient
{
public:
	LightContext(Actors *actors);
	virtual ~LightContext();

private:
	bool m_runningEventHandlingRoutine;
    bool m_runningLightHandlingRoutine;
    Actors *m_actors = nullptr;
    vector<fmptr> m_setLight;

    std::thread m_eventHandlingThread;
    std::thread m_lightHandlingThread;

	void lightHandlingRoutine();
    void turnOffAllLights();

    void lampsShowEstop();
    void setLampsCheckSensorsClr();
    void setLampsWaitingEstopReset(); 
    void setLampsEstopCleared();
    void lampsShowWaitingFirstReset(); 
    void lampsShowSolvedNoReset();
    void lampsShowWaitingErrorSolved(); 
    void lampsShowWaitingResetContinue(); 
    void lampsShowErrorClr();
    void lampsShowConnectionLost(); 
    void lampsShowCalibrationError(); 
    void lampsShowSlideFull();
};

#endif */
