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
        text/new_game_menu_1.o(.rodata);
        asm/after_new_game_menu_1.o(.rodata);
        text/new_game_menu_2.o(.rodata);
        asm/after_new_game_menu_2.o(.rodata);
        text/new_game_name_entry.o(.rodata);
        asm/after_new_game_name_entry.o(.rodata);
        text/new_game_identity.o(.rodata);
        text/new_game_name_input.o(.rodata);
        asm/after_new_game_name_input.o(.rodata);
        src/item.o(.rodata);
        asm/after_items.o(.rodata);
        text/calendar.o(.rodata);
        asm/after_calendar.o(.rodata);
        text/game_scene_state.o(.rodata);
        asm/after_game_scene_state.o(.rodata);
        text/game_scene.o(.rodata);
        asm/after_game_scene.o(.rodata);
        text/scene_text_variables.o(.rodata);
        asm/after_scene_text_variables.o(.rodata);
        text/main_menu_data.o(.rodata);
        asm/after_main_menu_data.o(.rodata);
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
        src/reference_guide.o(.rodata);
        asm/after_guides.o(.rodata);
        data/scripts/scripts.o(.rodata);
        asm/rom4.o(.rodata);
    } > ROM
}
