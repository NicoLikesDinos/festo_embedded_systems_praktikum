/*
 * util.cpp
 *
 *  Created on: 21.11.2024
 *      Author: Nico
 */

#include "util.h"

#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <iostream>
#include <map>

std::map<int, const char*> sysPulseCode = {
	{ -32, "_PULSE_CODE_UNBLOCK" },
	{ -33, "_PULSE_CODE_DISCONNECT" },
	{ -34, "_PULSE_CODE_THREADDEATH" },
	{ -35, "_PULSE_CODE_COIDDEATH" },
	{ -36, "_PULSE_CODE_NET_ACK" },
	{ -37, "_PULSE_CODE_NET_UNBLOCK" },
	{ -38, "_PULSE_CODE_NET_DETACH" },
	{ -39, "_PULSE_CODE_RESTART" },
	{ -40, "_PULSE_CODE_NORESTART" },
	{ -41, "_PULSE_CODE_UNBLOCK_RESTART" },
	{ -42, "_PULSE_CODE_UNBLOCK_TIMER" }
};

#define IS_SYSTEM_MESSAGE(code) (code < _PULSE_CODE_MINAVAIL || code > _PULSE_CODE_MAXAVAIL)

bool receiveAppPulse(int chid, void* pulse, int pulseSize, struct _msg_info* msgInfo) {
	_pulse* msg = (_pulse*)pulse;

	bool gotAppPulse = false;
	while (!gotAppPulse) {
		if (MsgReceivePulse(chid, msg, pulseSize, msgInfo) < 0) {
			break;
		}

		if (IS_SYSTEM_MESSAGE(msg->code)) {
			if (_PULSE_CODE_DISCONNECT == msg->code) {
				ConnectDetach(msg->scoid);
			}
			else {
				printf("[util:recieveAppPulse] unexpected system pulse. Name \"%s\" Code %d Value %d\n", sysPulseCodeToString(msg->code), msg->code, msg->value.sival_int);
				break;
			}
		}
		else {
			gotAppPulse = true;
		}
	}

	return gotAppPulse;
}

const char* sysPulseCodeToString(int code) {
	auto found = sysPulseCode.find(code);
	if (found != sysPulseCode.end()) {
		return found->second;
	}

	return "UNKNOWN_PULSE";
}
