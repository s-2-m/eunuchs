NASM := nasm
CC := gcc
LD := ld
OBJCOPY := objcopy

ROOT := $(CURDIR)
SRC := boot kernel include device
BUILD := output
AUXFILES := Makefile readme.txt

CFILES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.c))
SFILES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.s))
INCLUDES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.inc))
HFILES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.h))

COBJS := $(patsubst %.c,$(BUILD)/%.o,$(CFILES))
SOBJS := $(patsubst %.s,$(BUILD)/%.bin,$(SFILES))

CPPFLAGS := -I$(ROOT) $(addprefix -I,$(SRC))
CFLAGS = -m32 -march=i386 -ffreestanding -fno-pic -fno-stack-protector -Wall -Wextra
ASFLAGS := -f bin $(addprefix -I,$(addsuffix /,$(SRC))) -I$(ROOT)/
LDFLAGS := -m elf_i386 -nostdlib --no-warn-rwx-segments -L$(ROOT)

.PHONY: all clean

all: $(BUILD)/os.img

$(BUILD):
	mkdir -p $@

$(BUILD)/%.bin: %.s $(INCLUDES)
	mkdir -p $(dir $@)
	$(NASM) $(ASFLAGS) $< -o $@

$(BUILD)/%.o: %.c $(HFILES)
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(COBJS) linker.ld
	$(LD) $(LDFLAGS) -T linker.ld -o $@ $(COBJS)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/os.img: $(SOBJS) $(BUILD)/kernel.bin
	touch $(BUILD)/os.img
	dd if=$(BUILD)/boot/boot.bin of=$(BUILD)/os.img
	dd if=$(BUILD)/kernel.bin of=$(BUILD)/os.img seek=1

clean:
	rm -rf $(BUILD)
