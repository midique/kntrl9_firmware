There are three different programmers that I use:
- The Atmel ICE (-catmelice_isp -Pusb)
- USBasp (-cusbasp -Pusb) https://www.fischl.de/usbasp/
- An arduino with the Arduino as ISP bootloader (-carduino -PCOM?)


OutputDirectory: "C:\Users\Koen\iCloudDrive\Documents\Midique\Code\CLASS_MIDI1\CLASS_MIDI1\Release"
 
 "C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -carduino -PCOM5 -U flash:w:"$(OutputDirectory)\CLASS_MIDI1.hex":i -b19200

 *avrdude write executable*
 "C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -carduino -PCOM9 -U flash:w:"$(OutputDirectory)\CLASS_MIDI1.hex":i -b19200

 *avrdude write EEPROM*
 "C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -carduino -PCOM9 -U eeprom:w:"$(OutputDirectory)\CLASS_MIDI1.eep":i -b19200

 *avrdude write bootloader*
 Warning: Wrong bootloader!
 C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -catmelice_isp -Pusb -Uflash:w:C:\Program Files (x86)\Arduino\hardware\arduino\avr/bootloaders/caterina/Caterina-Leonardo.hex:i -Ulock:w:0x2F:m "C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -cusbasp -Pusb -Uflash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i 
 

avrdude: safemode: lfuse reads as FF
avrdude: safemode: hfuse reads as D0
avrdude: safemode: efuse reads as CB
avrdude: safemode: Fuses OK (E:CB, H:D0, L:FF)

Read fuses using ICE
"C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -cusbasp -Pusb -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:iRead entire Flash and write to file"C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -cusbasp -Pusb -U flash:r:theworkingflash.hex:r -b19200

"C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -cusbasp -Pusb -b19200 -U hfuse:w:0x91:m 


hexmate "C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex" "$(OutputDirectory)\CLASS_MIDI1.hex" -Ocombined.hex --edf="C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_bootloader\dat\en_msgs.txt"

FUSES
-U lfuse:w:0xFF:m 	-U hfuse:w:0x91:m 	-U efuse:w:0xFF:m

Lock op bootloader
 -U lock:w:0xCF:m 