# toolchain
NASM := nasm
CC := gcc
LD := ld
OBJCOPY := objcopy

ROOT := $(CURDIR)

BOOTSRC := boot # first sector

SRC := device include lib kernel kernel/interrupt kernel/mm ap # everything else after

BUILD := output

AUXFILES := Makefile readme.txt

BOOTFILES := $(foreach dir,$(BOOTSRC),$(wildcard $(dir)/*.s))
BOOTINCLUDES := $(foreach dir,$(BOOTSRC),$(wildcard $(dir)/*.inc))

CFILES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.c))
SFILES := $(filter-out $(BOOTFILES),$(foreach dir,$(SRC),$(wildcard $(dir)/*.s)))
INCLUDES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.inc))
HFILES := $(foreach dir,$(SRC),$(wildcard $(dir)/*.h))

BOOTOBJS := $(patsubst %.s,$(BUILD)/%.bin,$(BOOTFILES))

COBJS := $(patsubst %.c,$(BUILD)/%.o,$(CFILES))
SOBJS := $(patsubst %.s,$(BUILD)/%.bin,$(SFILES))

BOOTASFLAGS := -f bin $(addprefix -I,$(addsuffix /,$(BOOTSRC))) -I$(ROOT)/
CPPFLAGS := -I$(ROOT) $(addprefix -I,$(SRC))
CFLAGS = -m32 -march=i386 -ffreestanding -fno-pic -fno-stack-protector -Wall -Wextra
ASFLAGS := -f elf $(addprefix -I,$(addsuffix /,$(SRC))) -I$(ROOT)/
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

$(BUILD)/kernel.elf: $(SOBJS) $(COBJS) linker.ld
	$(LD) $(LDFLAGS) -T linker.ld -o $@ $(COBJS) $(SOBJS)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/boot/boot.bin: boot/boot.s $(BOOTINCLUDES) $(BUILD)/kernel.bin
	mkdir -p $(dir $@)
	@KERNELSIZE=$$(wc -c < $(BUILD)/kernel.bin); \
	BLOCKS=$$(( (KERNELSIZE + 511) / 512 )); \
	$(NASM) $(BOOTASFLAGS) -DBLKS=$$BLOCKS $< -o $@

$(BUILD)/os.img: $(BOOTOBJS) $(BUILD)/kernel.bin
	dd if=$(BUILD)/boot/boot.bin of=$(BUILD)/os.img bs=512
	dd if=$(BUILD)/kernel.bin of=$(BUILD)/os.img seek=1 bs=512

clean:
	rm -rf $(BUILD)
