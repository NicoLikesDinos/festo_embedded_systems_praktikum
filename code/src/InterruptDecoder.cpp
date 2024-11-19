/*
 * InterruptDecoder.cpp
 *
 *  Created on: 05.11.2024
 *      Author: pfks9
 */

#include "InterruptDecoder.h"

#define INTR_GPIO_PORT0 97
#define GPIO_PORT0 0x44E07000
#define GPIO_REGISTER_LENGHT 0x1000
#define GPIO_OE 0x134
#define GPIO_IN 0x138
#define GPIO_DEBOUNCENABLE 0x150
#define GPIO_DEBOUNCINGTIME 0x154

/* GPIO register offsets (spruh73l.pdf S.4877) */
#define GPIO_LEVELDETECT0 0x140
#define GPIO_LEVELDETECT1 0x144
#define GPIO_RISINGDETECT 0x148
#define GPIO_FALLINGDETECT 0x14C

//status welcher pin interrupt ausgeloest hat
#define GPIO_IRQSTATUS_0 0x2C
#define GPIO_IRQSTATUS_1 0x30
#define GPIO_IRQSTATUS_SET_0 0x34
#define GPIO_IRQSTATUS_SET_1 0x38

/* Sensors pin mapping (Aufgabenbeschreibung o. Schaltplan) */
#define LS_1 2
#define LS_2 5
#define LS_3 20
#define LS_4 15

#define METAL_DETECTOR 7
#define METAL_DETECTOR_JUNCTION 14

#define BUTTON_START 22
#define BUTTON_STOP 23
#define BUTTON_RESET 26
#define BUTTON_EMERGENCY 27

#define BIT_MASK(x) (0x1 << (x))

#define ALL_LIGHTBARRIERS BIT_MASK(LS_1)|BIT_MASK(LS_2)|BIT_MASK(LS_3)|BIT_MASK(LS_4)
#define ALL_BUTTONS BIT_MASK(BUTTON_START)|BIT_MASK(BUTTON_STOP)|BIT_MASK(BUTTON_RESET)|BIT_MASK(BUTTON_EMERGENCY)
#define ALL_SENSORS BIT_MASK(METAL_DETECTOR)|BIT_MASK(METAL_DETECTOR_JUNCTION)|ALL_LIGHTBARRIERS|ALL_BUTTONS

#define PULSE_STOP_THREAD _PULSE_CODE_MINAVAIL + 1
#define PULSE_INTR_ON_PORT0 _PULSE_CODE_MINAVAIL + 2

#define DEBOUNCE_TIME 30

#define BITMASK_DEBOUNCE_REGISTER 0xFFFFFF00

InterruptDecoder::InterruptDecoder() : Client(), chanID(0), conID(0), port0BaseAddr(0), oldRegister(0), receivingRunning(false), interruptID(0){
	printf("[InterruptDecoder] Decoder created\n");
}

InterruptDecoder::~InterruptDecoder() {
	/* ### Cleaning up. */

	// Detach interrupts.
	int intr_detach_status = InterruptDetach(interruptID);
	if(intr_detach_status != EOK){
		perror("[InterruptDecoder] Detaching interrupt failed!");
		exit(EXIT_FAILURE);
	}

	// Stop receiving thread.
	MsgSendPulse(conID, -1, PULSE_STOP_THREAD, 0); //using prio of calling thread.
	receivingThread.join();

	printf("Joined\n");

	// Close channel
	int detach_status = ConnectDetach(conID);
	if(detach_status != EOK){
		perror("[InterruptDecoder] Detaching channel failed!");
		exit(EXIT_FAILURE);
	}
	int destroy_status = ChannelDestroy(chanID);
	if(destroy_status != EOK){
		perror("[InterruptDecoder] Destroying channel failed!");
		exit(EXIT_FAILURE);
	}


	printf("InterruptDecoder gone\n");
}

int InterruptDecoder::initInerruptDecoder(){
	/* ### Setup ### */
	ThreadCtl(_NTO_TCTL_IO, 0);	//Request IO privileges for process.
	printf("[InterruptDecoder] start init Decoder \n");
	// Request interrupt and IO abilities.
	int procmgr_status = procmgr_ability(
		0,
		PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_INTERRUPT,
		PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_INTERRUPT,
		PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_IO,
		PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_IO,
		PROCMGR_AID_EOL
	);
	if(procmgr_status != EOK){
		perror("[InterruptDecoder] Requested abilities failed or denied!");
		exit(EXIT_FAILURE);
	}

	InterruptEnable();			//Enables interrupts.

	/* ### Create channel ### */
	chanID = ChannelCreate(0);//Create channel to receive interrupt pulse messages.
	if (chanID < 0) {
		perror("[InterruptDecoder] Could not create a channel!\n");
		return EXIT_FAILURE;
	}

	conID = ConnectAttach(0, 0, chanID, _NTO_SIDE_CHANNEL, 0); //Connect to channel.
	if (conID < 0) {
		perror("[InterruptDecoder] Could not connect to channel!");
		return EXIT_FAILURE;
	}
	printf("[InterruptDecoder] channel: %x connection: %x \n", chanID, conID);

	/* ### Register interrupts by OS. ### */

	SIGEV_PULSE_INIT(&intr_event, conID, SIGEV_PULSE_PRIO_INHERIT, PULSE_INTR_ON_PORT0, 0);
	interruptID = InterruptAttachEvent(INTR_GPIO_PORT0, &intr_event, 0);
	if (interruptID < 0) {
		perror("[InterruptDecoder] Interrupt was not able to be attached!");
		return EXIT_FAILURE;
	}
	printf("[InterruptDecoder] interruptID is 0x \n", interruptID);

	/* ### Configure registers to receive irq events. */
	port0BaseAddr = mmap_device_io(GPIO_REGISTER_LENGHT, GPIO_PORT0);

	//set all Sensor Pins as inputs
	out32((uintptr_t) (port0BaseAddr + GPIO_OE), ALL_SENSORS);

	unsigned int temp;
	//debouncing
	out32((uintptr_t) (port0BaseAddr + GPIO_DEBOUNCENABLE), ALL_BUTTONS);
	temp = in32((uintptr_t) (port0BaseAddr + GPIO_DEBOUNCINGTIME));
	temp &= BITMASK_DEBOUNCE_REGISTER;
	//debounce-Zeit
	temp |= DEBOUNCE_TIME;
	out32((uintptr_t) (port0BaseAddr + GPIO_DEBOUNCINGTIME), temp);

	oldRegister = in32(port0BaseAddr + GPIO_IN);

	printf("[InterruptDecoder] ALL_SENSORS %x \n", ALL_SENSORS);
	// Enable interrupts on pins.
	out32((uintptr_t) port0BaseAddr + GPIO_IRQSTATUS_SET_1, ALL_SENSORS);

	// Set irq event types.
	//unsigned int temp;

	//	(for rising edge detection)
	temp = in32((uintptr_t) (port0BaseAddr + GPIO_RISINGDETECT));			//Read current config.
	printf("[InterruptDecoder] temp old rising %x \n", temp);
	temp |= ALL_SENSORS;													//Add desired pins.
	printf("[InterruptDecoder] temp new rising %x \n", temp);
	out32((uintptr_t) (port0BaseAddr + GPIO_RISINGDETECT), temp);			//Write new config back.

	// 	(for falling edge detection)
	temp = in32((uintptr_t) (port0BaseAddr + GPIO_FALLINGDETECT));			//Read current config.
	printf("[InterruptDecoder] temp old falling %x \n", temp);
	temp |= ALL_SENSORS;													//Add desired pins.
	printf("[InterruptDecoder] temp new falling %x \n", temp);
	out32((uintptr_t) (port0BaseAddr + GPIO_FALLINGDETECT), temp);			//Write new config back.

	printf("[InterruptDecoder] initDone\n");
	return 0;
}

int InterruptDecoder::runInterruptDecoder(){
	receivingThread = std::thread(&InterruptDecoder::handleEvents, this);

	return 0;
}

void InterruptDecoder::handleEvents(){
	ThreadCtl( _NTO_TCTL_IO, 0);	//Request IO privileges

	_pulse msg;
	receivingRunning = true;

	printf("[InterruptDecoder] Message thread started.\n");

	while (receivingRunning) {
		printf("[InterruptDecoder] I'm running, waiting on channel %x \n", chanID);

		int recvid = MsgReceivePulse(chanID, &msg, sizeof(_pulse), nullptr);
		printf("[InterruptDecoder] msgRecived\n");
		if (recvid < 0) {
			perror("[InterruptDecoder] MsgReceivePulse failed!");
			exit(EXIT_FAILURE);
		}

		if (recvid == 0) {	//pulse received.

			//Stop thread while it blocks.
			if (msg.code == PULSE_STOP_THREAD) {
				printf("[InterruptDecoder] Thread kill code received!\n");
				receivingRunning = false;
			}

			if (msg.code == PULSE_INTR_ON_PORT0){
				handleInterrupt();
			}

			// Do not ignore OS pulses!
		}
	}

	printf("[InterruptDecoder] Message thread stops...\n");
}

void InterruptDecoder::handleInterrupt(void){

	unsigned int intrStatusReg = in32(uintptr_t(port0BaseAddr + GPIO_IRQSTATUS_1));

	out32(uintptr_t(port0BaseAddr + GPIO_IRQSTATUS_1), 0xffffffff);	//clear all interrupts.
	InterruptUnmask(INTR_GPIO_PORT0, interruptID);					//unmask interrupt.

	printf("[InterruptDecoder] interrupt came\n");

	//uint32_t unchanged = oldRegister & (~intrStatusReg);
	//uint32_t changed = oldRegister & intrStatusReg;
	//uint32_t newValues = (~changed) & intrStatusReg;

	//uint32_t newRegister = unchanged | newValues;
	uint32_t newRegister = (oldRegister ^ (uint32_t)intrStatusReg);

	uint32_t mask = 1;

	//Check E-Stop
	if(BIT_MASK(BUTTON_EMERGENCY) & intrStatusReg){
		if(BIT_MASK(BUTTON_EMERGENCY) & newRegister){
			//send E_STOP value 0 = not executed
			sendEvent(E_STOP, 0);
		}else{
			//send E_STOP value 1 = executed
			sendEvent(E_STOP, 1);
		}
	}

	//Check Reset
	if(BIT_MASK(BUTTON_RESET) & intrStatusReg){
		if(BIT_MASK(BUTTON_RESET) & newRegister){
			//send RESET_BUTTON value 1 = executed
			sendEvent(RESET_BUTTON, 1);
		}else{
			//send RESET_BUTTON value 0 = not executed
			sendEvent(RESET_BUTTON, 0);
		}
	}

	//Check Stop
	if(BIT_MASK(BUTTON_STOP) & intrStatusReg){
		if(BIT_MASK(BUTTON_STOP) & newRegister){
			//send STOP_BUTTON value 0 = not executed
			sendEvent(STOP_BUTTON, 0);
		}else{
			//send STOP_BUTTON value 1 = executed
			sendEvent(STOP_BUTTON, 1);
		}
	}

	//Check Start
	if(BIT_MASK(BUTTON_START) & intrStatusReg){
		if(BIT_MASK(BUTTON_START) & newRegister){
			//send START_BUTTON value 1 = executed
			sendEvent(START_BUTTON, 1);
		}else{
			//send START_BUTTON value 0 = not executed
			sendEvent(START_BUTTON, 0);
		}
	}

	//Check LS1
	if(BIT_MASK(LS_1) & intrStatusReg){
		if(BIT_MASK(LS_1) & newRegister){
			//send LS1 value 0 = not disrupted
			sendEvent(LS1, 0);
		}else{
			//send LS1 value 1 = disrupted
			sendEvent(LS1, 1);
		}
	}

	//Check LS2
	if(BIT_MASK(LS_2) & intrStatusReg){
		if(BIT_MASK(LS_2) & newRegister){
			//send LS2 value 0 = not disrupted
			sendEvent(LS2, 0);
		}else{
			//send LS2 value 1 = disrupted
			sendEvent(LS1, 1);
		}
	}

	//Check LS3
	if(BIT_MASK(LS_3) & intrStatusReg){
		if(BIT_MASK(LS_3) & newRegister){
			//send LS3 value 0 = not disrupted
			sendEvent(LS3, 0);
		}else{
			//send LS3 value 1 = disrupted
			sendEvent(LS3, 1);
		}
	}

	//Check LS4
	if(BIT_MASK(LS_4) & intrStatusReg){
		if(BIT_MASK(LS_4) & newRegister){
			//send LS4 value 0 = not disrupted
			sendEvent(LS4, 0);
		}else{
			//send LS4 value 1 = disrupted
			sendEvent(LS4, 1);
		}
	}

	//Check METAL_DETECTOR
	if(BIT_MASK(METAL_DETECTOR) & intrStatusReg){
		if(BIT_MASK(METAL_DETECTOR) & newRegister){
			//send METAL value 1 = Metal detected
			sendEvent(METAL, 1);
		}else{
			//send METAL value 0 = no Metal detected
			sendEvent(METAL, 0);
		}
	}

	//Check METAL_DETECTOR_JUNCTION
	if(BIT_MASK(METAL_DETECTOR_JUNCTION) & intrStatusReg){
		if(BIT_MASK(METAL_DETECTOR_JUNCTION) & newRegister){
			//send JUNCTION_SENSOR value 1 = Metal detected, Junction open
			sendEvent(JUNCTION_SENSOR, 1);
		}else{
			//send JUNCTION_SENSOR value 0 = no Metal detected, Junction closed
			sendEvent(JUNCTION_SENSOR, 0);
		}
	}

	/*
	 * For testing reasons:
	 */
	for (int pin = 0; pin < 32; pin++) {
		//unsigned int mask = (uint32_t) BIT_MASK(pin);
		if (intrStatusReg == mask) {
			int current_level = (in32((uintptr_t) port0BaseAddr + GPIO_IN) >> pin) & 0x1;
			int expected_level = (newRegister >> pin) & 0x1;
			printf("[InterruptDecoder] Interrupt on pin %d, now expected %d, now real %d\n", pin, expected_level, current_level);
		}
		mask = mask << 1;
	}
	oldRegister = newRegister;
}
