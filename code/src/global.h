/*
 * global.h
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#ifndef SRC_GLOBAL_H_
#define SRC_GLOBAL_H_

#include <iostream>

extern bool g_isFesto1;
extern bool g_isFesto2;
extern int g_festoNumber;

extern uint16_t g_itemHandoverFsmId;
extern uint16_t g_itemSequenceFsmId;
extern uint16_t g_machineFsmId;
extern uint16_t g_calibrationFsmId;

extern uint16_t g_maxItemId;

struct CalibrationValues {
<<<<<<< Updated upstream
	uint32_t beltHeight;
	uint32_t itemHeight;
	uint32_t digitPerMillimeter;
=======
	uint32_t beltHeight = 3640;
	uint32_t itemHeight = 2450;
	uint32_t digitPerMillimeter = 0;
>>>>>>> Stashed changes

	uint32_t itemLength;		//Belt Count

	uint32_t factor = 2; 			// Belt speed, fast is factor times faster than slow

	uint32_t minDistAtLb1 = 125;		//for festo2 only - relative to LB3 festo1
	uint32_t maxDistAtLb1 = 150; 		//for festo2 only - relative to LB3 festo1
	uint32_t minDistLeaveLb1 = 200;	//for festo2 only - relative to LB3 festo1
	uint32_t maxDistLeaveLb1 = 230;	//for festo2 only - relative to LB3 festo1

	uint32_t differenceRail = 350;	//max difference during calibration

	uint32_t minDistAtHs = 230;		//all values from here are relative to LB1Free
	uint32_t maxDistAtHs = 580;
	uint32_t minDistLeaveHs = 310;
	uint32_t maxDistLeaveHs = 670;


	uint32_t minDistAtMetal = 600;
	uint32_t maxDistAtMetal = 820;
	uint32_t minDistLeaveMetal = 642;
	uint32_t maxDistLeaveMetal = 1030;

	uint32_t minDistAtLb2 = 615;
	uint32_t maxDistAtLb2 = 830;
	uint32_t minDistLeaveLb2 = 700;
	uint32_t maxDistLeaveLb2 = 1105;

	uint32_t minDistAtLb3 = 1040;
	uint32_t maxDistAtLb3 = 2340;
	uint32_t minDistLeaveLb3 = 1220;
	uint32_t maxDistLeaveLb3 = 2425;

	uint32_t minDistAtLb4 = 615;
	uint32_t maxDistAtLb4 = 1310;
	uint32_t minDistLeaveLb4 = 650;
	uint32_t maxDistLeaveLb4 = 1400;


} extern g_calibrationValues;

#endif /* SRC_GLOBAL_H_ */
