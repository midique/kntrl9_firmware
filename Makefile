# define macros
EXECUTABLE_NAME = test.exe
DIR_SRC = .\KNTRL9
DIR_INCLUDES = .\KNTRL9\src\LUFA .\KNTRL9\src .\KNTRL9\src\config .\KNTRL9\src\Light_WS2812 .\KNTRL9\src 
INC_PARAMS=$(INC:%=-I%)
DIR_BIN = .\bin

SRC_FILES = \
	$(DIR_SRC)\main.c \
	$(DIR_SRC)\Button.c \
	$(DIR_SRC)\Descriptors.c \
	$(DIR_SRC)\functions.c \
	$(DIR_SRC)\Knobs.c \
	$(DIR_SRC)\KNTRL9.c \
	$(DIR_SRC)\LedManager.c \
	$(DIR_SRC)\Main.c \
	$(DIR_SRC)\MIDI.c \
	$(DIR_SRC)\State.c \
	$(DIR_SRC)\HAL\KNTRL9MK2.c \
	$(DIR_SRC)\src\Light_WS2812\light_ws2812.c

$(EXECUTABLE_NAME) : $(SRC_FILES)
	cl /Fe(DIR_BIN)\(EXECUTABLE_NAME) /D TEST /I$(DIR_INCLUDE) $(SRC_FILES)

build test: $(EXECUTABLE_NAME)



