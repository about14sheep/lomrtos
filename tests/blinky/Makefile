CFLAGS = -W -Wall -Wextra -Werror -Wundef -Wshadow \
         -Wdouble-promotion -Wformat-truncation \
         -fno-common -Wconversion \
         -g3 -Os -ffunction-sections -fdata-sections \
         -I../../include \
         -I../../portable/ARM_CM4F \
         -mcpu=cortex-m4 -mthumb \
         -mfloat-abi=hard -mfpu=fpv4-sp-d16

LDFLAGS = -Tlink.ld -nostartfiles -nostdlib \
          --specs nano.specs -lc -lgcc \
          -Wl,--gc-sections \
          -Wl,-Map=firmware.elf.map

SOURCES = main.c \
          ../../kernel/tasks.c \
          ../../portable/ARM_CM4F/port.c

build: firmware.elf

firmware.elf: $(SOURCES)
	arm-none-eabi-gcc $(SOURCES) $(CFLAGS) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

flash: firmware.bin
	st-flash --reset write $< 0x08000000

clean:
	rm -f firmware.*
