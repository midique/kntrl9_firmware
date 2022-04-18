/*
* MIDI.h
*
* Created: 8/1/2020 07:38:26
*  Author: Koen
*/


#ifndef MIDI_H_
#define MIDI_H_

#define MAX_CC_VALUE 0b11111111111111

#define SYSEX_MANUFACTURER_ID_0 0x00
#define SYSEX_MANUFACTURER_ID_1 0x50
#define SYSEX_MANUFACTURER_ID_2 0x01

#include "LedManager.h"
#include "Descriptors.h"
#include "Modes/Modes.h"

#include <stdint.h>
#include <LUFA/Drivers/Board/LEDs.h>
#include <LUFA/Drivers/Board/Joystick.h>
#include <LUFA/Drivers/Board/Buttons.h>
#include <LUFA/Drivers/USB/USB.h>
#include <LUFA/Platform/Platform.h>

uint8_t sysex_buffer[SYSEX_BUFFER_SIZE];
extern uint8_t sysex_message_length;

/* Constants: */
extern uint8_t PREFIX_TEMPLATE_SYSEX[12];
extern uint8_t SYSEX_IDENTITY_REQUEST[9];
extern uint8_t SYSEX_IDENTITY_RESPONSE[13];
extern uint8_t SYSEX_GOODBYE_MESSAGE[10];

extern USB_ClassInfo_MIDI_Device_t KNTRL9_MIDI_Interface;

void MIDI_Init();

uint16_t MIDI_Send14BitsCC(uint8_t channel, uint8_t control_number, uint16_t val, uint16_t last_sent_value);
uint16_t MIDI_SendCC(uint8_t channel, uint8_t control_number, uint16_t val, uint16_t last_sent_value);
uint8_t MIDI_SendSysex(uint8_t virtual_cable, uint8_t *sysex, uint8_t length);
uint16_t MIDI_SendNRPN(uint8_t channel, uint8_t msb, uint8_t lsb, uint16_t val, uint16_t last_sent_value);

void EVENT_USB_Device_Connect(void);
void EVENT_USB_Device_Disconnect(void);
void EVENT_USB_Device_ConfigurationChanged(void);
void EVENT_USB_Device_ControlRequest(void);

void MIDI_HandleSysex(kntrl9_t *ptrKntrl9);
void MIDI_HandleMIDI(kntrl9_t *ptrKntrl9, void (*handleCC)(kntrl9_t*, uint8_t, uint8_t, uint8_t, uint8_t), void (*handleSysex)(kntrl9_t *, uint8_t *, uint32_t));
void MIDI_HandleCC(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3);

void MIDI_SendFullByteInTwoCCMessages(uint8_t channel, uint8_t identifier, uint8_t theByte);

bool MIDI_SendIdentityResponse();

#endif /* MIDI_H_ */