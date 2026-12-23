# Host tools used by the ROM build.

# ROM header values live in config.mk, as in pret/pokeruby.  The small host
# tool writes them only after objcopy has produced the flat GBA image.
GBAFIX_DIR := tools/gbafix
GBAFIX := $(GBAFIX_DIR)/gbafix$(EXE)

# Host-side graphics tools.  gbagfx is vendored from pokeemerald under its
# original licence; fontpad only bridges FoMT's 8x12 1bpp glyph records to
# gbagfx's 8x8-tile input for the authored BMP sheets.
GFX_TOOL_DIR := tools/gbagfx
GFX_TOOL := $(GFX_TOOL_DIR)/gbagfx$(EXE)
FOMT_LZ_TOOL_DIR := tools/fomt-lz
FOMT_LZ_TOOL := $(FOMT_LZ_TOOL_DIR)/fomt-lz$(EXE)
GFX_TOOL_SOURCES := $(wildcard $(GFX_TOOL_DIR)/*.c $(GFX_TOOL_DIR)/*.h) $(GFX_TOOL_DIR)/Makefile
MAPCOMPILER := tools/mapcompiler/mapcompiler$(EXE)
SCANINC_DIR := tools/scaninc
SCANINC := $(SCANINC_DIR)/scaninc$(EXE)
SCANINC_SOURCES := $(wildcard $(SCANINC_DIR)/*.cpp $(SCANINC_DIR)/*.h) $(SCANINC_DIR)/Makefile
FONT_PAD_DIR := tools/fontpad
FONT_PAD := $(FONT_PAD_DIR)/fontpad$(EXE)
OAM_PACK_DIR := tools/oam_pack
OAM_PACK := $(OAM_PACK_DIR)/oam_pack$(EXE)
GFX_RANGE_VERIFY := tools/verify-gfx-range$(EXE)

TEXT_TOOL_DIR := tools/textproc
TEXT_TOOL := $(TEXT_TOOL_DIR)/fomt-text$(EXE)
TEXT_PREPROC := $(TEXT_TOOL_DIR)/fomt-preproc$(EXE)
TEXT_TOOLS := $(TEXT_TOOL) $(TEXT_PREPROC)

FOMTSCRIPT_DIR := tools/fomtscript
FOMTSCRIPT := $(FOMTSCRIPT_DIR)/fomtscript$(EXE)
FOMTSCRIPT_SOURCES := $(filter-out $(FOMTSCRIPT_DIR)/src/check.cc,$(wildcard $(FOMTSCRIPT_DIR)/src/*.cc)) \
    $(wildcard $(FOMTSCRIPT_DIR)/src/*.hh) $(FOMTSCRIPT_DIR)/include/script_opcodes.h $(FOMTSCRIPT_DIR)/Makefile

MID2AGB := tools/mid2agb/mid2agb$(EXE)
WAV2AGB := tools/wav2agb/wav2agb$(EXE)

tools:
	@$(MAKE) -C tools HOSTCC="$(HOSTCC)"

$(TEXT_TOOLS): $(TEXT_TOOL_DIR)/fomt_text.cpp $(TEXT_TOOL_DIR)/fomt_preproc.cpp $(TEXT_TOOL_DIR)/Makefile
	@$(MAKE) -C $(TEXT_TOOL_DIR) $(notdir $@)

$(GBAFIX): $(GBAFIX_DIR)/gbafix.c $(GBAFIX_DIR)/Makefile
	@$(MAKE) -C $(GBAFIX_DIR) $(notdir $@)

$(MAPCOMPILER): tools/mapcompiler/mapcompiler.cpp tools/mapcompiler/nlohmann/json.hpp tools/mapcompiler/Makefile
	@$(MAKE) -C tools/mapcompiler $(notdir $@)

$(SCANINC): $(SCANINC_SOURCES)
	@$(MAKE) -C $(SCANINC_DIR) $(notdir $@)

$(FOMTSCRIPT): $(FOMTSCRIPT_SOURCES)
	@$(MAKE) -C $(FOMTSCRIPT_DIR) $(notdir $@)

$(FOMT_LZ_TOOL): $(FOMT_LZ_TOOL_DIR)/fomt_lz.c $(FOMT_LZ_TOOL_DIR)/Makefile
	@$(MAKE) -C $(FOMT_LZ_TOOL_DIR) HOSTCC="$(HOSTCC)" $(notdir $@)

$(GFX_RANGE_VERIFY): tools/verify_gfx_range.c tools/Makefile
	@$(MAKE) -C tools HOSTCC="$(HOSTCC)" $(notdir $@)

$(GFX_TOOL): $(GFX_TOOL_SOURCES)
	@$(MAKE) -C $(GFX_TOOL_DIR)

$(FONT_PAD): $(FONT_PAD_DIR)/fontpad.c $(FONT_PAD_DIR)/Makefile
	@$(MAKE) -C $(FONT_PAD_DIR)

$(OAM_PACK): $(OAM_PACK_DIR)/oam_pack.c $(OAM_PACK_DIR)/Makefile
	@$(MAKE) -C $(OAM_PACK_DIR)

$(MID2AGB): $(wildcard tools/mid2agb/*.cpp tools/mid2agb/*.h) tools/mid2agb/Makefile
	@$(MAKE) -C tools/mid2agb $(notdir $@)

$(WAV2AGB): $(wildcard tools/wav2agb/*.cpp tools/wav2agb/*.h) tools/wav2agb/Makefile
	@$(MAKE) -C tools/wav2agb $(notdir $@)
