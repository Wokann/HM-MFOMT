GRAPHICS_RULES := graphics_file_rules.mk
FONT_DIR := graphics/others/font
FONT_FILES := $(patsubst %.bmp,%.1bpp,$(wildcard $(FONT_DIR)/*.bmp))
FONT_COMMON := $(FONT_DIR)/single_width_font.1bpp $(FONT_DIR)/double_width_font.1bpp
FONT_JP := $(FONT_DIR)/special_double_width_81cd.jp.1bpp
FONT_US := $(FONT_DIR)/special_single_width.1bpp $(FONT_DIR)/special_single_width_c3.1bpp

$(BUILD)/$(FONT_DIR)/font_data.o: $(FONT_COMMON)
$(BUILD)/$(FONT_DIR)/special_glyphs.o: $(FONT_$(LANGUAGE))

# The editor sheets use sixteen rows per cell. Only twelve are stored in ROM.
$(FONT_FILES): FONT_TRIM := trim-grid-12-from-16
$(FONT_DIR)/%.padded.1bpp: $(FONT_DIR)/%.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@

$(FONT_DIR)/single_width_font.1bpp: FONT_GRID := 16 487
$(filter $(FONT_DIR)/double_width_font%,$(FONT_FILES)): FONT_TRIM := trim-grid-16x12-from-16x16
$(filter $(FONT_DIR)/double_width_font%,$(FONT_FILES)): FONT_GRID := 32 6922
$(FONT_DIR)/special_single_width.1bpp: FONT_GRID := 14 14
$(filter $(FONT_DIR)/special_double_width_81cd%,$(FONT_FILES)): FONT_TRIM := trim-grid-16x12-from-16x16
$(filter $(FONT_DIR)/special_single_width_c3% $(FONT_DIR)/special_double_width_81cd%,$(FONT_FILES)): FONT_GRID := 1 1

$(FONT_FILES): $(FONT_DIR)/%.1bpp: $(FONT_DIR)/%.padded.1bpp $(FONT_PAD) $(GRAPHICS_RULES)
	@$(FONT_PAD) $(FONT_TRIM) $< $@ $(FONT_GRID)

CLOCK_DIR := graphics/archives/clock_indicators
CLOCK_TILES := $(patsubst %.bmp,%.4bpp,$(wildcard $(CLOCK_DIR)/*.$(REGION).bmp))
CLOCK_PALETTES := $(CLOCK_DIR)/clock_indicators_000.$(REGION).gbapal
UI_BORDER := graphics/others/text_window/border.4bpp graphics/others/text_window/border.gbapal

$(BUILD)/src/graphics.o: $(CLOCK_TILES) $(CLOCK_PALETTES) $(UI_BORDER) \
    graphics/others/clock_font/clock_status_glyphs.$(REGION).4bpp
ifeq ($(REGION),us)
$(BUILD)/src/graphics.o: graphics/others/clock_font/tail.bin
endif

# Resolve regional files in the preprocessed INCBIN paths.
REGIONAL_IMAGES := $(wildcard graphics/*/*/*.$(REGION).bmp graphics/*/*/*.$(REGION).pal)
GFX_SELECTION := $(BUILD)/graphics.sed
$(GFX_SELECTION): $(GRAPHICS_RULES) $(REGIONAL_IMAGES)
	@mkdir -p $(@D)
	@printf '%s\n' $(foreach f,$(sort $(basename $(REGIONAL_IMAGES))),'s@"$(basename $(f))\.\([148]bpp\|gbapal\)"@"$(f).\1"@g') > $@

%.4bpp: %.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@

%.gbapal: %.pal $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@

SPRITE_ARCHIVES := emotion_bubbles festival_chicken_round_label calendar_interface
ARCHIVE_SOURCES := $(foreach name,$(SPRITE_ARCHIVES),graphics/archives/$(name)/$(name).c)
$(addprefix $(BUILD)/,$(ARCHIVE_SOURCES:.c=.o)): $(BUILD)/%.o: %_tiles.$(REGION).4bpp %_palettes.gbapal
