/*
 * timer.h
 *
 *  Created on: 06.12.2024
 *      Author: Nico
 */

#ifndef SRC_TIMER_H_
#define SRC_TIMER_H_

#include <iostream>

class Timer {
public:
	Timer();
	virtual ~Timer();

	void set(int connectionId, int firstTimePeriod, int repeatingTimePeriod);
	void stop();

private:
	void createTimer();
	void deleteTimer();

	timespec makeTimespec(int millisec);

	int m_connectionId;
	bool m_timerSetup;

	timer_t m_timerId;
	sigevent m_sigEvent;
	itimerspec m_timer;
};

#endif /* SRC_TIMER_H_ */
