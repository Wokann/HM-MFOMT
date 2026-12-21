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
