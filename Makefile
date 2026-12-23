# FRDM-MCXA174 LED example — arm-none-eabi-gcc
#   make            -> build/led_test.elf/.bin/.hex
#   make flash      -> J-Link load (JLinkExe must be on PATH)
#   make clean
CROSS   ?= arm-none-eabi-
CC       = $(CROSS)gcc
OBJCOPY  = $(CROSS)objcopy
SIZE     = $(CROSS)size

CPUFLAGS = -mcpu=cortex-m33 -mthumb -mfloat-abi=soft
CFLAGS   = $(CPUFLAGS) -Os -Wall -Wextra -ffunction-sections -fdata-sections \
           -fno-common -fno-builtin -nostdlib
LDFLAGS  = $(CPUFLAGS) -T MCXA174.ld -nostdlib -Wl,--gc-sections \
           -Wl,-Map=build/led_test.map

SRC = main.c startup.c
OBJ = $(SRC:%.c=build/%.o)

all: build/led_test.elf build/led_test.bin build/led_test.hex
	$(SIZE) build/led_test.elf

build/%.o: %.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/led_test.elf: $(OBJ) MCXA174.ld
	$(CC) $(LDFLAGS) $(OBJ) -o $@

build/led_test.bin: build/led_test.elf
	$(OBJCOPY) -O binary $< $@

build/led_test.hex: build/led_test.elf
	$(OBJCOPY) -O ihex $< $@

# J-Link: load to flash 0x0. Device name may need adjusting to the
# exact J-Link pack entry on your machine (e.g. MCXA174VLH).
flash: build/led_test.hex
	printf 'device MCXA174VLH\nsi SWD\nspeed 4000\nconnect\nloadfile build/led_test.hex\nr\ng\nexit\n' > build/flash.jlink
	JLinkExe -CommandFile build/flash.jlink

clean:
	rm -rf build

.PHONY: all flash clean
