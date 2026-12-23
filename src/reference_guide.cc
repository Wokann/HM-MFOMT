#include "config.h"
#include "reference_guide.hh"

// Articles are stored in include order. The directory below uses the in-game IDs.
#include FOMT_TEXT_INCLUDE(reference_guide/000_harvest_sprite_minigames.h)
#include FOMT_TEXT_INCLUDE(reference_guide/001_festival_hints.h)
#include FOMT_TEXT_INCLUDE(reference_guide/002_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/003_television_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/004_message_window_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/005_diary_window_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/006_town_map_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/007_farm_map_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/008_tool_and_item_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/009_raising_crops.h)
#include FOMT_TEXT_INCLUDE(reference_guide/010_seasonal_crops.h)
#include FOMT_TEXT_INCLUDE(reference_guide/011_mines.h)
#include FOMT_TEXT_INCLUDE(reference_guide/012_how_to_cook.h)
#include FOMT_TEXT_INCLUDE(reference_guide/013_stamina_and_fatigue.h)
#include FOMT_TEXT_INCLUDE(reference_guide/014_sell_price.h)
#include FOMT_TEXT_INCLUDE(reference_guide/015_using_tools.h)
#include FOMT_TEXT_INCLUDE(reference_guide/016_fishing.h)
#include FOMT_TEXT_INCLUDE(reference_guide/017_animal_care.h)
#include FOMT_TEXT_INCLUDE(reference_guide/018_ngc_awl_profiles_takakura.h)
#include FOMT_TEXT_INCLUDE(reference_guide/019_ngc_awl_profiles_romana.h)
#include FOMT_TEXT_INCLUDE(reference_guide/020_ngc_awl_profiles_lumina.h)
#include FOMT_TEXT_INCLUDE(reference_guide/021_ngc_awl_profiles_sebastian.h)
#include FOMT_TEXT_INCLUDE(reference_guide/022_ngc_awl_profiles_wally.h)
#include FOMT_TEXT_INCLUDE(reference_guide/023_ngc_awl_profiles_chris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/024_ngc_awl_profiles_hugh.h)
#include FOMT_TEXT_INCLUDE(reference_guide/025_ngc_awl_profiles_grant.h)
#include FOMT_TEXT_INCLUDE(reference_guide/026_ngc_awl_profiles_samantha.h)
#include FOMT_TEXT_INCLUDE(reference_guide/027_ngc_awl_profiles_kate.h)
#include FOMT_TEXT_INCLUDE(reference_guide/028_ngc_awl_profiles_galen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/029_ngc_awl_profiles_nina.h)
#include FOMT_TEXT_INCLUDE(reference_guide/030_ngc_awl_profiles_daryl.h)
#include FOMT_TEXT_INCLUDE(reference_guide/031_ngc_awl_profiles_gustafa.h)
#include FOMT_TEXT_INCLUDE(reference_guide/032_ngc_awl_profiles_cody.h)
#include FOMT_TEXT_INCLUDE(reference_guide/033_ngc_awl_profiles_kassey.h)
#include FOMT_TEXT_INCLUDE(reference_guide/034_ngc_awl_profiles_patrick.h)
#include FOMT_TEXT_INCLUDE(reference_guide/035_ngc_awl_profiles_murray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/036_ngc_awl_profiles_tim.h)
#include FOMT_TEXT_INCLUDE(reference_guide/037_ngc_awl_profiles_ruby.h)
#include FOMT_TEXT_INCLUDE(reference_guide/038_ngc_awl_profiles_nami.h)
#include FOMT_TEXT_INCLUDE(reference_guide/039_ngc_awl_profiles_rock.h)
#include FOMT_TEXT_INCLUDE(reference_guide/040_ngc_awl_profiles_griffin.h)
#include FOMT_TEXT_INCLUDE(reference_guide/041_ngc_awl_profiles_muffy.h)
#include FOMT_TEXT_INCLUDE(reference_guide/042_ngc_awl_profiles_carter.h)
#include FOMT_TEXT_INCLUDE(reference_guide/043_ngc_awl_profiles_flora.h)
#include FOMT_TEXT_INCLUDE(reference_guide/044_ngc_awl_profiles_vesta.h)
#include FOMT_TEXT_INCLUDE(reference_guide/045_ngc_awl_profiles_marlin.h)
#include FOMT_TEXT_INCLUDE(reference_guide/046_ngc_awl_profiles_celia.h)
#include FOMT_TEXT_INCLUDE(reference_guide/047_ngc_awl_profiles_hardy.h)
#include FOMT_TEXT_INCLUDE(reference_guide/048_ngc_awl_profiles_van.h)
#include FOMT_TEXT_INCLUDE(reference_guide/049_ngc_awl_profiles_mooky.h)
#include FOMT_TEXT_INCLUDE(reference_guide/050_ngc_awl_profiles_child.h)
#include FOMT_TEXT_INCLUDE(reference_guide/051_ngc_awl_profiles_nak.h)
#include FOMT_TEXT_INCLUDE(reference_guide/052_ngc_awl_profiles_nic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/053_ngc_awl_profiles_flak.h)
#include FOMT_TEXT_INCLUDE(reference_guide/054_ngc_awl_profiles_player.h)
#include FOMT_TEXT_INCLUDE(reference_guide/055_cookbook_1.h)
#include FOMT_TEXT_INCLUDE(reference_guide/056_cookbook_2.h)
#include FOMT_TEXT_INCLUDE(reference_guide/057_cookbook_3.h)
#include FOMT_TEXT_INCLUDE(reference_guide/058_cookbook_4.h)
#include FOMT_TEXT_INCLUDE(reference_guide/059_acquiring_kitchen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/060_harvest_sprite_help.h)
#include FOMT_TEXT_INCLUDE(reference_guide/061_saibara_blacksmith.h)
#include FOMT_TEXT_INCLUDE(reference_guide/062_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/063_woodcutters_house.h)
#include FOMT_TEXT_INCLUDE(reference_guide/064_clinic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/065_aja_winery.h)
#include FOMT_TEXT_INCLUDE(reference_guide/066_dougs_inn.h)
#include FOMT_TEXT_INCLUDE(reference_guide/067_kai_seaside_lodge.h)
#include FOMT_TEXT_INCLUDE(reference_guide/068_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/069_yodel_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/070_wons_shop.h)
#include FOMT_TEXT_INCLUDE(reference_guide/071_vans_shop.h)
#include FOMT_TEXT_INCLUDE(reference_guide/072_record_player_instructions.h)
#include FOMT_TEXT_INCLUDE(reference_guide/073_bath_instructions.h)
#include FOMT_TEXT_INCLUDE(reference_guide/074_vase_instructions.h)
#include FOMT_TEXT_INCLUDE(reference_guide/075_refrigerator.h)
#include FOMT_TEXT_INCLUDE(reference_guide/076_shelf.h)
#include FOMT_TEXT_INCLUDE(reference_guide/188_staff_credits.h)
#include FOMT_TEXT_INCLUDE(reference_guide/189_useful_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/077_new_year_card_cliff_first.h)
#include FOMT_TEXT_INCLUDE(reference_guide/078_new_year_card_cliff_second.h)
#include FOMT_TEXT_INCLUDE(reference_guide/079_new_year_card_cliff_and_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/080_new_year_card_doctor.h)
#include FOMT_TEXT_INCLUDE(reference_guide/081_new_year_card_doctor_and_elli.h)
#include FOMT_TEXT_INCLUDE(reference_guide/082_new_year_card_mineral_clinic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/083_new_year_card_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/084_new_year_card_poultry_farm_lillia_and_rick.h)
#include FOMT_TEXT_INCLUDE(reference_guide/085_new_year_card_poultry_farm_player_and_rick.h)
#include FOMT_TEXT_INCLUDE(reference_guide/086_new_year_card_poultry_farm_lillia_rick_and_karen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/087_new_year_card_poultry_farm_player_and_rick_lillia.h)
#include FOMT_TEXT_INCLUDE(reference_guide/088_new_year_card_gray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/089_new_year_card_gray_well_wishes.h)
#include FOMT_TEXT_INCLUDE(reference_guide/090_new_year_card_kai.h)
#include FOMT_TEXT_INCLUDE(reference_guide/091_new_year_card_kai_and_popuri.h)
#include FOMT_TEXT_INCLUDE(reference_guide/092_new_year_card_jeff.h)
#include FOMT_TEXT_INCLUDE(reference_guide/093_new_year_card_saibara.h)
#include FOMT_TEXT_INCLUDE(reference_guide/094_new_year_card_doug.h)
#include FOMT_TEXT_INCLUDE(reference_guide/095_new_year_card_doug_to_player_and_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/096_new_year_card_carter.h)
#include FOMT_TEXT_INCLUDE(reference_guide/097_new_year_card_basil_and_anna.h)
#include FOMT_TEXT_INCLUDE(reference_guide/098_new_year_cards_may_and_barley.h)
#include FOMT_TEXT_INCLUDE(reference_guide/099_new_year_card_thomas_and_harris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/100_new_year_card_thomas_and_harris_town_safety.h)
#include FOMT_TEXT_INCLUDE(reference_guide/101_new_year_cards_manna_and_duke.h)
#include FOMT_TEXT_INCLUDE(reference_guide/102_new_year_card_ellen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/103_new_year_card_harvest_sprites.h)
#include FOMT_TEXT_INCLUDE(reference_guide/104_new_year_card_popuri.h)
#include FOMT_TEXT_INCLUDE(reference_guide/105_new_year_card_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/106_new_year_card_karen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/107_new_year_card_elli.h)
#include FOMT_TEXT_INCLUDE(reference_guide/108_new_year_card_mary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/109_notice_dougs_inn_store_hours_change.h)
#include FOMT_TEXT_INCLUDE(reference_guide/110_birthday_card_popuri.h)
#include FOMT_TEXT_INCLUDE(reference_guide/111_birthday_card_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/112_birthday_card_karen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/113_birthday_card_elli.h)
#include FOMT_TEXT_INCLUDE(reference_guide/114_birthday_card_mary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/115_birthday_card_kai.h)
#include FOMT_TEXT_INCLUDE(reference_guide/116_birthday_card_cliff.h)
#include FOMT_TEXT_INCLUDE(reference_guide/117_birthday_card_doctor.h)
#include FOMT_TEXT_INCLUDE(reference_guide/118_newborn_congratulations_kai_and_popuri.h)
#include FOMT_TEXT_INCLUDE(reference_guide/119_newborn_congratulations_cliff_and_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/120_newborn_congratulations_rick_and_karen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/121_newborn_congratulations_doctor_and_elli.h)
#include FOMT_TEXT_INCLUDE(reference_guide/122_newborn_congratulations_mary_and_gray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/123_newborn_congratulations_thomas_and_harris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/124_new_stock_supermarket_strawberry_seeds.h)
#include FOMT_TEXT_INCLUDE(reference_guide/125_new_stock_supermarket_pumpkin_seeds.h)
#include FOMT_TEXT_INCLUDE(reference_guide/126_new_stock_supermarket_spinach_seeds.h)
#include FOMT_TEXT_INCLUDE(reference_guide/127_new_stock_supermarket_blue_feather.h)
#include FOMT_TEXT_INCLUDE(reference_guide/128_new_stock_supermarket_large_rucksack.h)
#include FOMT_TEXT_INCLUDE(reference_guide/129_new_stock_mineral_clinic_bodigizer_xl.h)
#include FOMT_TEXT_INCLUDE(reference_guide/130_new_stock_mineral_clinic_turbojolt_xl.h)
#include FOMT_TEXT_INCLUDE(reference_guide/131_new_stock_saibara_blacksmith_brush.h)
#include FOMT_TEXT_INCLUDE(reference_guide/132_new_stock_saibara_blacksmith_milker.h)
#include FOMT_TEXT_INCLUDE(reference_guide/133_new_stock_saibara_blacksmith_clippers.h)
#include FOMT_TEXT_INCLUDE(reference_guide/134_notice_marys_library_day_off_change.h)
#include FOMT_TEXT_INCLUDE(reference_guide/135_message_from_harvest_goddess.h)
#include FOMT_TEXT_INCLUDE(reference_guide/136_pedometer_1_billion.h)
#include FOMT_TEXT_INCLUDE(reference_guide/137_shipped_every_product.h)
#include FOMT_TEXT_INCLUDE(reference_guide/138_caught_all_fish.h)
#include FOMT_TEXT_INCLUDE(reference_guide/139_found_all_mine_items.h)
#include FOMT_TEXT_INCLUDE(reference_guide/140_reached_lv_255.h)
#include FOMT_TEXT_INCLUDE(reference_guide/141_watched_all_tv_shows.h)
#include FOMT_TEXT_INCLUDE(reference_guide/142_rps_master.h)
#include FOMT_TEXT_INCLUDE(reference_guide/143_100_correct_guesses.h)
#include FOMT_TEXT_INCLUDE(reference_guide/144_shipped_1_billion_items.h)
#include FOMT_TEXT_INCLUDE(reference_guide/145_caught_1_billion_fish.h)
#include FOMT_TEXT_INCLUDE(reference_guide/146_saved_1_billion_g.h)
#include FOMT_TEXT_INCLUDE(reference_guide/147_entered_200th_year.h)
#include FOMT_TEXT_INCLUDE(reference_guide/148_cooked_all_recipes.h)
#include FOMT_TEXT_INCLUDE(reference_guide/149_frisbee_100_wins.h)
#include FOMT_TEXT_INCLUDE(reference_guide/150_chickens_100_wins.h)
#include FOMT_TEXT_INCLUDE(reference_guide/151_cows_100_wins.h)
#include FOMT_TEXT_INCLUDE(reference_guide/152_sheep_100_wins.h)
#include FOMT_TEXT_INCLUDE(reference_guide/153_horse_race_100_wins.h)
#include FOMT_TEXT_INCLUDE(reference_guide/154_cooking_100_wins.h)
#include FOMT_TEXT_INCLUDE(reference_guide/155_paper_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/156_cotton_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/157_leather_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/158_flower_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/159_wood_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/160_iron_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/161_copper_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/162_electronics_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/163_pottery_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/164_tin_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/165_steel_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/166_silk_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/167_lace_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/168_ivory_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/169_crystal_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/170_porcelain_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/171_silver_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/172_pearl_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/173_jade_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/174_ruby_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/175_sapphire_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/176_gold_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/177_emerald_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/178_diamond_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/179_75th_anniversary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/180_congratulations.h)
#include FOMT_TEXT_INCLUDE(reference_guide/185_invitation_from_rick.h)
#include FOMT_TEXT_INCLUDE(reference_guide/181_invitation_from_cliff.h)
#include FOMT_TEXT_INCLUDE(reference_guide/186_invitation_from_cliff_2.h)
#include FOMT_TEXT_INCLUDE(reference_guide/182_invitation_from_doctor.h)
#include FOMT_TEXT_INCLUDE(reference_guide/183_gift_from_kai.h)
#include FOMT_TEXT_INCLUDE(reference_guide/184_invitation_from_gray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/187_invitation_harvest_sprites_tea_party.h)

char const * const * const gReferenceGuideTables[] = {
    /* 0x00 */ gReferenceGuide_HarvestSpriteMinigames,
    /* 0x01 */ gReferenceGuide_FestivalHints,
    /* 0x02 */ gReferenceGuide_Controls,
    /* 0x03 */ gReferenceGuide_TelevisionControls,
    /* 0x04 */ gReferenceGuide_MessageWindowControls,
    /* 0x05 */ gReferenceGuide_DiaryWindowControls,
    /* 0x06 */ gReferenceGuide_TownMapControls,
    /* 0x07 */ gReferenceGuide_FarmMapControls,
    /* 0x08 */ gReferenceGuide_ToolAndItemControls,
    /* 0x09 */ gReferenceGuide_RaisingCrops,
    /* 0x0A */ gReferenceGuide_SeasonalCrops,
    /* 0x0B */ gReferenceGuide_Mines,
    /* 0x0C */ gReferenceGuide_HowToCook,
    /* 0x0D */ gReferenceGuide_StaminaAndFatigue,
    /* 0x0E */ gReferenceGuide_SellPrice,
    /* 0x0F */ gReferenceGuide_UsingTools,
    /* 0x10 */ gReferenceGuide_Fishing,
    /* 0x11 */ gReferenceGuide_AnimalCare,
    /* 0x12 */ gReferenceGuide_NGCAWLProfilesTakakura,
    /* 0x13 */ gReferenceGuide_NGCAWLProfilesRomana,
    /* 0x14 */ gReferenceGuide_NGCAWLProfilesLumina,
    /* 0x15 */ gReferenceGuide_NGCAWLProfilesSebastian,
    /* 0x16 */ gReferenceGuide_NGCAWLProfilesWally,
    /* 0x17 */ gReferenceGuide_NGCAWLProfilesChris,
    /* 0x18 */ gReferenceGuide_NGCAWLProfilesHugh,
    /* 0x19 */ gReferenceGuide_NGCAWLProfilesGrant,
    /* 0x1A */ gReferenceGuide_NGCAWLProfilesSamantha,
    /* 0x1B */ gReferenceGuide_NGCAWLProfilesKate,
    /* 0x1C */ gReferenceGuide_NGCAWLProfilesGalen,
    /* 0x1D */ gReferenceGuide_NGCAWLProfilesNina,
    /* 0x1E */ gReferenceGuide_NGCAWLProfilesDaryl,
    /* 0x1F */ gReferenceGuide_NGCAWLProfilesGustafa,
    /* 0x20 */ gReferenceGuide_NGCAWLProfilesCody,
    /* 0x21 */ gReferenceGuide_NGCAWLProfilesKassey,
    /* 0x22 */ gReferenceGuide_NGCAWLProfilesPatrick,
    /* 0x23 */ gReferenceGuide_NGCAWLProfilesMurray,
    /* 0x24 */ gReferenceGuide_NGCAWLProfilesTim,
    /* 0x25 */ gReferenceGuide_NGCAWLProfilesRuby,
    /* 0x26 */ gReferenceGuide_NGCAWLProfilesNami,
    /* 0x27 */ gReferenceGuide_NGCAWLProfilesRock,
    /* 0x28 */ gReferenceGuide_NGCAWLProfilesGriffin,
    /* 0x29 */ gReferenceGuide_NGCAWLProfilesMuffy,
    /* 0x2A */ gReferenceGuide_NGCAWLProfilesCarter,
    /* 0x2B */ gReferenceGuide_NGCAWLProfilesFlora,
    /* 0x2C */ gReferenceGuide_NGCAWLProfilesVesta,
    /* 0x2D */ gReferenceGuide_NGCAWLProfilesMarlin,
    /* 0x2E */ gReferenceGuide_NGCAWLProfilesCelia,
    /* 0x2F */ gReferenceGuide_NGCAWLProfilesHardy,
    /* 0x30 */ gReferenceGuide_NGCAWLProfilesVan,
    /* 0x31 */ gReferenceGuide_NGCAWLProfilesMooky,
    /* 0x32 */ gReferenceGuide_NGCAWLProfilesChild,
    /* 0x33 */ gReferenceGuide_NGCAWLProfilesNak,
    /* 0x34 */ gReferenceGuide_NGCAWLProfilesNic,
    /* 0x35 */ gReferenceGuide_NGCAWLProfilesFlak,
    /* 0x36 */ gReferenceGuide_NGCAWLProfilesPlayer,
    /* 0x37 */ gReferenceGuide_Cookbook1,
    /* 0x38 */ gReferenceGuide_Cookbook2,
    /* 0x39 */ gReferenceGuide_Cookbook3,
    /* 0x3A */ gReferenceGuide_Cookbook4,
    /* 0x3B */ gReferenceGuide_AcquiringKitchen,
    /* 0x3C */ gReferenceGuide_HarvestSpriteHelp,
    /* 0x3D */ gReferenceGuide_SaibaraBlacksmith,
    /* 0x3E */ gReferenceGuide_Supermarket,
    /* 0x3F */ gReferenceGuide_WoodcuttersHouse,
    /* 0x40 */ gReferenceGuide_Clinic,
    /* 0x41 */ gReferenceGuide_AjaWinery,
    /* 0x42 */ gReferenceGuide_DougsInn,
    /* 0x43 */ gReferenceGuide_KaiSeasideLodge,
    /* 0x44 */ gReferenceGuide_PoultryFarm,
    /* 0x45 */ gReferenceGuide_YodelFarm,
    /* 0x46 */ gReferenceGuide_WonsShop,
    /* 0x47 */ gReferenceGuide_VansShop,
    /* 0x48 */ gReferenceGuide_RecordPlayerInstructions,
    /* 0x49 */ gReferenceGuide_BathInstructions,
    /* 0x4A */ gReferenceGuide_VaseInstructions,
    /* 0x4B */ gReferenceGuide_Refrigerator,
    /* 0x4C */ gReferenceGuide_Shelf,
    /* 0x4D */ gReferenceGuide_NewYearCardCliffFirst,
    /* 0x4E */ gReferenceGuide_NewYearCardCliffSecond,
    /* 0x4F */ gReferenceGuide_NewYearCardCliffAndAnn,
    /* 0x50 */ gReferenceGuide_NewYearCardDoctor,
    /* 0x51 */ gReferenceGuide_NewYearCardDoctorAndElli,
    /* 0x52 */ gReferenceGuide_NewYearCardMineralClinic,
    /* 0x53 */ gReferenceGuide_NewYearCardPoultryFarm,
    /* 0x54 */ gReferenceGuide_NewYearCardPoultryFarmLilliaAndRick,
    /* 0x55 */ gReferenceGuide_NewYearCardPoultryFarmPlayerAndRick,
    /* 0x56 */ gReferenceGuide_NewYearCardPoultryFarmLilliaRickAndKaren,
    /* 0x57 */ gReferenceGuide_NewYearCardPoultryFarmPlayerAndRickLillia,
    /* 0x58 */ gReferenceGuide_NewYearCardGray,
    /* 0x59 */ gReferenceGuide_NewYearCardGrayWellWishes,
    /* 0x5A */ gReferenceGuide_NewYearCardKai,
    /* 0x5B */ gReferenceGuide_NewYearCardKaiAndPopuri,
    /* 0x5C */ gReferenceGuide_NewYearCardJeff,
    /* 0x5D */ gReferenceGuide_NewYearCardSaibara,
    /* 0x5E */ gReferenceGuide_NewYearCardDoug,
    /* 0x5F */ gReferenceGuide_NewYearCardDougToPlayerAndAnn,
    /* 0x60 */ gReferenceGuide_NewYearCardCarter,
    /* 0x61 */ gReferenceGuide_NewYearCardBasilAndAnna,
    /* 0x62 */ gReferenceGuide_NewYearCardsMayAndBarley,
    /* 0x63 */ gReferenceGuide_NewYearCardThomasAndHarris,
    /* 0x64 */ gReferenceGuide_NewYearCardThomasAndHarrisTownSafety,
    /* 0x65 */ gReferenceGuide_NewYearCardsMannaAndDuke,
    /* 0x66 */ gReferenceGuide_NewYearCardEllen,
    /* 0x67 */ gReferenceGuide_NewYearCardHarvestSprites,
    /* 0x68 */ gReferenceGuide_NewYearCardPopuri,
    /* 0x69 */ gReferenceGuide_NewYearCardAnn,
    /* 0x6A */ gReferenceGuide_NewYearCardKaren,
    /* 0x6B */ gReferenceGuide_NewYearCardElli,
    /* 0x6C */ gReferenceGuide_NewYearCardMary,
    /* 0x6D */ gReferenceGuide_NoticeDougsInnStoreHoursChange,
    /* 0x6E */ gReferenceGuide_BirthdayCardPopuri,
    /* 0x6F */ gReferenceGuide_BirthdayCardAnn,
    /* 0x70 */ gReferenceGuide_BirthdayCardKaren,
    /* 0x71 */ gReferenceGuide_BirthdayCardElli,
    /* 0x72 */ gReferenceGuide_BirthdayCardMary,
    /* 0x73 */ gReferenceGuide_BirthdayCardKai,
    /* 0x74 */ gReferenceGuide_BirthdayCardCliff,
    /* 0x75 */ gReferenceGuide_BirthdayCardDoctor,
    /* 0x76 */ gReferenceGuide_NewbornCongratulationsKaiAndPopuri,
    /* 0x77 */ gReferenceGuide_NewbornCongratulationsCliffAndAnn,
    /* 0x78 */ gReferenceGuide_NewbornCongratulationsRickAndKaren,
    /* 0x79 */ gReferenceGuide_NewbornCongratulationsDoctorAndElli,
    /* 0x7A */ gReferenceGuide_NewbornCongratulationsMaryAndGray,
    /* 0x7B */ gReferenceGuide_NewbornCongratulationsThomasAndHarris,
    /* 0x7C */ gReferenceGuide_NewStockSupermarketStrawberrySeeds,
    /* 0x7D */ gReferenceGuide_NewStockSupermarketPumpkinSeeds,
    /* 0x7E */ gReferenceGuide_NewStockSupermarketSpinachSeeds,
    /* 0x7F */ gReferenceGuide_NewStockSupermarketBlueFeather,
    /* 0x80 */ gReferenceGuide_NewStockSupermarketLargeRucksack,
    /* 0x81 */ gReferenceGuide_NewStockMineralClinicBodigizerXL,
    /* 0x82 */ gReferenceGuide_NewStockMineralClinicTurbojoltXL,
    /* 0x83 */ gReferenceGuide_NewStockSaibaraBlacksmithBrush,
    /* 0x84 */ gReferenceGuide_NewStockSaibaraBlacksmithMilker,
    /* 0x85 */ gReferenceGuide_NewStockSaibaraBlacksmithClippers,
    /* 0x86 */ gReferenceGuide_NoticeMarysLibraryDayOffChange,
    /* 0x87 */ gReferenceGuide_MessageFromHarvestGoddess,
    /* 0x88 */ gReferenceGuide_Pedometer1Billion,
    /* 0x89 */ gReferenceGuide_ShippedEveryProduct,
    /* 0x8A */ gReferenceGuide_CaughtAllFish,
    /* 0x8B */ gReferenceGuide_FoundAllMineItems,
    /* 0x8C */ gReferenceGuide_ReachedLv255,
    /* 0x8D */ gReferenceGuide_WatchedAllTvShows,
    /* 0x8E */ gReferenceGuide_RPSMaster,
    /* 0x8F */ gReferenceGuide_100CorrectGuesses,
    /* 0x90 */ gReferenceGuide_Shipped1BillionItems,
    /* 0x91 */ gReferenceGuide_Caught1BillionFish,
    /* 0x92 */ gReferenceGuide_Saved1BillionG,
    /* 0x93 */ gReferenceGuide_Entered200ThYear,
    /* 0x94 */ gReferenceGuide_CookedAllRecipes,
    /* 0x95 */ gReferenceGuide_Frisbee100Wins,
    /* 0x96 */ gReferenceGuide_Chickens100Wins,
    /* 0x97 */ gReferenceGuide_Cows100Wins,
    /* 0x98 */ gReferenceGuide_Sheep100Wins,
    /* 0x99 */ gReferenceGuide_HorseRace100Wins,
    /* 0x9A */ gReferenceGuide_Cooking100Wins,
    /* 0x9B */ gReferenceGuide_PaperAnniversary,
    /* 0x9C */ gReferenceGuide_CottonAnniversary,
    /* 0x9D */ gReferenceGuide_LeatherAnniversary,
    /* 0x9E */ gReferenceGuide_FlowerAnniversary,
    /* 0x9F */ gReferenceGuide_WoodAnniversary,
    /* 0xA0 */ gReferenceGuide_IronAnniversary,
    /* 0xA1 */ gReferenceGuide_CopperAnniversary,
    /* 0xA2 */ gReferenceGuide_ElectronicsAnniversary,
    /* 0xA3 */ gReferenceGuide_PotteryAnniversary,
    /* 0xA4 */ gReferenceGuide_TinAnniversary,
    /* 0xA5 */ gReferenceGuide_SteelAnniversary,
    /* 0xA6 */ gReferenceGuide_SilkAnniversary,
    /* 0xA7 */ gReferenceGuide_LaceAnniversary,
    /* 0xA8 */ gReferenceGuide_IvoryAnniversary,
    /* 0xA9 */ gReferenceGuide_CrystalAnniversary,
    /* 0xAA */ gReferenceGuide_PorcelainAnniversary,
    /* 0xAB */ gReferenceGuide_SilverAnniversary,
    /* 0xAC */ gReferenceGuide_PearlAnniversary,
    /* 0xAD */ gReferenceGuide_JadeAnniversary,
    /* 0xAE */ gReferenceGuide_RubyAnniversary,
    /* 0xAF */ gReferenceGuide_SapphireAnniversary,
    /* 0xB0 */ gReferenceGuide_GoldAnniversary,
    /* 0xB1 */ gReferenceGuide_EmeraldAnniversary,
    /* 0xB2 */ gReferenceGuide_DiamondAnniversary,
    /* 0xB3 */ gReferenceGuide_75ThAnniversary,
    /* 0xB4 */ gReferenceGuide_Congratulations,
    /* 0xB5 */ gReferenceGuide_InvitationFromCliff,
    /* 0xB6 */ gReferenceGuide_InvitationFromDoctor,
    /* 0xB7 */ gReferenceGuide_GiftFromKai,
    /* 0xB8 */ gReferenceGuide_InvitationFromGray,
    /* 0xB9 */ gReferenceGuide_InvitationFromRick,
    /* 0xBA */ gReferenceGuide_InvitationFromCliff_2,
    /* 0xBB */ gReferenceGuide_InvitationHarvestSpritesTeaParty,
    /* 0xBC */ gReferenceGuide_StaffCredits,
    /* 0xBD */ gReferenceGuide_UsefulControls,
};
