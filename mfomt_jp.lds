OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    EWRAM (w!x) : ORIGIN = 0x02000000, LENGTH = 256K
    IWRAM (w!x) : ORIGIN = 0x03000000, LENGTH = 32K
    ROM   (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
}

SECTIONS
{
    .text :
    {
        asm/rom1.o(.text);
    } > ROM

    .rodata :
    {
        asm/rom2.o(.rodata);
        text/sram_image.o(.rodata);
        asm/after_sram_image.o(.rodata);
        text/new_game_menu_1.o(.rodata);
        asm/after_new_game_menu_1.o(.rodata);
        text/new_game_menu_2.o(.rodata);
        asm/after_new_game_menu_2.o(.rodata);
        text/new_game_name_entry.o(.rodata);
        asm/after_new_game_name_entry.o(.rodata);
        text/new_game_identity.o(.rodata);
        text/new_game_name_input.o(.rodata);
        asm/after_new_game_name_input.o(.rodata);
        src/field_data.o(.rodata);
        src/shipping_bin.o(.rodata);
        src/record_player.o(.rodata);
        src/item.o(.rodata);
        text/calendar.o(.rodata);
        asm/after_calendar.o(.rodata);
        src/game_state.o(.rodata);
        text/game_scene_state.o(.rodata);
        src/screen_flash.o(.rodata);
        text/game_scene.o(.rodata);
        src/animal_data.o(.rodata);
        src/animal_actor.o(.rodata);
        src/player_actor.o(.rodata);
        src/entity_actor.o(.rodata);
        src/harvest_sprite_actor.o(.rodata);
        src/npc_entity.o(.rodata);
        src/roaming_npc_actor.o(.rodata);
        src/world_prop_entities.o(.rodata);
        src/wild_dog_actor.o(.rodata);
        src/world_ambient_sprites.o(.rodata);
        src/world_weather.o(.rodata);
        text/scene_text_variables.o(.rodata);
        src/farming_tutorial_script.o(.rodata);
        src/main_menu_data.o(.rodata);
        src/npc_schedule.o(.rodata);
        src/npc_schedule_rick.o(.rodata);
        src/npc_schedule_popuri.o(.rodata);
        src/npc_schedule_lillia.o(.rodata);
        src/npc_schedule_child.o(.rodata);
        src/npc_schedule_cliff.o(.rodata);
        src/npc_schedule_zack.o(.rodata);
        src/npc_schedule_doctor.o(.rodata);
        src/npc_schedule_gourmet.o(.rodata);
        src/npc_schedule_ellen.o(.rodata);
        src/npc_schedule_jeff.o(.rodata);
        src/npc_schedule_karen.o(.rodata);
        src/npc_schedule_sasha.o(.rodata);
        src/npc_schedule_doug.o(.rodata);
        src/npc_schedule_ann.o(.rodata);
        src/npc_schedule_lou.o(.rodata);
        src/npc_schedule_basil.o(.rodata);
        src/npc_schedule_mary.o(.rodata);
        src/npc_schedule_anna.o(.rodata);
        src/npc_schedule_won.o(.rodata);
        src/npc_schedule_thomas.o(.rodata);
        src/npc_schedule_elli.o(.rodata);
        src/npc_schedule_stu.o(.rodata);
        src/npc_schedule_duke.o(.rodata);
        src/npc_schedule_manna.o(.rodata);
        src/npc_schedule_van.o(.rodata);
        src/npc_schedule_harris.o(.rodata);
        src/npc_schedule_carter.o(.rodata);
        src/npc_schedule_kai.o(.rodata);
        src/npc_schedule_gray.o(.rodata);
        src/npc_schedule_saibara.o(.rodata);
        src/npc_schedule_gotz.o(.rodata);
        src/npc_schedule_may.o(.rodata);
        src/npc_schedule_barley.o(.rodata);
        data/scripts/script_table.o(.rodata);
        asm/rom3.o(.rodata);
        text/decimal_text.o(.rodata);
        asm/after_decimal_text.o(.rodata);
        text/frisbee_scoreboard.o(.rodata);
        asm/after_frisbee_scoreboard.o(.rodata);
        text/frisbee_core.o(.rodata);
        asm/after_frisbee_core.o(.rodata);
        text/horse_race_1.o(.rodata);
        asm/after_horse_race_1.o(.rodata);
        text/horse_race_2.o(.rodata);
        asm/after_horse_race_2.o(.rodata);
        text/horse_race_medal_exchange_1.o(.rodata);
        asm/after_horse_race_medal_exchange_1.o(.rodata);
        text/horse_race_medal_exchange_2.o(.rodata);
        asm/after_horse_race_medal_exchange_2.o(.rodata);
        text/intro_story_scene.o(.rodata);
        asm/after_intro_story_scene.o(.rodata);
        text/farm_status_screen.o(.rodata);
        asm/after_farm_status_screen.o(.rodata);
        text/animal_festival_selection.o(.rodata);
        asm/after_animal_festival_selection.o(.rodata);
        text/new_game_birthday_input.o(.rodata);
        asm/after_new_game_birthday_input.o(.rodata);
        text/records_screen.o(.rodata);
        asm/after_records_screen.o(.rodata);
        text/staff_credits.o(.rodata);
        asm/after_staff_credits.o(.rodata);
        text/town_map_1.o(.rodata);
        asm/after_town_map_1.o(.rodata);
        text/town_map_2.o(.rodata);
        asm/after_town_map_2.o(.rodata);
        text/scene_reference_page.o(.rodata);
        asm/after_scene_reference_page.o(.rodata);
        text/scene_poultry_farm_shop_1.o(.rodata);
        asm/after_scene_poultry_farm_shop_1.o(.rodata);
        text/scene_poultry_farm_shop_2.o(.rodata);
        asm/after_scene_poultry_farm_shop_2.o(.rodata);
        text/scene_supermarket_1.o(.rodata);
        asm/after_scene_supermarket_1.o(.rodata);
        text/scene_supermarket_2.o(.rodata);
        asm/after_scene_supermarket_2.o(.rodata);
        text/scene_clinic_shop.o(.rodata);
        asm/after_scene_clinic_shop.o(.rodata);
        text/scene_inn_shop_2.o(.rodata);
        asm/after_scene_inn_shop_2.o(.rodata);
        text/scene_won_shop.o(.rodata);
        asm/after_scene_won_shop.o(.rodata);
        text/scene_winery_shop.o(.rodata);
        asm/after_scene_winery_shop.o(.rodata);
        text/scene_special_merchant_shop.o(.rodata);
        asm/after_scene_special_merchant_shop.o(.rodata);
        text/scene_beach_cafe_shop_2.o(.rodata);
        asm/after_scene_beach_cafe_shop_2.o(.rodata);
        text/scene_blacksmith_shop_2.o(.rodata);
        asm/after_scene_blacksmith_shop_2.o(.rodata);
        text/scene_carpenter_shop_2.o(.rodata);
        asm/after_scene_carpenter_shop_2.o(.rodata);
        text/scene_yodel_ranch_shop_2.o(.rodata);
        asm/after_scene_yodel_ranch_shop_2.o(.rodata);
        text/cooking_recovery.o(.rodata);
        text/scene_cooking_2.o(.rodata);
        asm/after_scene_cooking_2.o(.rodata);
        text/animal.o(.rodata);
        asm/after_animal.o(.rodata);
        text/fishing_results_data.o(.rodata);
        asm/after_fishing_results_data.o(.rodata);
        text/npc_collection.o(.rodata);
        asm/after_npc_collection.o(.rodata);
        text/scene_calendar_core_1.o(.rodata);
        asm/after_scene_calendar_core_1.o(.rodata);
        text/scene_calendar_core_2.o(.rodata);
        asm/after_scene_calendar_core_2.o(.rodata);
        text/name_entry.o(.rodata);
        asm/after_name_entry.o(.rodata);
        src/scene_animal_care_minigame.o(.rodata);
        asm/after_scene_animal_care_minigame_2.o(.rodata);
        text/scene_chicken_festival_1.o(.rodata);
        asm/after_scene_chicken_festival_1.o(.rodata);
        text/scene_chicken_festival_2.o(.rodata);
        asm/after_scene_chicken_festival_2.o(.rodata);
        src/scene_harvesting_minigame.o(.rodata);
        asm/after_scene_harvesting_minigame_2.o(.rodata);
        src/scene_watering_minigame.o(.rodata);
        asm/after_scene_watering_minigame_2.o(.rodata);
        text/farm_degree.o(.rodata);
        asm/after_farm_degree.o(.rodata);
        src/reference_guide.o(.rodata);
        asm/after_guides.o(.rodata);
        text/shop_common.o(.rodata);
        asm/after_shop_common.o(.rodata);
        text/game_menu.o(.rodata);
        asm/after_game_menu.o(.rodata);
    } > ROM = 0x00

    font_data_extend :
    ALIGN(4)
    {
        graphics/others/font/special_glyphs.o(.rodata);
    } > ROM = 0x00

    map_data :
    ALIGN(4)
    {
        asm/map_terrain.o(.rodata);
    } > ROM = 0x00

    sound_data :
    ALIGN(4)
    {
        asm/m4a.o(.rodata);
        asm/sound_data.o(.rodata);
        asm/song_data.o(.rodata);
        asm/sound_samples_extend.jp.o(.rodata);
        asm/song_data_extend.jp.o(.rodata);
    } > ROM = 0x00

    gfx_data :
    ALIGN(4)
    {
        asm/gfx_data.o(.rodata);
        graphics/archives/emotion_bubbles/emotion_bubbles.o(.rodata);
        asm/after_emotion_bubbles.o(.rodata);
        graphics/archives/festival_chicken_round_label/festival_chicken_round_label.o(.rodata);
        asm/after_festival_chicken_round_label.o(.rodata);
        src/intro_graphics.o(.rodata);
        asm/after_intro_startup.o(.rodata);
        graphics/archives/calendar_interface/calendar_interface.o(.rodata);
        asm/after_calendar_interface.o(.rodata);
        src/graphics.o(.rodata);
    } > ROM = 0x00

    script_data :
    ALIGN(4)
    {
        data/scripts/scripts.o(.rodata);
    } > ROM = 0x00

    font_data :
    ALIGN(4)
    {
        graphics/others/font/font_data.o(.rodata);
    } > ROM = 0x00

    gfx_data_extend :
    ALIGN(4)
    {
        asm/gfx_data_extend.jp.o(.rodata);
    } > ROM = 0x00

    lib_rodata :
    ALIGN(4)
    {
        asm/lib_rodata.o(.rodata);
    } > ROM = 0x00

    .iwram 0x03000490 :
    {
        asm/iwram.o(.text);
    } > IWRAM AT> ROM = 0xFF

    __iwram_vma     = ADDR(.iwram);
    __iwram_vma_end = ADDR(.iwram) + SIZEOF(.iwram);
    __iwram_lma     = LOADADDR(.iwram);

    .pad :
    ALIGN(4)
    {
        LONG(0);
    } > ROM = 0xFF
}
