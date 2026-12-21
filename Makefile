REGION ?= jp
REGIONS := jp us
BUILD := build/$(REGION)
ROM := mfomt_$(REGION)
BASE := baserom_$(REGION).gba
ifeq ($(REGION),jp)
LANGUAGE := JP
else ifeq ($(REGION),us)
LANGUAGE := US
else
$(error Unsupported REGION=$(REGION))
endif

ifneq ($(DEVKITARM),)
export PATH := $(DEVKITARM)/bin:$(PATH)
endif
ifeq ($(OS),Windows_NT)
EXE := .exe
endif
HOSTCC ?= gcc
AS := arm-none-eabi-as
LD := arm-none-eabi-ld
OBJCOPY := arm-none-eabi-objcopy
ASFLAGS := -mcpu=arm7tdmi --defsym REGION_$(LANGUAGE)=1

.PHONY: all $(REGIONS) compare clean tools
all: $(ROM).gba

$(REGIONS):
	@$(MAKE) REGION=$@ all

compare: all
	@cmp $(BASE) $(ROM).gba
	@sha1sum -c $(ROM).sha1

clean:
	$(RM) -r $(BUILD) $(ROM).gba $(ROM).elf $(ROM).map

include make_tools.mk

OBJECTS := asm/rom1.o asm/rom2.o

$(BUILD)/asm/%.o: asm/%.s $(BASE) Makefile
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@

$(ROM).elf: mfomt.lds $(addprefix $(BUILD)/,$(OBJECTS))
	cd $(BUILD) && $(LD) -T ../../$< -Map ../../$(ROM).map -o ../../$@ $(OBJECTS)

$(ROM).gba: $(ROM).elf
	$(OBJCOPY) -O binary $< $@
