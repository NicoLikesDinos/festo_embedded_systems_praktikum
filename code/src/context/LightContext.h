/*
 *  LightContext.h
 *
 *  Created on: 06.12.2024
 *  Author: Paul
 */

#ifndef SRC_LIGHT_CONTEXT_
#define SRC_LIGHT_CONTEXT_

#include <thread>
#include <vector>
#include "../DispatcherClient.h"
#include "../Actors.h"

enum LightSetting {
    START = -1,

    LIGHT_ESTOP,
	LIGHT_CHECK_SENSORS_CLR,
	LIGHT_WAITING_ESTOP_RESET,
	LIGHT_ESTOP_CLEARED,
	LIGHT_WAITING_FIRST_RESET,
	LIGHT_SOLVED_NO_RESET,
	LIGHT_WAITING_ERROR_SOLVED,
	LIGHT_WAITING_RESET_CONTINUE,
	LIGHT_ERROR_CLR,
	LIGHT_CONNECTION_LOST,
	LIGHT_CONNECTION_ERROR,

    END
};

class LightContext : public DispatcherClient
{
public:
	LightContext(Actors *actors);
	virtual ~LightContext();

private:
	typedef void (LightContext::* fmptr) ();

	bool m_runningEventHandlingRoutine;
    bool m_runningLightHandlingRoutine;
    Actors *m_actors = nullptr;
    std::vector<fmptr> m_setLight;

    std::thread m_eventHandlingThread;
    std::thread m_lightHandlingThread;

    void turnOffAllLights();
    void blinkSingleLamp(int light_color, int frequency);
    void blinkTwoLampsAlternating(int light_color_1, int light_color_2, int frequency);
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

    void eventHandlingRoutine();
	void lightHandlingRoutine();
};

#endif
