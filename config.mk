# Build configuration follows the multi-version structure used by pret/pokeruby.

GAME_REGION ?= JP
GAME_REVISION ?= 0

# Accept the short REGION option with either lower- or upper-case codes.
ifneq ($(origin REGION),undefined)
  ifeq ($(REGION),us)
    override GAME_REGION := US
  else ifeq ($(REGION),jp)
    override GAME_REGION := JP
  else ifneq (,$(filter JP US,$(REGION)))
    override GAME_REGION := $(REGION)
  else
    $(error Unsupported REGION '$(REGION)'; expected us or jp)
  endif
endif

ifneq ($(GAME_REVISION),0)
  $(error Unsupported GAME_REVISION '$(GAME_REVISION)'; only revision 0 is verified)
endif

ifeq ($(GAME_REGION),US)
  BUILD_NAME := mfomt_us
  REGION_DIR := us
  REGION_DEFINE := REGION_US
  TITLE := HM MFOM USA
  GAME_CODE := BFGE
  MAKER_CODE := E9
  LDS := mfomt_us.lds
else ifeq ($(GAME_REGION),JP)
  BUILD_NAME := mfomt_jp
  REGION_DIR := jp
  REGION_DEFINE := REGION_JP
  TITLE := BOKUMONOGBA
  GAME_CODE := BFGJ
  MAKER_CODE := 99
  LDS := mfomt_jp.lds
else
  $(error Unsupported GAME_REGION '$(GAME_REGION)'; expected US or JP)
endif

LANGUAGE_DIR := $(REGION_DIR)
LANGUAGE_CODE := $(GAME_REGION)
BUILD_VARIANT := $(REGION_DIR)

LDS_LINK_PATH := ../../$(LDS)
