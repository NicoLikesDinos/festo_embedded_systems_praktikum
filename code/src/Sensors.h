/*
 * Sensors.h
 *
 *  Created on: 23.10.2024
 *      Author: Philipp
 */

#ifndef SENSORS_H_
#define SENSORS_H_

#include <stdint.h>

#define GPIO_BANK_0 0x44E07000
#define GPIO_IN 0x138

#define GPIO0_LB_1 2
#define GPIO0_LB_2 5
#define GPIO0_LB_3 20
#define GPIO0_LB_4 15

#define GPIO0_METAL_DETECTOR 7
#define GPIO0_METAL_DETECTOR_JUNCTION 14

#define GPIO0_BUTTON_START 22
#define GPIO0_BUTTON_STOP 23
#define GPIO0_BUTTON_RESET 26
#define GPIO0_BUTTON_EMERGENCY 27

class Sensors {
public:
	Sensors();

	/*******************
	 * @biref returns true if initialization is successful
	 *******************/
	bool initSensors();

	void update();

	uint32_t getRawRegister();

	/*******************
	 * @biref returns true if light barrier 1 (in the beginning) is interrupted
	 *******************/
	bool getLs1();

	/*******************
	 * @biref returns true if light barrier 2 (in the junction) is interrupted
	 *******************/
	bool getLs2();

	/*******************
	 * @biref returns true if light barrier 3 (in the end) is interrupted
	 *******************/
	bool getLs3();

	/*******************
	 * @biref returns true if light barrier 4 (in the slide) is interrupted
	 *******************/
	bool getLs4();

	/*******************
	 * @biref returns true if metal is sensed at pusher / junction
	 *******************/
	bool getMetalDetectJunction();

	/*******************
	 * @biref returns true if metal is detected at metal sensor
	 *******************/
	bool getMetalDetect();

	/*******************
	 * @biref returns true if Start Button is pressed
	 *******************/
	bool getButtonStart();

	/*******************
	 * @biref returns true if Stop Button is pressed
	 *******************/
	bool getButtonStop();

	/*******************
	 * @biref returns true if Reset Button is pressed
	 *******************/
	bool getButtonReset();

	/*******************
	 * @biref returns true if Emergency Button is pressed
	 *******************/
	bool getEmergency();

	virtual ~Sensors();

private:
	uintptr_t m_mappedGPIO0;
	uint32_t m_snapshotGPIO0;

	bool isBitSetGPIO0(char bit);
};

#endif /* SENSORS_H_ */
