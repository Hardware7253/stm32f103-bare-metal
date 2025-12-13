CC = arm-none-eabi-gcc
CFLAGS  ?= -Wall -Wextra -Werror -g3 -mcpu=cortex-m3 -mthumb -MMD -MP
LDFLAGS ?= -Tlink.ld -nostartfiles -nostdlib --specs nano.specs -lc -lgcc -lm -Wl,--gc-sections -Wl,-Map=$@.map

SRCS := $(wildcard *.c)
OBJS := $(SRCS:%.c=target/%.o)
DEPS := $(OBJS:.o=.d)

build: target/firmware.elf

target:
	mkdir -p target

target/%.o: %.c | target
	$(CC) $(CFLAGS) -c $< -o $@

target/firmware.elf: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS) 

target/firmware.bin: target/firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

flash: target/firmware.bin
	st-flash --reset write $< 0x8000000

clean:
	rm -rf target

-include $(DEPS)