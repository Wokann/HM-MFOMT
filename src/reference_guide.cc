#include "reference_guide.hh"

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
#include FOMT_TEXT_INCLUDE(reference_guide/016_about_fishing.h)
#include FOMT_TEXT_INCLUDE(reference_guide/017_caring_for_animals.h)
#include FOMT_TEXT_INCLUDE(reference_guide/018_introducing_takakura.h)
#include FOMT_TEXT_INCLUDE(reference_guide/019_introducing_romana.h)
#include FOMT_TEXT_INCLUDE(reference_guide/020_introducing_lumina.h)
#include FOMT_TEXT_INCLUDE(reference_guide/021_introducing_sebastian.h)
#include FOMT_TEXT_INCLUDE(reference_guide/022_introducing_wally.h)
#include FOMT_TEXT_INCLUDE(reference_guide/023_introducing_chris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/024_introducing_hugh.h)
#include FOMT_TEXT_INCLUDE(reference_guide/025_introducing_grant.h)
#include FOMT_TEXT_INCLUDE(reference_guide/026_introducing_samantha.h)
#include FOMT_TEXT_INCLUDE(reference_guide/027_introducing_kate.h)
#include FOMT_TEXT_INCLUDE(reference_guide/028_introducing_galen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/029_introducing_nina.h)
#include FOMT_TEXT_INCLUDE(reference_guide/030_introducing_daryl.h)
#include FOMT_TEXT_INCLUDE(reference_guide/031_introducing_gustafa.h)
#include FOMT_TEXT_INCLUDE(reference_guide/032_introducing_cody.h)
#include FOMT_TEXT_INCLUDE(reference_guide/033_introducing_kassey.h)
#include FOMT_TEXT_INCLUDE(reference_guide/034_introducing_patrick.h)
#include FOMT_TEXT_INCLUDE(reference_guide/035_introducing_murray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/036_introducing_tim.h)
#include FOMT_TEXT_INCLUDE(reference_guide/037_introducing_ruby.h)
#include FOMT_TEXT_INCLUDE(reference_guide/038_introducing_nami.h)
#include FOMT_TEXT_INCLUDE(reference_guide/039_introducing_rock.h)
#include FOMT_TEXT_INCLUDE(reference_guide/040_introducing_griffin.h)
#include FOMT_TEXT_INCLUDE(reference_guide/041_introducing_muffy.h)
#include FOMT_TEXT_INCLUDE(reference_guide/042_introducing_carter.h)
#include FOMT_TEXT_INCLUDE(reference_guide/043_introducing_flora.h)
#include FOMT_TEXT_INCLUDE(reference_guide/044_introducing_vesta.h)
#include FOMT_TEXT_INCLUDE(reference_guide/045_introducing_marlin.h)
#include FOMT_TEXT_INCLUDE(reference_guide/046_introducing_celia.h)
#include FOMT_TEXT_INCLUDE(reference_guide/047_introducing_hardy.h)
#include FOMT_TEXT_INCLUDE(reference_guide/048_introducing_van.h)
#include FOMT_TEXT_INCLUDE(reference_guide/049_introducing_mooky.h)
#include FOMT_TEXT_INCLUDE(reference_guide/050_introducing_linked_child.h)
#include FOMT_TEXT_INCLUDE(reference_guide/051_introducing_nak.h)
#include FOMT_TEXT_INCLUDE(reference_guide/052_introducing_nic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/053_introducing_flak.h)
#include FOMT_TEXT_INCLUDE(reference_guide/054_introducing_linked_farmer.h)
#include FOMT_TEXT_INCLUDE(reference_guide/055_cookbook_i.h)
#include FOMT_TEXT_INCLUDE(reference_guide/056_cookbook_ii.h)
#include FOMT_TEXT_INCLUDE(reference_guide/057_cookbook_iii.h)
#include FOMT_TEXT_INCLUDE(reference_guide/058_cookbook_iv.h)
#include FOMT_TEXT_INCLUDE(reference_guide/059_acquiring_a_kitchen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/060_help_from_the_h_sprites.h)
#include FOMT_TEXT_INCLUDE(reference_guide/061_saibara_the_blacksmith.h)
#include FOMT_TEXT_INCLUDE(reference_guide/062_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/063_woodcutter_s_house.h)
#include FOMT_TEXT_INCLUDE(reference_guide/064_mineral_town_clinic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/065_aja_winery.h)
#include FOMT_TEXT_INCLUDE(reference_guide/066_doug_s_inn.h)
#include FOMT_TEXT_INCLUDE(reference_guide/067_kai_s_seaside_lodge.h)
#include FOMT_TEXT_INCLUDE(reference_guide/068_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/069_yodel_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/070_won_s_shop.h)
#include FOMT_TEXT_INCLUDE(reference_guide/071_van_s_shop.h)
#include FOMT_TEXT_INCLUDE(reference_guide/072_record_player_instructions.h)
#include FOMT_TEXT_INCLUDE(reference_guide/073_taking_a_bath.h)
#include FOMT_TEXT_INCLUDE(reference_guide/074_using_the_vase.h)
#include FOMT_TEXT_INCLUDE(reference_guide/075_refrigerator.h)
#include FOMT_TEXT_INCLUDE(reference_guide/076_shelf.h)
#include FOMT_TEXT_INCLUDE(reference_guide/188_staff.h)
#include FOMT_TEXT_INCLUDE(reference_guide/189_useful_controls.h)
#include FOMT_TEXT_INCLUDE(reference_guide/077_cliff_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/078_cliff_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/079_card_from_cliff_and_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/080_doctor_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/081_doctor_and_elli_s.h)
#include FOMT_TEXT_INCLUDE(reference_guide/082_card_from_mineral_clinic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/083_card_from_the_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/084_card_from_the_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/085_card_from_the_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/086_card_from_the_poultry_farm.h)
#include FOMT_TEXT_INCLUDE(reference_guide/087_card_from_lillia.h)
#include FOMT_TEXT_INCLUDE(reference_guide/088_gray_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/089_gray_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/090_kai_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/091_.h)
#include FOMT_TEXT_INCLUDE(reference_guide/092_jeff_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/093_saibara_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/094_doug_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/095_doug_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/096_carter_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/097_card_from_basil_and_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/098_card_from_may_and_barley.h)
#include FOMT_TEXT_INCLUDE(reference_guide/099_card_from_thomas_and_harris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/100_card_from_thomas_and_harris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/101_card_from_manna_and_duke_s.h)
#include FOMT_TEXT_INCLUDE(reference_guide/102_ellen_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/103_card_from_the_h_sprites.h)
#include FOMT_TEXT_INCLUDE(reference_guide/104_popuri_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/105_ann_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/106_karen_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/107_elli_s_new_year_s_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/108_mary_s_new_year_card.h)
#include FOMT_TEXT_INCLUDE(reference_guide/109_notice_of_change_of.h)
#include FOMT_TEXT_INCLUDE(reference_guide/110_happy_birthday_from_popuri.h)
#include FOMT_TEXT_INCLUDE(reference_guide/111_happy_birthday_from_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/112_happy_birthday_from_karen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/113_happy_birthday_from_elli.h)
#include FOMT_TEXT_INCLUDE(reference_guide/114_happy_birthday_from_mary.h)
#include FOMT_TEXT_INCLUDE(reference_guide/115_happy_birthday_from_kai.h)
#include FOMT_TEXT_INCLUDE(reference_guide/116_happy_birthday_from_cliff.h)
#include FOMT_TEXT_INCLUDE(reference_guide/117_b_day_card_from_the_doctor.h)
#include FOMT_TEXT_INCLUDE(reference_guide/118_from_kai_popuri.h)
#include FOMT_TEXT_INCLUDE(reference_guide/119_from_cliff_ann.h)
#include FOMT_TEXT_INCLUDE(reference_guide/120_congrats_from_rick_and_karen.h)
#include FOMT_TEXT_INCLUDE(reference_guide/121_congrats_from_dr_and_elli.h)
#include FOMT_TEXT_INCLUDE(reference_guide/122_congrats_from_mary_and_gray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/123_from_thomas_harris.h)
#include FOMT_TEXT_INCLUDE(reference_guide/124_news_from_the_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/125_news_from_the_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/126_news_from_the_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/127_news_from_the_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/128_news_from_the_supermarket.h)
#include FOMT_TEXT_INCLUDE(reference_guide/129_news_from_mineral_clinic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/130_news_from_mineral_clinic.h)
#include FOMT_TEXT_INCLUDE(reference_guide/131_news_from_the_blacksmith.h)
#include FOMT_TEXT_INCLUDE(reference_guide/132_news_from_the_blacksmith.h)
#include FOMT_TEXT_INCLUDE(reference_guide/133_news_from_the_blacksmith.h)
#include FOMT_TEXT_INCLUDE(reference_guide/134_notice_of_change_of_day_off.h)
#include FOMT_TEXT_INCLUDE(reference_guide/135_message_from_h_g.h)
#include FOMT_TEXT_INCLUDE(reference_guide/136_pedometer_1_billion.h)
#include FOMT_TEXT_INCLUDE(reference_guide/137_shipped_all_crops.h)
#include FOMT_TEXT_INCLUDE(reference_guide/138_caught_all_fish.h)
#include FOMT_TEXT_INCLUDE(reference_guide/139_found_all_mine_items.h)
#include FOMT_TEXT_INCLUDE(reference_guide/140_reached_lv_255.h)
#include FOMT_TEXT_INCLUDE(reference_guide/141_watched_all_tv_shows.h)
#include FOMT_TEXT_INCLUDE(reference_guide/142_r_p_s_master.h)
#include FOMT_TEXT_INCLUDE(reference_guide/143_100_correct_guesses.h)
#include FOMT_TEXT_INCLUDE(reference_guide/144_shipped_1_billion_crops.h)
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
#include FOMT_TEXT_INCLUDE(reference_guide/186_invitation_from_cliff.h)
#include FOMT_TEXT_INCLUDE(reference_guide/182_invitation_from_doctor.h)
#include FOMT_TEXT_INCLUDE(reference_guide/183_gift_from_kai.h)
#include FOMT_TEXT_INCLUDE(reference_guide/184_invitation_form_gray.h)
#include FOMT_TEXT_INCLUDE(reference_guide/187_invitation_from_the_h_s.h)

char const *const *const gReferenceGuideTables[] = {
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
    /* 0x10 */ gReferenceGuide_AboutFishing,
    /* 0x11 */ gReferenceGuide_CaringForAnimals,
    /* 0x12 */ gReferenceGuide_IntroducingTakakura,
    /* 0x13 */ gReferenceGuide_IntroducingRomana,
    /* 0x14 */ gReferenceGuide_IntroducingLumina,
    /* 0x15 */ gReferenceGuide_IntroducingSebastian,
    /* 0x16 */ gReferenceGuide_IntroducingWally,
    /* 0x17 */ gReferenceGuide_IntroducingChris,
    /* 0x18 */ gReferenceGuide_IntroducingHugh,
    /* 0x19 */ gReferenceGuide_IntroducingGrant,
    /* 0x1A */ gReferenceGuide_IntroducingSamantha,
    /* 0x1B */ gReferenceGuide_IntroducingKate,
    /* 0x1C */ gReferenceGuide_IntroducingGalen,
    /* 0x1D */ gReferenceGuide_IntroducingNina,
    /* 0x1E */ gReferenceGuide_IntroducingDaryl,
    /* 0x1F */ gReferenceGuide_IntroducingGustafa,
    /* 0x20 */ gReferenceGuide_IntroducingCody,
    /* 0x21 */ gReferenceGuide_IntroducingKassey,
    /* 0x22 */ gReferenceGuide_IntroducingPatrick,
    /* 0x23 */ gReferenceGuide_IntroducingMurray,
    /* 0x24 */ gReferenceGuide_IntroducingTim,
    /* 0x25 */ gReferenceGuide_IntroducingRuby,
    /* 0x26 */ gReferenceGuide_IntroducingNami,
    /* 0x27 */ gReferenceGuide_IntroducingRock,
    /* 0x28 */ gReferenceGuide_IntroducingGriffin,
    /* 0x29 */ gReferenceGuide_IntroducingMuffy,
    /* 0x2A */ gReferenceGuide_IntroducingCarter,
    /* 0x2B */ gReferenceGuide_IntroducingFlora,
    /* 0x2C */ gReferenceGuide_IntroducingVesta,
    /* 0x2D */ gReferenceGuide_IntroducingMarlin,
    /* 0x2E */ gReferenceGuide_IntroducingCelia,
    /* 0x2F */ gReferenceGuide_IntroducingHardy,
    /* 0x30 */ gReferenceGuide_IntroducingVan,
    /* 0x31 */ gReferenceGuide_IntroducingMooky,
    /* 0x32 */ gReferenceGuide_IntroducingLinkedChild,
    /* 0x33 */ gReferenceGuide_IntroducingNak,
    /* 0x34 */ gReferenceGuide_IntroducingNic,
    /* 0x35 */ gReferenceGuide_IntroducingFlak,
    /* 0x36 */ gReferenceGuide_IntroducingLinkedFarmer,
    /* 0x37 */ gReferenceGuide_CookbookI,
    /* 0x38 */ gReferenceGuide_CookbookIi,
    /* 0x39 */ gReferenceGuide_CookbookIii,
    /* 0x3A */ gReferenceGuide_CookbookIv,
    /* 0x3B */ gReferenceGuide_AcquiringAKitchen,
    /* 0x3C */ gReferenceGuide_HelpFromTheHSprites,
    /* 0x3D */ gReferenceGuide_SaibaraTheBlacksmith,
    /* 0x3E */ gReferenceGuide_Supermarket,
    /* 0x3F */ gReferenceGuide_WoodcutterSHouse,
    /* 0x40 */ gReferenceGuide_MineralTownClinic,
    /* 0x41 */ gReferenceGuide_AjaWinery,
    /* 0x42 */ gReferenceGuide_DougSInn,
    /* 0x43 */ gReferenceGuide_KaiSSeasideLodge,
    /* 0x44 */ gReferenceGuide_PoultryFarm,
    /* 0x45 */ gReferenceGuide_YodelFarm,
    /* 0x46 */ gReferenceGuide_WonSShop,
    /* 0x47 */ gReferenceGuide_VanSShop,
    /* 0x48 */ gReferenceGuide_RecordPlayerInstructions,
    /* 0x49 */ gReferenceGuide_TakingABath,
    /* 0x4A */ gReferenceGuide_UsingTheVase,
    /* 0x4B */ gReferenceGuide_Refrigerator,
    /* 0x4C */ gReferenceGuide_Shelf,
    /* 0x4D */ gReferenceGuide_CliffSNewYearCard,
    /* 0x4E */ gReferenceGuide_CliffSNewYearCard_2,
    /* 0x4F */ gReferenceGuide_CardFromCliffAndAnn,
    /* 0x50 */ gReferenceGuide_DoctorSNewYearCard,
    /* 0x51 */ gReferenceGuide_DoctorAndElliS,
    /* 0x52 */ gReferenceGuide_CardFromMineralClinic,
    /* 0x53 */ gReferenceGuide_CardFromThePoultryFarm,
    /* 0x54 */ gReferenceGuide_CardFromThePoultryFarm_2,
    /* 0x55 */ gReferenceGuide_CardFromThePoultryFarm_3,
    /* 0x56 */ gReferenceGuide_CardFromThePoultryFarm_4,
    /* 0x57 */ gReferenceGuide_CardFromLillia,
    /* 0x58 */ gReferenceGuide_GraySNewYearCard,
    /* 0x59 */ gReferenceGuide_GraySNewYearCard_2,
    /* 0x5A */ gReferenceGuide_KaiSNewYearCard,
    /* 0x5B */ gReferenceGuide_,
    /* 0x5C */ gReferenceGuide_JeffSNewYearCard,
    /* 0x5D */ gReferenceGuide_SaibaraSNewYearCard,
    /* 0x5E */ gReferenceGuide_DougSNewYearCard,
    /* 0x5F */ gReferenceGuide_DougSNewYearCard_2,
    /* 0x60 */ gReferenceGuide_CarterSNewYearCard,
    /* 0x61 */ gReferenceGuide_CardFromBasilAndAnn,
    /* 0x62 */ gReferenceGuide_CardFromMayAndBarley,
    /* 0x63 */ gReferenceGuide_CardFromThomasAndHarris,
    /* 0x64 */ gReferenceGuide_CardFromThomasAndHarris_2,
    /* 0x65 */ gReferenceGuide_CardFromMannaAndDukeS,
    /* 0x66 */ gReferenceGuide_EllenSNewYearCard,
    /* 0x67 */ gReferenceGuide_CardFromTheHSprites,
    /* 0x68 */ gReferenceGuide_PopuriSNewYearCard,
    /* 0x69 */ gReferenceGuide_AnnSNewYearCard,
    /* 0x6A */ gReferenceGuide_KarenSNewYearCard,
    /* 0x6B */ gReferenceGuide_ElliSNewYearSCard,
    /* 0x6C */ gReferenceGuide_MarySNewYearCard,
    /* 0x6D */ gReferenceGuide_NoticeOfChangeOf,
    /* 0x6E */ gReferenceGuide_HappyBirthdayFromPopuri,
    /* 0x6F */ gReferenceGuide_HappyBirthdayFromAnn,
    /* 0x70 */ gReferenceGuide_HappyBirthdayFromKaren,
    /* 0x71 */ gReferenceGuide_HappyBirthdayFromElli,
    /* 0x72 */ gReferenceGuide_HappyBirthdayFromMary,
    /* 0x73 */ gReferenceGuide_HappyBirthdayFromKai,
    /* 0x74 */ gReferenceGuide_HappyBirthdayFromCliff,
    /* 0x75 */ gReferenceGuide_BDayCardFromTheDoctor,
    /* 0x76 */ gReferenceGuide_FromKaiPopuri,
    /* 0x77 */ gReferenceGuide_FromCliffAnn,
    /* 0x78 */ gReferenceGuide_CongratsFromRickAndKaren,
    /* 0x79 */ gReferenceGuide_CongratsFromDrAndElli,
    /* 0x7A */ gReferenceGuide_CongratsFromMaryAndGray,
    /* 0x7B */ gReferenceGuide_FromThomasHarris,
    /* 0x7C */ gReferenceGuide_NewsFromTheSupermarket,
    /* 0x7D */ gReferenceGuide_NewsFromTheSupermarket_2,
    /* 0x7E */ gReferenceGuide_NewsFromTheSupermarket_3,
    /* 0x7F */ gReferenceGuide_NewsFromTheSupermarket_4,
    /* 0x80 */ gReferenceGuide_NewsFromTheSupermarket_5,
    /* 0x81 */ gReferenceGuide_NewsFromMineralClinic,
    /* 0x82 */ gReferenceGuide_NewsFromMineralClinic_2,
    /* 0x83 */ gReferenceGuide_NewsFromTheBlacksmith,
    /* 0x84 */ gReferenceGuide_NewsFromTheBlacksmith_2,
    /* 0x85 */ gReferenceGuide_NewsFromTheBlacksmith_3,
    /* 0x86 */ gReferenceGuide_NoticeOfChangeOfDayOff,
    /* 0x87 */ gReferenceGuide_MessageFromHG,
    /* 0x88 */ gReferenceGuide_Pedometer1Billion,
    /* 0x89 */ gReferenceGuide_ShippedAllCrops,
    /* 0x8A */ gReferenceGuide_CaughtAllFish,
    /* 0x8B */ gReferenceGuide_FoundAllMineItems,
    /* 0x8C */ gReferenceGuide_ReachedLv255,
    /* 0x8D */ gReferenceGuide_WatchedAllTvShows,
    /* 0x8E */ gReferenceGuide_RPSMaster,
    /* 0x8F */ gReferenceGuide_100CorrectGuesses,
    /* 0x90 */ gReferenceGuide_Shipped1BillionCrops,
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
    /* 0xB8 */ gReferenceGuide_InvitationFormGray,
    /* 0xB9 */ gReferenceGuide_InvitationFromRick,
    /* 0xBA */ gReferenceGuide_InvitationFromCliff_2,
    /* 0xBB */ gReferenceGuide_InvitationFromTheHS,
    /* 0xBC */ gReferenceGuide_Staff,
    /* 0xBD */ gReferenceGuide_UsefulControls,
};
