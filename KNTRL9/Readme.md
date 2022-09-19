This code is a living document.

# Programming and debugging instructions

There are three different programmers that I use:
- The Atmel ICE using ISP (-catmelice_isp -Pusb). JTAG can also be used for debugging using Microchip Studio.
- USBasp (-cusbasp -Pusb) https://www.fischl.de/usbasp/
- An arduino with the Arduino as ISP bootloader (-carduino -PCOM? / -cstk500v1 -PCOM?) 
- The bootloader that comes with the atmega using Flip (-p m32u4 -cflip1 -Pusb)

## Fuses
http://eleccelerator.com/fusecalc/fusecalc.php?chip=atmega32u4&LOW=DE&HIGH=91&EXTENDED=F8&LOCKBIT=F8

### Fuse values
The fuses are set like this:

#### High fuse
On-chip debug should be disabled in release mode. Enable this in debug mode.
OCDEN 1 (disabled)

JTAG should stay enabled in case someone sends a device back
JTAGEN 0 (enabled)

Should always be enabled for the same reason
SPIEN 0 (enabled)

We currently have the watchdog timer disabled. This should change in the future.
WDTON 1 (disabled)

We don't want to delete the user's settings
EESAVE 0 (enabled)

The size of our boot file ATMega32U4-usbdevice_dfu-1_0_0.hex is 3948 bytes so we will need 2048 words (4096 bytes).
BOOTSZ 00 (2048 words)

We use a MIDI command to start DFU so this should be disabled.
BOOTRST 1 (disabled)

Result: 0x91

#### Low fuse
We have an external crystal ocscilator at 16Mhz. 
CKSEL 1110

We play it safe and take the longes start-up time. 
SUT 01

We don't need the clock output on PORTC7 so we disable that
CKOUT 1 (disabled) 

Result: 0xDE

#### Extended fuse
Brown out detection at 4.3V
BODLEVEL 000

We also don't use Hardware boot
HWBE 1 (disabled)

Result: 0xF8

#### Lockbit
We don't care about locking. Leave everything unlocked:

Result: 0xFF

### Write fuses
avrdude -v -patmega32u4 -catmelice -Pusb -U lfuse:w:0xDE:m 	-U hfuse:w:0x91:m 	-U efuse:w:0xF8:m
As found on 13.3.2022
-U lfuse:w:0xDE:m 	-U hfuse:w:0x91:m 	-U efuse:w:0xF3:m 

Read fuses using ICE
avrdude -v -patmega32u4 -catmelice -Pusb -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:i -U lock:r:-:iRead fuses using Arduino
avrdude -v -patmega32u4 -carduino -PCOM3 -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:i -U lock:r:-:i -b19200Output should be:avrdude: safemode: lfuse reads as DE
avrdude: safemode: hfuse reads as 91
avrdude: safemode: efuse reads as F3
avrdude: safemode: Fuses OK (E:F3, H:91, L:5E)Read entire Flash and write to fileavrdude -v -patmega32u4 -catmelice -Pusb -U flash:r:theworkingflash.hex:r -b19200

avrdude -v -patmega32u4 -cusbasp -Pusb -b19200 -U hfuse:w:0x91:m 

hexmate "C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex" "$(OutputDirectory)\KNTRL9.hex" -Ocombined.hex --edf="C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_bootloader\dat\en_msgs.txt"

avrdude -p m32u4 -cflip1 -Pusb

## ATMega bootloader
When using the ATMega bootloader, you can program the KNTRL9 over USB directly without the need for a programmer. Before programming, you need to enter the bootloader by 
sending the following MIDI SYSEX command (using Pocket MIDI for instance):

F0 00 50 01 60 F7

When succesfull, the controller should blink and the first LED will be green. 

avrdude -v -p m32u4 -cflip1 -Pusb -U flash:w:"C:\Users\Koen\OneDrive\Documents\Code\kntrl9_c\KNTRL9\Release\KNTRL9.hex":i -b19200
 
OutputDirectory: "C:\Users\Koen\iCloudDrive\Documents\Midique\Code\KNTRL9\KNTRL9\Release"
 
avrdude -v -patmega32u4 -carduino -PCOM5 -U flash:w:"$(OutputDirectory)\KNTRL9.hex":i -b19200

### Write bootloader using arduino ISP
When using ISP, the ICE seems not to be working. In this case use the Arduino with ISP loaded.

The pin with the yellow wire from the Arduino goes to pin 6 on the motherboard.

avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -U lock:w:0xff:m 
avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -U lfuse:w:0xDE:m -U hfuse:w:0x91:m -U efuse:w:0xC8:m 
avrdude -v -pm32u4 -cstk500v1 -PCOM3 -Uflash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -b19200

### Write bootloader using ICE
1. You first have to set the lock bits to allow writing to the boot sector
avrdude -catmelice -p m32u4 -B 8 -u -e -U lock:w:0xFF:m -v

2. Then write the boot loader
avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -Ulock:w:0x2F:m -b19200avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Program Files (x86)\Arduino\hardware\arduino\avr/bootloaders/caterina/Caterina-Leonardo.hex":i -Ulock:w:0x2F:m -b19200

3. Then set the lock back to disallow writing to the boot sector
avrdude -catmelice -p m32u4 -B 8 -u -e -U lock:w:0xCF:m -v

4. Fuses
avrdude -v -patmega32u4 -catmelice -Pusb -U lfuse:w:0xDE:m 	-U hfuse:w:0x11:m 	-U efuse:w:0xF8:m

Finally upload the normal program (over USB!)

Or... all in one go:
avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -b19200 -Ulock:w:0x0F:m 
## Write executable
### Using arduino ISP
*This will overwrite the bootloader and is only for testing!*
avrdude -v -patmega32u4 -carduino -PCOM3 -U flash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\Release\KNTRL9.hex":i -b19200

### Using usb cable (Flip)
This requires the bootloader to be installed
avrdude -v -p m32u4 -cflip1 -Pusb -U flash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\Release\KNTRL9.hex":i -b19200 -C"C:\Program Files (x86)\Arduino\hardware\tools\avr\bin\avrdude.conf"

## Write EEPROM
avrdude -v -patmega32u4 -carduino -PCOM9 -U eeprom:w:"$(OutputDirectory)\KNTRL9.eep":i -b19200

#Version history
The version number exists of two bytes with a max capacity of 7 bits each. Left is the major version number and right is the minor. It can be found in Settings.h as FIRMWARE_VERSION_MINOR and FIRMWARE_VERSION_MAJOR.

0.01    Koen Schepens   1-7-2022    Initial version
0.02    Koen Schepens   5-7-2022    Added version number and corresponding sysex method. Enabled simultaneous use of MIDI DIN and USB.