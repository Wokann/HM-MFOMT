AUDIO_RULES := audio_rules.mk
DIRECT_SOUND_DIR := sound/direct_sound_samples
DIRECT_SOUND_BINS := $(patsubst %.wav,%.bin,$(wildcard $(DIRECT_SOUND_DIR)/*.wav))

sound/%.bin: sound/%.wav $(WAV2AGB) $(AUDIO_RULES)
	@$(WAV2AGB) -b $< $@
