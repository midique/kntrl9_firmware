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
 C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -catmelice_isp -Pusb -Uflash:w:C:\Program Files (x86)\Arduino\hardware\arduino\avr/bootloaders/caterina/Caterina-Leonardo.hex:i -Ulock:w:0x2F:m 
avrdude: safemode: lfuse reads as FF
avrdude: safemode: hfuse reads as D0
avrdude: safemode: efuse reads as CB
avrdude: safemode: Fuses OK (E:CB, H:D0, L:FF)

Read fuses using ICE
"C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -catmelice_isp -Pusb -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:iRead entire Flash and write to file"C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -catmelice_isp -Pusb -U flash:r:theworkingflash.hex:r -b19200

