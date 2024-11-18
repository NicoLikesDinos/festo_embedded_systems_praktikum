/*
 * HeightSensor.cpp
 *
 *  Created on: 30.10.2024
 *      Author: Nico
 */

#include "HeightSensor.h"

#include <iostream>
#include <chrono>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>

#include "adc/ADC.h"
#include "adc/TSCADC.h"

#define BIT_MASK(x) (0x1 << (x))

#define ADC_BASE 0x44E0D000

#define PULSE_STOP_THREAD _PULSE_CODE_MINAVAIL + 1
#define PULSE_ADC_SAMLING_DONE _PULSE_CODE_MINAVAIL + 2

HeightSensor::HeightSensor() {
	// TODO Auto-generated constructor stub

}

HeightSensor::~HeightSensor() {
	// TODO Auto-generated destructor stub
}

bool HeightSensor::init() {
	return true;
}

void HeightSensor::receivingRoutine(int channelID, ADC* adc)
{
  ThreadCtl(_NTO_TCTL_IO, 0); // Request IO privileges for this thread.

  _pulse msg;
  bool receivingRunning = true;

  printf("[HeightSensor] Message thread started.\n");

  while (receivingRunning)
  {
    int recvid = MsgReceivePulse(channelID, &msg, sizeof(_pulse), nullptr);

    if (recvid < 0)
    {
      perror("[HeightSensor] MsgReceivePulse failed!");
      return;
    }

    if (recvid == 0)
    { // pulse received.

      // Stop thread while it blocks.
      if (msg.code == PULSE_STOP_THREAD)
      {
        printf("[HeightSensor] Thread kill code received!\n");
        receivingRunning = false;
        continue;
      }

      // ADC interrupt value.
      if (msg.code == PULSE_ADC_SAMLING_DONE)
      {
        printf("[HeightSensor] Value from adc with value %d!\n", msg.value);
        setHeight(msg.value.sival_int);
        //if (messuring)
        	adc->sample();
      }

      // Do not ignore OS pulses!
    }
  }

  printf("[HeightSensor] Message thread stops...\n");
}

bool HeightSensor::startMeasurement() {
	/* ### Create channel ### */
	m_chanID = ChannelCreate(0); // Create channel to receive interrupt pulse messages.
	if (m_chanID < 0)
	{
		perror("[HeightSensor] Could not create a channel!\n");
		return true;
	}

	m_conID = ConnectAttach(0, 0, m_chanID, _NTO_SIDE_CHANNEL, 0); // Connect to channel.
	if (m_conID < 0)
	{
		perror("[HeightSensor] Could not connect to channel!");
		return true;
	}

	m_tsc = new TSCADC();
	m_adc = new ADC(*m_tsc);

	m_adc->registerAdcISR(m_conID, PULSE_ADC_SAMLING_DONE);

	/* ### Start thread for handling interrupt messages. */
	m_receivingThread = std::thread(&HeightSensor::receivingRoutine, this, m_chanID, m_adc);

	m_adc->sample();

	return true;
}

int HeightSensor::getHeight() {
	return m_height;
}

float HeightSensor::getHeightMM() {
	return (3650.f - (float)m_height) * (1.f / 665.f);
}

bool HeightSensor::stopMeasurement() {
	/* ### Cleaning up ### */

	// Detach interrupts.
	m_adc->adcDisable();
	m_adc->unregisterAdcISR();

	// Stop receiving thread.
	MsgSendPulse(m_conID, -1, PULSE_STOP_THREAD, 0); // using prio of calling thread.
	m_receivingThread.join();

	// Close channel
	int detach_status = ConnectDetach(m_conID);
	if (detach_status != EOK)
	{
		perror("[HeightSensor] Detaching channel failed!");
		return false;
	}

	int destroy_status = ChannelDestroy(m_chanID);
	if (destroy_status != EOK)
	{
		perror("[HeightSensor] Destroying channel failed!");
		return false;
	}

	delete m_tsc;
	delete m_adc;

	return true;
}

void HeightSensor::setHeight(int digitalValue) {
	m_height = digitalValue;
}
