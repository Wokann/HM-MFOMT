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

$(REGIONS): | $(FOMTSCRIPT)
	@$(MAKE) REGION=$@ all

compare: all
	@cmp $(BASE) $(ROM).gba
	@sha1sum -c $(ROM).sha1

clean:
	$(RM) -r $(BUILD) $(ROM).gba $(ROM).elf $(ROM).map

include make_tools.mk

SCRIPT_DIR := $(BUILD)/data/scripts
SCRIPT_STAMP := $(SCRIPT_DIR)/bundle.stamp
OBJECTS := asm/rom1.o asm/rom2.o data/scripts/script_table.o asm/rom3.o data/scripts/scripts.o asm/rom4.o

-include $(SCRIPT_DIR)/scripts.d

$(SCRIPT_STAMP): Makefile $(FOMTSCRIPT) charmap.txt $(wildcard data/scripts/*.script.c) include/mfomt_scripts.h
	@mkdir -p $(@D)
	$(FOMTSCRIPT) bundle data/scripts -o $(@D) --layout packed \
		--library include/mfomt_callables.h --script-table include/mfomt_scripts.h \
		--constants include/mfomt_constants.h -I include -I text/$(REGION)/script \
		--charmap charmap.txt --dep-target $@ -D GAME_MFOMT -D REGION_$(LANGUAGE)
	@touch $@

$(SCRIPT_DIR)/script_table.o $(SCRIPT_DIR)/scripts.o: $(SCRIPT_STAMP)
	$(AS) $(ASFLAGS) $(@:.o=.s) -o $@

$(BUILD)/asm/%.o: asm/%.s $(BASE) Makefile
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@

$(ROM).elf: mfomt.lds $(addprefix $(BUILD)/,$(OBJECTS))
	cd $(BUILD) && $(LD) -T ../../$< -Map ../../$(ROM).map -o ../../$@ $(OBJECTS)

$(ROM).gba: $(ROM).elf
	$(OBJCOPY) -O binary $< $@
