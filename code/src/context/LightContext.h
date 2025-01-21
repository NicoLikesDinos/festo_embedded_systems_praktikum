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
	LIGHT_CALIBRATION_ERROR,
	LIGHT_SLIDE_FULL,
	LIGHT_RUNNING,
	LIGHT_CALIBRATION_RUNNING,
    LIGHT_CALIBRATION_SYNCING,
    LIGHT_IDLE,
    LIGHT_STOP,
    LIGHT_NEW_ITEM,
    LIGHT_WAIT_NEW_ITEM,
    LIGHT_WAITING_EXTERNAL_RESET,

    END
};

enum LightColor { 
    RED,
    YELLOW,
    GREEN 
};

enum Action {
    TURN_OFF,
    TURN_ON
};

struct FlashSequence {
    int SHORT_ON = 0;
    int SHORT_OFF = 0;
    int LONG_ON = 0;
    int LONG_OFF = 0;

    FlashSequence() {};
    FlashSequence(int shortOn, int shortOff, int longOn, int longOff)
        : SHORT_ON(shortOn), SHORT_OFF(shortOff), LONG_ON(longOn), LONG_OFF(longOff) {}
};

class LightContext : public DispatcherClient
{
public:
	LightContext(Actors *actors);
	virtual ~LightContext();

private:
	typedef void (LightContext::* fmptr) ();

	int m_currentLightSetting;
	bool m_runningEventHandlingRoutine;
    bool m_runningLightHandlingRoutine;
    Actors *m_actors = nullptr;
    std::vector<fmptr> m_setLight;

    std::thread m_eventHandlingThread;
    std::thread m_lightHandlingThread;

    bool m_showNewItem;
    bool m_errorPresent;
    bool m_idle;
    bool m_slideWarningPresent;

    void turnOffAllLights();
    void toggleLamp(LightColor color, Action action);

    void blinkLamp(LightColor color, int frequency);
    void blinkTwoLamps(LightColor color_1, LightColor color_2, int frequency);
    void blinkThreeLamps(LightColor color_1, LightColor color_2, LightColor color_3, int frequency);
    void blinkTwoLampsAlternating(LightColor color_1, LightColor color_2, int frequency);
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
    void lampsShowRunning();
    void lampsShowWaitingExternalReset();

    void lampsShowCalibrationRunning(); 
    void lampsShowCalibrationSyncing();

    void lampsShowIdle();
    void lampsShowStop();

    void lampsShowNewItem();
    void lampsShowWaitNewItem();

    void toggleShowNewItem();

    void runFlashSequence(LightColor color, FlashSequence seq);

    void eventHandlingRoutine();
	void lightHandlingRoutine();
};

#endif
