/*
 * FlipperContext.h
 *
 *  Created on: 10.12.2024
 *      Author: Nico
 */

#ifndef SRC_FLIPPERCONTEXT_H_
#define SRC_FLIPPERCONTEXT_H_

#include "../DispatcherClient.h"
#include "../Timer.h"
#include "MotorContext.h"
#include <thread>

class FlipperContext : public DispatcherClient {
public:
	FlipperContext(MotorContext* motorContext);
	virtual ~FlipperContext();

private:
	std::thread m_flipperHandlingThread;

	MotorContext* m_motorContext;

	Timer m_timer;
	Timer m_killTimer;
	int m_timerSetBeltCount;

	bool m_isPusher;

	void removeItemPusher();
	void passItemFlipper();
	void deactivate(bool force = false);

	void removeItem();
	void passItem();
	void calibrateFlipper();

	void flipperHandlingRoutine();
};


#endif /* SRC_FLIPPERCONTEXT_H_ */
