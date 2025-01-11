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
extern uint16_t g_motorContextId;
extern uint16_t g_invalidItemId;

extern uint16_t g_maxItemId;

struct CalibrationValues {
	uint32_t beltHeight = 3659;
	uint32_t itemHeight = 2438;
	uint32_t digitPerMillimeter = 58;

	uint32_t minBeltCountF1NextItem = 510;

	uint32_t itemLength = 834;		//Belt Count

	float factor = 3.31612; 			// Belt speed, fast is factor times faster than slow

	uint32_t minDistAtLb1 = 1090;		//for festo2 only - relative to LB3 festo1
	uint32_t maxDistAtLb1 = 1183; 		//for festo2 only - relative to LB3 festo1
	uint32_t minDistLeaveLb1 = 1775;	//for festo2 only - relative to LB3 festo1
	uint32_t maxDistLeaveLb1 = 1946;	//for festo2 only - relative to LB3 festo1

	uint32_t differenceRail = 510;	//max difference during calibration

	uint32_t minDistAtHs = 3398;		//all values from here are relative to LB1Free
	uint32_t maxDistAtHs = 3946;
	uint32_t minDistLeaveHs = 4232;
	uint32_t maxDistLeaveHs = 4780;


	uint32_t minDistAtMetal = 5746;
	uint32_t maxDistAtMetal = 6313;
	uint32_t minDistLeaveMetal = 5859;
	uint32_t maxDistLeaveMetal = 6416;

	uint32_t minDistAtLb2 = 5876;
	uint32_t maxDistAtLb2 = 6386;
	uint32_t minDistLeaveLb2 = 5889;
	uint32_t maxDistLeaveLb2 = 7221;

	uint32_t minDistAtLb3 = 9630;
	uint32_t maxDistAtLb3 = 10140;
	uint32_t minDistLeaveLb3 = 10464;
	uint32_t maxDistLeaveLb3 = 12905;

	uint32_t minDistAtLb4 = 5922;
	uint32_t maxDistAtLb4 = 6751;
	uint32_t minDistLeaveLb4 = 6013;
	uint32_t maxDistLeaveLb4 = 6970;


} extern g_calibrationValues;

#endif /* SRC_GLOBAL_H_ */
