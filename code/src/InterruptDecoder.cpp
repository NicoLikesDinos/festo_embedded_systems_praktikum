/*
 * InterruptDecoder.cpp
 *
 *  Created on: 05.11.2024
 *      Author: pfks9
 */

#include "InterruptDecoder.h"
#include "FestoDefines.h"
#include "util.h"

#define PULSE_INTR_ON_PORT0 _PULSE_CODE_MINAVAIL + 2

InterruptDecoder::InterruptDecoder()
: DispatcherClient(), m_chanID(0), m_conID(0), m_interruptID(0), m_recvID(-1), m_port0BaseAddr(0), m_oldRegister(0), m_newRegister(0), m_receivingRunning(false)
{
	LOG("[InterruptDecoder] Decoder created");

	initInerruptDecoder();
	runInterruptDecoder();
}

InterruptDecoder::~InterruptDecoder() {
	// Detach interrupts.
	if (m_interruptID >= 0) {
		if(InterruptDetach(m_interruptID) != EOK){
			perror("[InterruptDecoder] Detaching interrupt failed!");
			exit(EXIT_FAILURE);
		}
	}

	// Stop receiving thread.
	MsgSendPulse(m_conID, -1, KILL_THREAD, 0); //using prio of calling thread.
	m_receivingThread.join();

	// Close channel
	int detach_status = ConnectDetach(m_conID);
	if(detach_status != EOK){
		perror("[InterruptDecoder] Detaching channel failed!");
		exit(EXIT_FAILURE);
	}

	int destroyStatus = ChannelDestroy(m_chanID);
	if(destroyStatus != EOK){
		perror("[InterruptDecoder] Destroying channel failed!");
		exit(EXIT_FAILURE);
	}
}

int InterruptDecoder::initInerruptDecoder() {
	/* ### Setup ### */
	ThreadCtl(_NTO_TCTL_IO, 0);	//Request IO privileges for process.
	//printf("[InterruptDecoder] start init Decoder \n");
	// Request interrupt and IO abilities.
	int procmgrStatus = procmgr_ability(
		0,
		PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_INTERRUPT,
		PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_INTERRUPT,
		PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_IO,
		PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_IO,
		PROCMGR_AID_EOL
	);

	if(procmgrStatus != EOK){
		perror("[InterruptDecoder] Requested abilities failed or denied!");
		exit(EXIT_FAILURE);
	}

	InterruptEnable();	//Enables interrupts.

	/* ### Create channel ### */
	m_chanID = ChannelCreate(0);//Create channel to receive interrupt pulse messages.
	if (m_chanID < 0) {
		perror("[InterruptDecoder] Could not create a channel!\n");
		return EXIT_FAILURE;
	}

	m_conID = ConnectAttach(0, 0, m_chanID, _NTO_SIDE_CHANNEL, 0); //Connect to channel.
	if (m_conID < 0) {
		perror("[InterruptDecoder] Could not connect to channel!");
		return EXIT_FAILURE;
	}
	//printf("[InterruptDecoder] channel: %x connection: %x \n", chanID, conID);

	/* ### Register interrupts by OS. ### */
	SIGEV_PULSE_INIT(&m_intrEvent, m_conID, SIGEV_PULSE_PRIO_INHERIT, PULSE_INTR_ON_PORT0, 0);
	m_interruptID = InterruptAttachEvent(INTR_GPIO_PORT_0, &m_intrEvent, 0);
	if (m_interruptID < 0) {
		perror("[InterruptDecoder] Interrupt was not able to be attached!");
		return EXIT_FAILURE;
	}
	LOG("[InterruptDecoder] interruptID is 0x" << std::hex << m_interruptID << std::dec);

	/* ### Configure registers to receive irq events. */
	m_port0BaseAddr = mmap_device_io(MAP_IO_SIZE, GPIO_PORT_0);

	//set all Sensor Pins as inputs
	out32((uintptr_t) (m_port0BaseAddr + GPIO_OE), ALL_SENSORS);

	// debouncing
	out32((uintptr_t) (m_port0BaseAddr + GPIO_DEBOUNCENABLE), ALL_BUTTONS);
	uint32_t temp = in32((uintptr_t)(m_port0BaseAddr + GPIO_DEBOUNCINGTIME));
	temp &= BITMASK_DEBOUNCE_REGISTER;
	temp |= DEBOUNCE_TIME;
	out32((uintptr_t)(m_port0BaseAddr + GPIO_DEBOUNCINGTIME), temp);

	m_oldRegister = in32(m_port0BaseAddr + GPIO_IN);

	// Enable interrupts on pins.
	out32((uintptr_t)(m_port0BaseAddr + GPIO_IRQSTATUS_SET_1), ALL_SENSORS);

	// Set irq event types.

	//	(for rising edge detection)
	temp = in32((uintptr_t) (m_port0BaseAddr + GPIO_RISINGDETECT));			//Read current config.
	//printf("[InterruptDecoder] temp old rising %x \n", temp);
	temp |= ALL_SENSORS;													//Add desired pins.
	//printf("[InterruptDecoder] temp new rising %x \n", temp);
	out32((uintptr_t) (m_port0BaseAddr + GPIO_RISINGDETECT), temp);			//Write new config back.

	// 	(for falling edge detection)
	temp = in32((uintptr_t) (m_port0BaseAddr + GPIO_FALLINGDETECT));		//Read current config.
	//printf("[InterruptDecoder] temp old falling %x \n", temp);
	temp |= ALL_SENSORS;													//Add desired pins.
	//printf("[InterruptDecoder] temp new falling %x \n", temp);
	out32((uintptr_t) (m_port0BaseAddr + GPIO_FALLINGDETECT), temp);		//Write new config back.

	return 0;
}

int InterruptDecoder::runInterruptDecoder() {
	m_receivingThread = std::thread(&InterruptDecoder::handleEvents, this);
	return 0;
}

void InterruptDecoder::handleEvents() {
	ThreadCtl( _NTO_TCTL_IO, 0);	//Request IO privileges

	_pulse msg;
	m_receivingRunning = true;

	LOG("[InterruptDecoder] thread running!");

	while (m_receivingRunning) {
		if(!receiveAppPulse(m_chanID, &msg, sizeof(_pulse), nullptr)){
			continue;
		}

		//Stop thread while it blocks.
		if (msg.code == KILL_THREAD) {
			LOG("[InterruptDecoder] Thread kill code received!");
			m_receivingRunning = false;
		}

		if (msg.code == PULSE_INTR_ON_PORT0){
			handleInterrupt();
		}
	}
}

// eigene funktion damit es beim startup durch pollen wiederverwendet werden kann
void InterruptDecoder::sendSensorEvents(int intrStatusReg, int newRegister) {
	//Check E-Stop
		if(BIT_MASK(GPIO0_BUTTON_EMERGENCY) & intrStatusReg){
			if(BIT_MASK(GPIO0_BUTTON_EMERGENCY) & newRegister){
				//send E_STOP value 0 = not executed
				sendEvent(E_STOP, 0);
			}else{
				//send E_STOP value 1 = executed
				sendEvent(E_STOP, 1);
			}
	//		auto duration = std::chrono::system_clock::now().time_since_epoch();
	//		auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
	//		LOG("[InterruptDecoder] Estop Timestamp" << millis);
		}

		//Check Reset
		if(BIT_MASK(GPIO0_BUTTON_RESET) & intrStatusReg){
			if(BIT_MASK(GPIO0_BUTTON_RESET) & newRegister){
				//send RESET_BUTTON value 1 = executed
				sendEvent(RESET_BUTTON, 1);
			}else{
				//send RESET_BUTTON value 0 = not executed
				sendEvent(RESET_BUTTON, 0);
			}
		}

		//Check Stop
		if(BIT_MASK(GPIO0_BUTTON_STOP) & intrStatusReg){
			if(BIT_MASK(GPIO0_BUTTON_STOP) & newRegister){
				//send STOP_BUTTON value 0 = not executed
				sendEvent(STOP_BUTTON, 0);
			}else{
				//send STOP_BUTTON value 1 = executed
				sendEvent(STOP_BUTTON, 1);
			}
		}

		//Check Start
		if(BIT_MASK(GPIO0_BUTTON_START) & intrStatusReg){
			if(BIT_MASK(GPIO0_BUTTON_START) & newRegister){
				//send START_BUTTON value 1 = executed
				sendEvent(START_BUTTON, 1);
			}else{
				//send START_BUTTON value 0 = not executed
				sendEvent(START_BUTTON, 0);
			}
		}

		//Check LS1
		if(BIT_MASK(GPIO0_LB_1) & intrStatusReg){
			if(BIT_MASK(GPIO0_LB_1) & newRegister){
				//send LS1 value 0 = not disrupted
				sendEvent(LB1, 0);
			}else{
				//send LS1 value 1 = disrupted
				sendEvent(LB1, 1);
			}
		}

		//Check LS2
		if(BIT_MASK(GPIO0_LB_2) & intrStatusReg){
			if(BIT_MASK(GPIO0_LB_2) & newRegister){
				//send LS2 value 0 = not disrupted
				sendEvent(LB2, 0);
			}else{
				//send LS2 value 1 = disrupted
				sendEvent(LB2, 1);
			}
		}

		//Check LS3
		if(BIT_MASK(GPIO0_LB_3) & intrStatusReg){
			if(BIT_MASK(GPIO0_LB_3) & newRegister){
				//send LS3 value 0 = not disrupted
				sendEvent(LB3, 0);
			}else{
				//send LS3 value 1 = disrupted
				sendEvent(LB3, 1);
			}
		}

		//Check LS4
		if(BIT_MASK(GPIO0_LB_4) & intrStatusReg){
			if(BIT_MASK(GPIO0_LB_4) & newRegister){
				//send LS4 value 0 = not disrupted
				sendEvent(LB4, 0);
			}else{
				//send LS4 value 1 = disrupted
				sendEvent(LB4, 1);
			}
		}

		//Check METAL_DETECTOR
		if(BIT_MASK(GPIO0_METAL_DETECTOR) & intrStatusReg){
			if(BIT_MASK(GPIO0_METAL_DETECTOR) & newRegister){
				//send METAL value 1 = Metal detected
				sendEvent(METAL, 1);
			}else{
				//send METAL value 0 = no Metal detected
				sendEvent(METAL, 0);
			}
		}

		//Check METAL_DETECTOR_JUNCTION
		if(BIT_MASK(GPIO0_METAL_DETECTOR_JUNCTION) & intrStatusReg){
			if(BIT_MASK(GPIO0_METAL_DETECTOR_JUNCTION) & newRegister){
				//send JUNCTION_SENSOR value 1 = Metal detected, Junction open
				sendEvent(JUNCTION_SENSOR, 1);
			}else{
				//send JUNCTION_SENSOR value 0 = no Metal detected, Junction closed
				sendEvent(JUNCTION_SENSOR, 0);
			}
		}
}

void InterruptDecoder::handleInterrupt(void) {
	unsigned int intrStatusReg = in32((uintptr_t)(m_port0BaseAddr + GPIO_IRQSTATUS_1));
	unsigned int registerValue = in32(m_port0BaseAddr + GPIO_IN);

	out32(uintptr_t(m_port0BaseAddr + GPIO_IRQSTATUS_1), 0xffffffff);	//clear all interrupts.
	InterruptUnmask(INTR_GPIO_PORT_0, m_interruptID);					//unmask interrupt.

	//m_newRegister = (m_oldRegister ^ (uint32_t)intrStatusReg);

	sendSensorEvents(intrStatusReg, registerValue);

	//m_oldRegister = m_newRegister;
}
