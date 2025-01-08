/*
 * global.cpp
 *
 *  Created on: 05.12.2024
 *      Author: Nico
 */

#include "global.h"

bool g_isFesto1;
bool g_isFesto2;
int g_festoNumber;

uint16_t g_itemHandoverFsmId = 65535;
uint16_t g_itemSequenceFsmId = 65534;
uint16_t g_machineFsmId = 65533;
uint16_t g_calibrationFsmId = 65532;
uint16_t g_motorContextId = 65531;
uint16_t g_invalidItemId = 65530;

uint16_t g_maxItemId = 65529;

CalibrationValues g_calibrationValues;
