# Build configuration follows the multi-version structure used by pret/pokeruby.

GAME_REGION ?= JP
GAME_REVISION ?= 0

# Accept the short ROM_REGION option with either lower- or upper-case codes.
ifneq ($(origin ROM_REGION),undefined)
  ifeq ($(ROM_REGION),us)
    override GAME_REGION := US
  else ifeq ($(ROM_REGION),jp)
    override GAME_REGION := JP
  else ifneq (,$(filter JP US,$(ROM_REGION)))
    override GAME_REGION := $(ROM_REGION)
  else
    $(error Unsupported ROM_REGION '$(ROM_REGION)'; expected us or jp)
  endif
endif

ifneq ($(GAME_REVISION),0)
  $(error Unsupported GAME_REVISION '$(GAME_REVISION)'; only revision 0 is verified)
endif

ifeq ($(GAME_REGION),US)
  BUILD_NAME := mfomt_us
  REGION_DIR := us
  REGION_DEFINE := ROM_REGION_US
  TITLE := HM MFOM USA
  GAME_CODE := BFGE
  MAKER_CODE := E9
  LDS := mfomt_us.lds
else ifeq ($(GAME_REGION),JP)
  BUILD_NAME := mfomt_jp
  REGION_DIR := jp
  REGION_DEFINE := ROM_REGION_JP
  TITLE := BOKUMONOGBA
  GAME_CODE := BFGJ
  MAKER_CODE := 99
  LDS := mfomt_jp.lds
else
  $(error Unsupported GAME_REGION '$(GAME_REGION)'; expected US or JP)
endif

# A single target uses the cartridge language. A pair enables I18N even when both codes match.
LANGUAGES := $(notdir $(patsubst %/script,%,$(wildcard text/*/script)))
LANGUAGE_DIR := $(or $(DISPLAY_LANGUAGE),$(REGION_DIR))
LANGUAGE_CODE := $(shell echo $(LANGUAGE_DIR) | tr 'a-z-' 'A-Z_')
BUILD_VARIANT := $(REGION_DIR)

ifneq ($(DISPLAY_LANGUAGE),)
  ifeq ($(filter $(DISPLAY_LANGUAGE),$(LANGUAGES)),)
    $(error Unsupported display language '$(DISPLAY_LANGUAGE)')
  endif
  BUILD_VARIANT := $(REGION_DIR)_$(LANGUAGE_DIR)
  BUILD_NAME := $(BUILD_NAME)_$(LANGUAGE_DIR)
  override I18N := 1
else ifeq ($(I18N),1)
  BUILD_VARIANT := $(REGION_DIR)_i18n
  BUILD_NAME := $(BUILD_NAME)_i18n
else ifeq ($(BUGFIX),1)
  BUILD_VARIANT := $(REGION_DIR)_bugfix
  BUILD_NAME := $(BUILD_NAME)_bugfix
endif

CONFIG_FLAGS := $(if $(filter 1,$(I18N)),-DI18N,$(if $(filter 1,$(BUGFIX)),-DBUGFIX))
LDS_LINK_PATH := ../../$(LDS)
