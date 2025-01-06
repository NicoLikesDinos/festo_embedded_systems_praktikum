/*
 * MotorContext.h
 *
 *  Created on: 24.11.2024
 *      Author: Paul und Nico
 */

#ifndef SRC_MOTORCONTEXT_H_
#define SRC_MOTORCONTEXT_H_

#include "../DispatcherClient.h"

#include <vector>
#include <thread>
#include "../Events.h"
#include "../util.h"

class MotorContext : public DispatcherClient
{
public:
	MotorContext();
	virtual ~MotorContext();

	uint32_t beltCountToMSEstimate(uint32_t beltCount);

	void setSpeedFast(uint32_t speedFast);
	void setSpeedSlow(uint32_t speedSlow);
	uint32_t getCurrentSpeed();
	uint32_t getSpeedFast();
	uint32_t getBeltCount();

private:
	std::vector<uint16_t>m_requests[3];
	std::thread m_motorHandlingThread;
	std::thread m_motorTickThread;

	BeltSpeedMessage::BeltSpeed m_speed;
	uint32_t m_speedFast = 2; // distance per ms
	uint32_t m_speedSlow = 1;
	uint32_t m_distance;

	bool m_running;

	void unregisterItem(uint16_t itemId);
	void registerItem(const BeltSpeedMessage& message);
	void setMotorSpeed();
	void motorHandlingRoutine();
	void motorTickRoutine();
	void estopConLost();
};


#endif /* SRC_MOTORCONTEXT_H_ */
