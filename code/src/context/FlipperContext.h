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
#include <thread>

class FlipperContext : public DispatcherClient {
public:
	FlipperContext();
	virtual ~FlipperContext();

private:
	std::thread m_flipperHandlingThread;
	Timer m_timer;

	bool m_isPusher;

	void removeItemPusher();
	void passItemFlipper();
	void deactivate();

	void removeItem();
	void passItem();
	void calibrateFlipper();

	void flippterHandlingRoutine();
};


#endif /* SRC_FLIPPERCONTEXT_H_ */
