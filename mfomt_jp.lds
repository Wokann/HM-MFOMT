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
    .ewram_bss 0x02000000 (NOLOAD) :
    ALIGN(4)
    {
        data/sound_data.o(ewram_data);
        src/m4a.o(ewram_data);
        __ewram_bss_end = .;
    } > EWRAM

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
        src/animal_festival_ranking.o(.rodata);
        src/frisbee_core.o(.rodata);
        src/horse_race.o(.rodata);
        src/horse_race_medal_exchange.o(.rodata);
        src/intro_story_scene.o(.rodata);
        asm/after_intro_story_scene.o(.rodata);
        text/farm_status_screen.o(.rodata);
        asm/after_farm_status_screen.o(.rodata);
        text/animal_festival_selection.o(.rodata);
        asm/after_animal_festival_selection.o(.rodata);
        text/new_game_birthday_input.o(.rodata);
        src/farm_map_screen.o(.rodata);
        src/records_screen.o(.rodata);
        src/resource_sprite_renderer.o(.rodata);
        src/scroll_menu.o(.rodata);
        src/staff_credits.o(.rodata);
        src/town_map.o(.rodata);
        src/scene_reference_page.o(.rodata);
        src/scene_poultry_farm_shop.o(.rodata);
        src/scene_supermarket.o(.rodata);
        src/scene_clinic_shop.o(.rodata);
        src/scene_inn_shop.o(.rodata);
        src/scene_won_shop.o(.rodata);
        src/scene_winery_shop.o(.rodata);
        src/scene_special_merchant_shop.o(.rodata);
        src/scene_beach_cafe_shop.o(.rodata);
        src/scene_blacksmith_shop.o(.rodata);
        src/scene_carpenter_shop.o(.rodata);
        src/scene_yodel_ranch_shop.o(.rodata);
        src/scene_refrigerator.o(.rodata);
        src/scene_rucksack.o(.rodata);
        src/scene_shelf.o(.rodata);
        src/scene_tool_chest.o(.rodata);
        src/scene_blacksmith_upgrade.o(.rodata);
        src/scene_gift_wrapping.o(.rodata);
        src/scene_gamecube_link.o(.rodata);
        src/gamecube_link_save.o(.rodata);
        src/scene_cooking.o(.rodata);
        src/cooking_recipe.o(.rodata);
        src/animal.o(.rodata);
        src/livestock_day_update_data.o(.rodata);
        src/cursed_tool.o(.rodata);
        src/map_patch_flags.o(.rodata);
        src/fishing_results_data.o(.rodata);
        src/mine_floor_items.o(.rodata);
        src/harvest_sprite.o(.rodata);
        src/character_names_empty.o(.rodata);
        src/bachelor.o(.rodata);
        src/npc_collection.o(.rodata);
        src/field_item_records.o(.rodata);
        src/scene_calendar_core.o(.rodata);
        src/scene_calendar.o(.rodata);
        src/name_entry.o(.rodata);
        src/fishing.o(.rodata);
        src/fishing_area.o(.rodata);
        src/time_of_day.o(.rodata);
        src/map_data.o(.rodata);
        src/field_render_rect_descriptors.o(.rodata);
        src/field_render_farm_house_data.o(.rodata);
        src/field_render_resource_data.o(.rodata);
        src/world_map.o(.rodata);
        src/world_saved_map.o(.rodata);
        src/bachelor_marriage_candidate_data.o(.rodata);
        src/saved_map_graphics.o(.rodata);
        asm/after_saved_map_graphics.o(.rodata);
        src/field_render_runtime_data.o(.rodata);
        src/wedding_date.o(.rodata);
        asm/after_wedding_date.o(.rodata);
        src/scene_animal_care_minigame.o(.rodata);
        asm/after_scene_animal_care_minigame_2.o(.rodata);
        src/scene_chicken_festival.o(.rodata);
        asm/after_scene_chicken_festival_2.o(.rodata);
        src/scene_harvesting_minigame.o(.rodata);
        asm/after_scene_harvesting_minigame_2.o(.rodata);
        src/scene_watering_minigame.o(.rodata);
        src/farm_degree.o(.rodata);
        src/reference_guide.o(.rodata);
        src/shop_common.o(.rodata);
        src/game_menu_panels.o(.rodata);
        src/game_menu.o(.rodata);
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
        src/map_terrain.o(.rodata);
    } > ROM = 0x00

    sound_data :
    ALIGN(4)
    {
        src/m4a.o(.rodata);
        data/sound_data.o(.rodata);
        _M4aNumMusicPlayers = ABSOLUTE((gMusicPlayerTableEnd - gMusicPlayerTable) / 12);
        asm/song_data.o(.rodata);
        data/sound_samples_extend.jp.o(.rodata);
        asm/song_data_extend.jp.o(.rodata);
    } > ROM = 0x00

    gfx_data :
    ALIGN(4)
    {
        src/farm_map_graphics.o(.rodata);
        asm/gfx_data.o(.rodata);
        graphics/archives/emotion_bubbles/emotion_bubbles.o(.rodata);
        asm/after_emotion_bubbles.o(.rodata);
        graphics/archives/festival_chicken_round_label/festival_chicken_round_label.o(.rodata);
        asm/after_festival_chicken_round_label.o(.rodata);
        src/intro_graphics.o(.rodata);
        asm/after_intro_startup.o(.rodata);
        graphics/archives/calendar_interface/calendar_interface.o(.rodata);
        asm/after_calendar_interface.o(.rodata);
        src/records_graphics.o(.rodata);
        asm/after_records_graphics.o(.rodata);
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
