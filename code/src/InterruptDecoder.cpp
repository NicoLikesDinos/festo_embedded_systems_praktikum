/*
 * InterruptDecoder.cpp
 *
 *  Created on: 05.11.2024
 *      Author: pfks9
 */

#include "InterruptDecoder.h"

InterruptDecoder::InterruptDecoder() : chanID(0), conID(0), port0BaseAddr(0), oldRegister(0), receivingRunning(false), interruptID(0){

}

InterruptDecoder::~InterruptDecoder() {
	// TODO Auto-generated destructor stub
}

int InterruptDecoder::initInerruptDecoder(){
	/* ### Setup ### */
	ThreadCtl(_NTO_TCTL_IO, 0);	//Request IO privileges for process.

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
		perror("Requested abilities failed or denied!");
		exit(EXIT_FAILURE);
	}

	InterruptEnable();			//Enables interrupts.

	/* ### Create channel ### */
	chanID = ChannelCreate(0);//Create channel to receive interrupt pulse messages.
	if (chanID < 0) {
		perror("Could not create a channel!\n");
		return EXIT_FAILURE;
	}

	conID = ConnectAttach(0, 0, chanID, _NTO_SIDE_CHANNEL, 0); //Connect to channel.
	if (conID < 0) {
		perror("Could not connect to channel!");
		return EXIT_FAILURE;
	}

	/* ### Register interrupts by OS. ### */

	SIGEV_PULSE_INIT(&intr_event, conID, SIGEV_PULSE_PRIO_INHERIT, PULSE_INTR_ON_PORT0, 0);
	interruptID = InterruptAttachEvent(INTR_GPIO_PORT0, &intr_event, 0);
	if (interruptID < 0) {
		perror("Interrupt was not able to be attached!");
		return EXIT_FAILURE;
	}

	/* ### Configure registers to receive irq events. */
	port0BaseAddr = mmap_device_io(GPIO_REGISTER_LENGHT, GPIO_PORT0);

	oldRegister = in32(port0BaseAddr + GPIO_IN);

	// Enable interrupts on pins.
	out32((uintptr_t) port0BaseAddr + GPIO_IRQSTATUS_SET_1, BIT_MASK(ALL_SENSORS));

	// Set irq event types.
	unsigned int temp;

	//	(for rising edge detection)
	temp = in32((uintptr_t) (port0BaseAddr + GPIO_RISINGDETECT));			//Read current config.
	temp |= ALL_SENSORS;													//Add desired pins.
	out32((uintptr_t) (port0BaseAddr + GPIO_RISINGDETECT), temp);			//Write new config back.

	// 	(for falling edge detection)
	temp = in32((uintptr_t) (port0BaseAddr + GPIO_FALLINGDETECT));			//Read current config.
	temp |= ALL_SENSORS;													//Add desired pins.
	out32((uintptr_t) (port0BaseAddr + GPIO_FALLINGDETECT), temp);			//Write new config back.

	return 0;
}

int InterruptDecoder::runInterruptDecoder(){
	receivingThread = std::thread(&InterruptDecoder::receivingRoutine, this, chanID);

	return 0;
}

void InterruptDecoder::receivingRoutine(int channelID){
	ThreadCtl( _NTO_TCTL_IO, 0);	//Request IO privileges

	_pulse msg;
	receivingRunning = true;

	printf("Message thread started.\n");

	while (receivingRunning) {
		int recvid = MsgReceivePulse(channelID, &msg, sizeof(_pulse), nullptr);

		if (recvid < 0) {
			perror("MsgReceivePulse failed!");
			exit(EXIT_FAILURE);
		}

		if (recvid == 0) {	//pulse received.

			//Stop thread while it blocks.
			if (msg.code == PULSE_STOP_THREAD) {
				printf("Thread kill code received!\n");
				receivingRunning = false;
			}

			if (msg.code == PULSE_INTR_ON_PORT0){
				handleInterrupt();
			}

			// Do not ignore OS pulses!
		}
	}

	printf("Message thread stops...\n");
}

void InterruptDecoder::handleInterrupt(void){

	unsigned int intrStatusReg = in32(uintptr_t(port0BaseAddr + GPIO_IRQSTATUS_1));

	out32(uintptr_t(port0BaseAddr + GPIO_IRQSTATUS_1), 0xffffffff);	//clear all interrupts.
	InterruptUnmask(INTR_GPIO_PORT0, interruptID);					//unmask interrupt.


	uint32_t unchanged = oldRegister & (~intrStatusReg);
	uint32_t changed = oldRegister & intrStatusReg;
	uint32_t newValues = (~changed) & intrStatusReg;

	uint32_t newRegister = unchanged | newValues;

	uint32_t mask = 1;
	for (int pin = 0; pin < 32; pin++) {
		//unsigned int mask = (uint32_t) BIT_MASK(pin);
		if (intrStatusReg == mask) {
			int current_level = (in32((uintptr_t) port0BaseAddr + GPIO_IN) >> pin) & 0x1;
			int expected_level = (newRegister >> pin) & 0x1;
			printf("Interrupt on pin %d, now expected %d, now real %d\n", pin, expected_level, current_level);
		}
		mask = mask << 1;
	}
}
