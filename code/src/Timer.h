/*
 * timer.h
 *
 *  Created on: 06.12.2024
 *      Author: Nico
 */

#ifndef SRC_TIMER_H_
#define SRC_TIMER_H_

#include <iostream>
#include "Events.h"

class Timer {
public:
	Timer();
	virtual ~Timer();

	void set(int connectionId, int firstTimePeriodMS, int repeatingTimePeriodMS, int timerExpiredEventType = STD_TIMER_EXPIRED, int timerExpiredEventValue = 0);
	void stop();

private:
	void createTimer(int timerExpiredEventType, int timerExpiredEventValue);
	void deleteTimer();

	timespec makeTimespec(long millisec);

	int m_connectionId;
	bool m_timerSetup;

	int m_prevTimerExpiredEventType;
	int m_prevTimerExpiredEventValue;

	timer_t m_timerId;
	sigevent m_sigEvent;
	itimerspec m_timer;
};

#endif /* SRC_TIMER_H_ */
