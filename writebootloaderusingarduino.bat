avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -U lfuse:w:0xFF:m -U hfuse:w:0x11:m -U efuse:w:0xC8:m -U lock:w:0xFF:m
avrdude -v -pm32u4 -cstk500v1 -PCOM3 -Uflash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -b19200
avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -U lfuse:w:0xFF:m -U hfuse:w:0x11:m -U efuse:w:0xC8:m -U lock:w:0xCF:m 
