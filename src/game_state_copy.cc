#include "game_state.hh"

#include <algorithm>

GameStateSaveImage::GameStateSaveImage(GameStateSaveImage const & other)
    : owns_mountain_cottage(other.owns_mountain_cottage),
      owns_town_cottage(other.owns_town_cottage),
      owns_seaside_cottage(other.owns_seaside_cottage),
      obtained_mythic_tool(other.obtained_mythic_tool),
      offered_small_fish_at_beach(other.offered_small_fish_at_beach),
      preserved_save_flags(other.preserved_save_flags),
      sprite_harvesting_record(other.sprite_harvesting_record),
      sprite_animal_care_record(other.sprite_animal_care_record),
      sprite_watering_record(other.sprite_watering_record),
      mountain_cottage_fireplace_lit(other.mountain_cottage_fireplace_lit),
      town_cottage_fireplace_lit(other.town_cottage_fireplace_lit),
      clock(other.clock),
      farm(other.farm),
      money_account(other.money_account),
      farmer(other.farmer),
      dog(other.dog),
      shipping_basket(other.shipping_basket),
      ball_location(other.ball_location),
      npcs(other.npcs),
      event_state(other.event_state),
      link_record(other.link_record),
      display_options(other.display_options),
      cooking_recipes(other.cooking_recipes),
      horse_race(other.horse_race),
      animal_festival_opponents(other.animal_festival_opponents),
      tv_shopping(other.tv_shopping),
      fishing_records(other.fishing_records),
      mine_floor(other.mine_floor),
      cursed_tools(other.cursed_tools),
      ambient_records(other.ambient_records),
      scripted_npc_control(other.scripted_npc_control),
      shooting_star_shipping_bonus(other.shooting_star_shipping_bonus),
      field_items(other.field_items),
      map_patch_flags(other.map_patch_flags),
      wild_dog(other.wild_dog)
{
}

GameStateSaveImage::~GameStateSaveImage()
{
}

GameEventState::GameEventState(GameEventState const & other)
{
    u16 * destination = registered_variables.values;
    u32 count = other.registered_variables.count;
    u16 const * first = other.registered_variables.values;
    // Form the byte displacement before adding the list base.
    u16 const * last = reinterpret_cast<u16 const *>(
        count * sizeof(*first) + reinterpret_cast<uptr>(first));
    if (last != first)
        std::copy(first, last, destination);
    registered_variables.count = count;
    active_romance_event = other.active_romance_event;

    rick_black_heart_event_choice = other.rick_black_heart_event_choice;
    rick_purple_heart_event_choice = other.rick_purple_heart_event_choice;
    rick_blue_heart_event_choice = other.rick_blue_heart_event_choice;
    rick_nickname_event_state = other.rick_nickname_event_state;
    kai_purple_heart_event_choice = other.kai_purple_heart_event_choice;
    stu_and_may_schedules_disabled = other.stu_and_may_schedules_disabled;
    kai_yellow_heart_event_choice = other.kai_yellow_heart_event_choice;
    kai_nickname_event_state = other.kai_nickname_event_state;
    cliff_unknown_after_purple_heart = other.cliff_unknown_after_purple_heart;
    cliff_unknown_after_blue_heart = other.cliff_unknown_after_blue_heart;
    cliff_yellow_heart_event_choice = other.cliff_yellow_heart_event_choice;
    cliff_nickname_event_state = other.cliff_nickname_event_state;
    gray_purple_heart_event_choice = other.gray_purple_heart_event_choice;
    gray_yellow_heart_event_choice = other.gray_yellow_heart_event_choice;
    gray_nickname_event_state = other.gray_nickname_event_state;
    doctor_black_heart_event_choice = other.doctor_black_heart_event_choice;
    doctor_unknown_after_blue_heart = other.doctor_unknown_after_blue_heart;
    doctor_yellow_heart_event_choice = other.doctor_yellow_heart_event_choice;
    doctor_nickname_event_state = other.doctor_nickname_event_state;

    rick_karen_wedding_attendance_deferred = other.rick_karen_wedding_attendance_deferred;
    rick_karen_wedding_missed = other.rick_karen_wedding_missed;
    popuri_kai_wedding_attendance_deferred = other.popuri_kai_wedding_attendance_deferred;
    popuri_kai_wedding_missed = other.popuri_kai_wedding_missed;
    ann_cliff_wedding_attendance_deferred = other.ann_cliff_wedding_attendance_deferred;
    ann_cliff_wedding_missed = other.ann_cliff_wedding_missed;
    mary_gray_wedding_attendance_deferred = other.mary_gray_wedding_attendance_deferred;
    mary_gray_wedding_missed = other.mary_gray_wedding_missed;
    elli_doctor_wedding_attendance_deferred = other.elli_doctor_wedding_attendance_deferred;
    elli_doctor_wedding_missed = other.elli_doctor_wedding_missed;

    tv_shopping_refrigerator_delivery_state = other.tv_shopping_refrigerator_delivery_state;
    tv_shopping_shelf_delivery_state = other.tv_shopping_shelf_delivery_state;
    tv_shopping_kitchen_delivery_state = other.tv_shopping_kitchen_delivery_state;
    tv_shopping_carpet_delivery_state = other.tv_shopping_carpet_delivery_state;
    tv_shopping_large_bed_delivery_state = other.tv_shopping_large_bed_delivery_state;
    tv_shopping_knife_delivery_state = other.tv_shopping_knife_delivery_state;
    tv_shopping_frying_pan_delivery_state = other.tv_shopping_frying_pan_delivery_state;
    tv_shopping_pot_delivery_state = other.tv_shopping_pot_delivery_state;
    tv_shopping_mixer_delivery_state = other.tv_shopping_mixer_delivery_state;
    tv_shopping_whisk_delivery_state = other.tv_shopping_whisk_delivery_state;
    tv_shopping_rolling_pin_delivery_state = other.tv_shopping_rolling_pin_delivery_state;
    tv_shopping_oven_delivery_state = other.tv_shopping_oven_delivery_state;
    tv_shopping_seasoning_set_delivery_state = other.tv_shopping_seasoning_set_delivery_state;
    tv_shopping_power_berry_delivery_state = other.tv_shopping_power_berry_delivery_state;
    tv_shopping_mirror_delivery_state = other.tv_shopping_mirror_delivery_state;
    tv_shopping_clock_delivery_state = other.tv_shopping_clock_delivery_state;

    kai_anniversary_event_state = other.kai_anniversary_event_state;
    kai_anniversary_morning_reminder_state = other.kai_anniversary_morning_reminder_state;
    cliff_anniversary_event_state = other.cliff_anniversary_event_state;
    cliff_anniversary_morning_reminder_state = other.cliff_anniversary_morning_reminder_state;
    doctor_anniversary_event_state = other.doctor_anniversary_event_state;
    doctor_anniversary_morning_reminder_state = other.doctor_anniversary_morning_reminder_state;
    rick_anniversary_event_state = other.rick_anniversary_event_state;
    rick_anniversary_morning_reminder_state = other.rick_anniversary_morning_reminder_state;
    gray_anniversary_event_state = other.gray_anniversary_event_state;
    gray_anniversary_morning_reminder_state = other.gray_anniversary_morning_reminder_state;
    kai_child_birthday_event_state = other.kai_child_birthday_event_state;
    cliff_child_birthday_event_state = other.cliff_child_birthday_event_state;
    doctor_child_birthday_event_state = other.doctor_child_birthday_event_state;
    rick_child_birthday_event_state = other.rick_child_birthday_event_state;
    gray_child_birthday_event_state = other.gray_child_birthday_event_state;
    kai_family_event_child_stage_1_state = other.kai_family_event_child_stage_1_state;
    cliff_family_event_child_stage_1_state = other.cliff_family_event_child_stage_1_state;
    doctor_family_event_child_stage_1_state = other.doctor_family_event_child_stage_1_state;
    rick_family_event_child_stage_1_state = other.rick_family_event_child_stage_1_state;
    gray_family_event_child_stage_1_state = other.gray_family_event_child_stage_1_state;
    kai_family_event_child_stage_2_state = other.kai_family_event_child_stage_2_state;
    cliff_family_event_child_stage_2_state = other.cliff_family_event_child_stage_2_state;
    doctor_family_event_child_stage_2_state = other.doctor_family_event_child_stage_2_state;
    rick_family_event_child_stage_2_state = other.rick_family_event_child_stage_2_state;
    gray_family_event_child_stage_2_state = other.gray_family_event_child_stage_2_state;
    kai_pregnancy_event_state = other.kai_pregnancy_event_state;
    cliff_pregnancy_event_state = other.cliff_pregnancy_event_state;
    doctor_pregnancy_event_state = other.doctor_pregnancy_event_state;
    rick_pregnancy_event_state = other.rick_pregnancy_event_state;
    gray_pregnancy_event_state = other.gray_pregnancy_event_state;
    kai_childbirth_event_state = other.kai_childbirth_event_state;
    cliff_childbirth_event_state = other.cliff_childbirth_event_state;
    doctor_childbirth_event_state = other.doctor_childbirth_event_state;
    rick_childbirth_event_state = other.rick_childbirth_event_state;
    gray_childbirth_event_state = other.gray_childbirth_event_state;
    kai_child_first_steps_event_state = other.kai_child_first_steps_event_state;
    cliff_child_first_steps_event_state = other.cliff_child_first_steps_event_state;
    doctor_child_first_steps_event_state = other.doctor_child_first_steps_event_state;
    rick_child_first_steps_event_state = other.rick_child_first_steps_event_state;
    gray_child_first_steps_event_state = other.gray_child_first_steps_event_state;
    kai_spouse_collapse_event_state = other.kai_spouse_collapse_event_state;
    cliff_spouse_collapse_event_state = other.cliff_spouse_collapse_event_state;
    doctor_spouse_collapse_event_state = other.doctor_spouse_collapse_event_state;
    rick_spouse_collapse_event_state = other.rick_spouse_collapse_event_state;
    gray_spouse_collapse_event_state = other.gray_spouse_collapse_event_state;
    kai_child_injury_event_state = other.kai_child_injury_event_state;
    cliff_child_injury_event_state = other.cliff_child_injury_event_state;
    doctor_child_injury_event_state = other.doctor_child_injury_event_state;
    rick_child_injury_event_state = other.rick_child_injury_event_state;
    gray_child_injury_event_state = other.gray_child_injury_event_state;

    barley_foal_offer_event_state = other.barley_foal_offer_event_state;
    barley_horse_year_evaluation_event_state = other.barley_horse_year_evaluation_event_state;
    festival_horse_race_power_berry_obtained = other.festival_horse_race_power_berry_obtained;
    frisbee_tournament_power_berry_obtained = other.frisbee_tournament_power_berry_obtained;
    days_since_failed_horse_year_evaluation = other.days_since_failed_horse_year_evaluation;
    barley_replacement_foal_event_state = other.barley_replacement_foal_event_state;
    event_guard_state_001 = other.event_guard_state_001;
    event_guard_state_002 = other.event_guard_state_002;
    festival_day_announcement_event_state = other.festival_day_announcement_event_state;
    player_collapse_recovery_event_state = other.player_collapse_recovery_event_state;
    rick_and_popuri_rush_to_sick_lillia_event_state = other.rick_and_popuri_rush_to_sick_lillia_event_state;
    rick_and_popuri_sick_lillia_followup_state = other.rick_and_popuri_sick_lillia_followup_state;
    lillia_reads_rods_letter_event_state = other.lillia_reads_rods_letter_event_state;
    rick_confronts_kai_about_popuri_event_state = other.rick_confronts_kai_about_popuri_event_state;
    karen_comforts_lonely_rick_event_state = other.karen_comforts_lonely_rick_event_state;
    popuri_asks_kai_for_necklace_event_state = other.popuri_asks_kai_for_necklace_event_state;
    popuri_plans_lillia_birthday_gift_event_state = other.popuri_plans_lillia_birthday_gift_event_state;
    barley_and_doug_discuss_joannas_phone_call_event_state =
        other.barley_and_doug_discuss_joannas_phone_call_event_state;
    event_guard_state_003 = other.event_guard_state_003;
    event_guard_state_004 = other.event_guard_state_004;
    may_phone_call_with_joanna_event_state = other.may_phone_call_with_joanna_event_state;
    saibara_visits_ellen_event_1_state = other.saibara_visits_ellen_event_1_state;
    saibara_visits_ellen_event_2_state = other.saibara_visits_ellen_event_2_state;
    gray_and_kai_friendship_event_state = other.gray_and_kai_friendship_event_state;
    event_guard_state_005 = other.event_guard_state_005;
    duke_grape_harvest_invitation_event_state = other.duke_grape_harvest_invitation_event_state;
    told_cliff_about_grape_harvest_job = other.told_cliff_about_grape_harvest_job;
    told_gray_about_grape_harvest_job = other.told_gray_about_grape_harvest_job;
    told_basil_about_grape_harvest_job = other.told_basil_about_grape_harvest_job;
    told_jeff_about_grape_harvest_job = other.told_jeff_about_grape_harvest_job;
    told_carter_about_grape_harvest_job = other.told_carter_about_grape_harvest_job;
    cliff_permanent_winery_job_event_state = other.cliff_permanent_winery_job_event_state;
    cliff_winery_employment_status = other.cliff_winery_employment_status;
    duke_and_manna_missing_juice_argument_event_state =
        other.duke_and_manna_missing_juice_argument_event_state;
    manna_flatters_jeff_event_state = other.manna_flatters_jeff_event_state;
    basil_letter_advice_event_state = other.basil_letter_advice_event_state;
    basil_letter_advice_choice = other.basil_letter_advice_choice;
    basil_publishing_award_event_state = other.basil_publishing_award_event_state;
    anna_cooking_lessons_invitation_event_state = other.anna_cooking_lessons_invitation_event_state;
    anna_cooking_lessons_accepted = other.anna_cooking_lessons_accepted;
    anna_cooking_lesson_event_state = other.anna_cooking_lesson_event_state;
    anna_cooking_lessons_completed_count = other.anna_cooking_lessons_completed_count;
    mary_and_gray_book_and_health_event_state = other.mary_and_gray_book_and_health_event_state;
    mary_married_life_and_writing_event_state =
        static_cast<u8>(other.mary_married_life_and_writing_event_state);

    farm_introduction_and_shipping_tutorial_state =
        static_cast<u8>(other.farm_introduction_and_shipping_tutorial_state);
    thomas_random_item_request_event_state = other.thomas_random_item_request_event_state;
    thomas_random_item_requested_item_index = other.thomas_random_item_requested_item_index;
    thomas_random_item_request_choice = other.thomas_random_item_request_choice;
    thomas_random_item_request_delivery_state = other.thomas_random_item_request_delivery_state;
    harris_aja_letter_advice_event_state = other.harris_aja_letter_advice_event_state;
    harris_aja_letter_advice_choice = other.harris_aja_letter_advice_choice;
    days_since_harris_aja_letter_advice = other.days_since_harris_aja_letter_advice;
    harris_aja_letter_rejection_followup_state = other.harris_aja_letter_rejection_followup_state;
    ellen_white_flower_legend_event_state = other.ellen_white_flower_legend_event_state;
    ellen_white_flower_discovery_event_state = other.ellen_white_flower_discovery_event_state;
    ellen_grandfathers_hidden_letter_event_state = other.ellen_grandfathers_hidden_letter_event_state;
    ellen_knits_stocking_event_state = other.ellen_knits_stocking_event_state;
    ellen_stocking_yarn_special_response_blocked = other.ellen_stocking_yarn_special_response_blocked;
    event_guard_state_006 = other.event_guard_state_006;
    elli_and_stu_play_together_event_state = other.elli_and_stu_play_together_event_state;
    won_offers_to_buy_jeffs_painting_event_state = other.won_offers_to_buy_jeffs_painting_event_state;
    jeff_and_sasha_store_credit_lesson_event_state = other.jeff_and_sasha_store_credit_lesson_event_state;
    manna_ajas_departure_advice_from_friends_event_state =
        other.manna_ajas_departure_advice_from_friends_event_state;
    lillia_and_sasha_reminisce_about_jeffs_marriage_event_state =
        other.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state;
    karen_and_duke_drinking_contest_event_state = other.karen_and_duke_drinking_contest_event_state;
    won_and_karen_first_meeting_at_zacks_house_event_state =
        other.won_and_karen_first_meeting_at_zacks_house_event_state;
    doctor_reflects_on_parents_and_medical_calling_event_state =
        other.doctor_reflects_on_parents_and_medical_calling_event_state;
    jeff_blood_type_correction_event_state = other.jeff_blood_type_correction_event_state;
    elli_studies_medicine_for_ellens_legs_event_state =
        other.elli_studies_medicine_for_ellens_legs_event_state;
    elli_treats_stus_cold_event_state = other.elli_treats_stus_cold_event_state;
    carter_confessional_dream_predicts_good_fortune_event_state =
        other.carter_confessional_dream_predicts_good_fortune_event_state;
    carter_church_back_door_mushroom_secret_event_state =
        other.carter_church_back_door_mushroom_secret_event_state;
    player_sneaks_past_sleeping_carter_event_state = other.player_sneaks_past_sleeping_carter_event_state;
    cliff_collapses_in_snow_event_state = other.cliff_collapses_in_snow_event_state;
    cliff_collapse_followup_event_state = other.cliff_collapse_followup_event_state;
    cliff_collapse_followup_delay_day_counter = other.cliff_collapse_followup_delay_day_counter;
    cliff_leaves_mineral_town_event_state = other.cliff_leaves_mineral_town_event_state;
    ann_mothers_death_anniversary_event_state = other.ann_mothers_death_anniversary_event_state;
    doug_and_duke_argument_event_state = other.doug_and_duke_argument_event_state;
    doug_and_duke_argument_choice = other.doug_and_duke_argument_choice;
    ann_gives_doug_birthday_present_event_state = other.ann_gives_doug_birthday_present_event_state;
    ann_and_cliff_sibling_comparison_argument_event_state =
        other.ann_and_cliff_sibling_comparison_argument_event_state;
    popuri_brings_customers_to_kais_beach_cafe_event_state =
        other.popuri_brings_customers_to_kais_beach_cafe_event_state;
    kai_returns_for_summer_event_state = other.kai_returns_for_summer_event_state;

    kai_return_greeting_event_state = other.kai_return_greeting_event_state;
    kai_leaves_after_summer_event_state = other.kai_leaves_after_summer_event_state;
    gotz_loses_motivation_event_state = other.gotz_loses_motivation_event_state;
    gotz_work_suspended = other.gotz_work_suspended;
    gotz_regains_motivation_event_state = other.gotz_regains_motivation_event_state;
    gotz_and_harris_patrol_discussion_event_state = other.gotz_and_harris_patrol_discussion_event_state;
    zack_visits_sick_lillia_event_state = other.zack_visits_sick_lillia_event_state;
    zack_gives_fishing_rod_event_state = other.zack_gives_fishing_rod_event_state;
    zack_congratulates_catching_every_fish_event_state =
        other.zack_congratulates_catching_every_fish_event_state;
    won_introduction_event_state = other.won_introduction_event_state;
    won_apple_challenge_event_state = other.won_apple_challenge_event_state;
    won_vase_purchase_event_state = other.won_vase_purchase_event_state;
    event_unknown_after_won_vase_purchase = other.event_unknown_after_won_vase_purchase;
    van_introduction_event_state = other.van_introduction_event_state;
    event_guard_state_008 = other.event_guard_state_008;
    event_guard_state_009 = other.event_guard_state_009;
    lou_or_ruby_introduction_event_state = other.lou_or_ruby_introduction_event_state;
    event_guard_state_010 = other.event_guard_state_010;
    event_guard_state_011 = other.event_guard_state_011;
    harvest_sprite_tea_party_event_state = other.harvest_sprite_tea_party_event_state;

    harvest_goddess_first_offering_event_state = other.harvest_goddess_first_offering_event_state;
    harvest_goddess_ten_offerings_matchmaking_event_state =
        other.harvest_goddess_ten_offerings_matchmaking_event_state;
    harvest_goddess_chosen_as_favorite_value = other.harvest_goddess_chosen_as_favorite_value;
    harvest_goddess_ten_offerings_power_berry_state = other.harvest_goddess_ten_offerings_power_berry_state;
    harvest_goddess_jewel_exchange_state = other.harvest_goddess_jewel_exchange_state;
    event_unknown_after_goddess_jewel_exchange = other.event_unknown_after_goddess_jewel_exchange;
    kappa_first_cucumber_offering_state = other.kappa_first_cucumber_offering_state;
    collect_power_berry_event_state = other.collect_power_berry_event_state;
    kappa_mystic_berry_reward_state = other.kappa_mystic_berry_reward_state;
    kappa_daily_appearance_event_state = other.kappa_daily_appearance_event_state;
    unmapped_kappa_event_flag = other.unmapped_kappa_event_flag;
    kappa_jewel_exchange_state = other.kappa_jewel_exchange_state;
    event_unknown_after_kappa_jewel_exchange = other.event_unknown_after_kappa_jewel_exchange;
    village_girls_cooking_request_event_state = other.village_girls_cooking_request_event_state;
    event_guard_state_014 = other.event_guard_state_014;
    event_guard_state_015 = other.event_guard_state_015;
    golden_lumber_anger_dialogue_variant_state = other.golden_lumber_anger_dialogue_variant_state;
    golden_lumber_anger_event_today_state = other.golden_lumber_anger_event_today_state;
    jewels_of_truth_exchange_retry_state = other.jewels_of_truth_exchange_retry_state;
    jewels_of_truth_found_count = other.jewels_of_truth_found_count;
    jewels_of_truth_reward_state = other.jewels_of_truth_reward_state;
    shooting_star_wish_event_state = other.shooting_star_wish_event_state;
    event_unknown_after_shooting_star_wish = other.event_unknown_after_shooting_star_wish;
    event_guard_state_017 = other.event_guard_state_017;

    achievement_walked_10000_steps_state = other.achievement_walked_10000_steps_state;
    achievement_walked_100000_steps_state = other.achievement_walked_100000_steps_state;
    achievement_walked_1000000_steps_state = other.achievement_walked_1000000_steps_state;
    achievement_walked_10000000_steps_state = other.achievement_walked_10000000_steps_state;
    achievement_walked_100000000_steps_state = other.achievement_walked_100000000_steps_state;
    achievement_walked_1000000000_steps_state = other.achievement_walked_1000000000_steps_state;
    achievement_shipped_10000_items_state = other.achievement_shipped_10000_items_state;
    achievement_shipped_100000_items_state = other.achievement_shipped_100000_items_state;
    achievement_shipped_1000000_items_state = other.achievement_shipped_1000000_items_state;
    achievement_shipped_10000000_items_state = other.achievement_shipped_10000000_items_state;
    achievement_shipped_100000000_items_state = other.achievement_shipped_100000000_items_state;
    achievement_shipped_1000000000_items_state = other.achievement_shipped_1000000000_items_state;
    achievement_shipped_every_item_kind_state = other.achievement_shipped_every_item_kind_state;
    achievement_caught_10000_fish_state = other.achievement_caught_10000_fish_state;
    achievement_caught_100000_fish_state = other.achievement_caught_100000_fish_state;
    achievement_caught_1000000_fish_state = other.achievement_caught_1000000_fish_state;
    achievement_caught_10000000_fish_state = other.achievement_caught_10000000_fish_state;
    achievement_caught_100000000_fish_state = other.achievement_caught_100000000_fish_state;
    achievement_caught_1000000000_fish_state = other.achievement_caught_1000000000_fish_state;
    achievement_caught_every_fish_species_state = other.achievement_caught_every_fish_species_state;
    achievement_reached_spring_mine_b100_state = other.achievement_reached_spring_mine_b100_state;
    achievement_reached_spring_mine_b200_state = other.achievement_reached_spring_mine_b200_state;
    achievement_reached_spring_mine_bottom_state = other.achievement_reached_spring_mine_bottom_state;
    achievement_collected_every_spring_mine_item_state =
        other.achievement_collected_every_spring_mine_item_state;
    achievement_collected_every_lake_mine_item_state = other.achievement_collected_every_lake_mine_item_state;

    unmapped_family_event_state_1 = other.unmapped_family_event_state_1;
    unmapped_family_event_state_2 = other.unmapped_family_event_state_2;
    kappa_anniversary_and_birthday_event_state = other.kappa_anniversary_and_birthday_event_state;
    kappa_fiftieth_anniversary_gift_event_state = other.kappa_fiftieth_anniversary_gift_event_state;
    kappa_family_event_child_stage_1_state = other.kappa_family_event_child_stage_1_state;
    kappa_family_event_child_stage_2_state = other.kappa_family_event_child_stage_2_state;
    kappa_family_event_child_stage_3_state = other.kappa_family_event_child_stage_3_state;
    kappa_pregnancy_event_state = other.kappa_pregnancy_event_state;
    kappa_childbirth_event_state = other.kappa_childbirth_event_state;
    kappa_child_first_steps_event_state = other.kappa_child_first_steps_event_state;
    kappa_child_injury_event_state = other.kappa_child_injury_event_state;
    unmapped_family_event_state_3 = other.unmapped_family_event_state_3;
    unmapped_family_event_state_4 = other.unmapped_family_event_state_4;
    won_anniversary_and_birthday_event_state = other.won_anniversary_and_birthday_event_state;
    won_fiftieth_anniversary_gift_event_state = other.won_fiftieth_anniversary_gift_event_state;
    won_family_event_child_stage_1_state = other.won_family_event_child_stage_1_state;
    won_family_event_child_stage_2_state = other.won_family_event_child_stage_2_state;
    won_family_event_child_stage_3_state = other.won_family_event_child_stage_3_state;
    won_pregnancy_event_state = other.won_pregnancy_event_state;
    won_childbirth_event_state = other.won_childbirth_event_state;
    won_child_first_steps_event_state = other.won_child_first_steps_event_state;
    won_child_injury_event_state = other.won_child_injury_event_state;
    unmapped_family_event_state_5 = other.unmapped_family_event_state_5;
    unmapped_family_event_state_6 = other.unmapped_family_event_state_6;
    gourmet_anniversary_and_birthday_event_state = other.gourmet_anniversary_and_birthday_event_state;
    gourmet_fiftieth_anniversary_gift_event_state = other.gourmet_fiftieth_anniversary_gift_event_state;
    gourmet_family_event_child_stage_1_state = other.gourmet_family_event_child_stage_1_state;
    gourmet_family_event_child_stage_2_state = other.gourmet_family_event_child_stage_2_state;
    gourmet_family_event_child_stage_3_state = other.gourmet_family_event_child_stage_3_state;
    gourmet_pregnancy_event_state = other.gourmet_pregnancy_event_state;
    gourmet_childbirth_event_state = other.gourmet_childbirth_event_state;
    gourmet_child_first_steps_event_state = other.gourmet_child_first_steps_event_state;
    gourmet_child_injury_event_state = other.gourmet_child_injury_event_state;
    event_guard_state_018 = other.event_guard_state_018;
    event_guard_state_019 = other.event_guard_state_019;
    event_guard_state_020 = other.event_guard_state_020;
    new_year_rice_cake_festival_event_state = other.new_year_rice_cake_festival_event_state;
    event_guard_state_021 = other.event_guard_state_021;

    spring_thanksgiving_gift_exchanged_with_karen = other.spring_thanksgiving_gift_exchanged_with_karen;
    spring_thanksgiving_gift_exchanged_with_popuri = other.spring_thanksgiving_gift_exchanged_with_popuri;
    spring_thanksgiving_gift_exchanged_with_mary = other.spring_thanksgiving_gift_exchanged_with_mary;
    spring_thanksgiving_gift_exchanged_with_elli = other.spring_thanksgiving_gift_exchanged_with_elli;
    spring_thanksgiving_gift_exchanged_with_ann = other.spring_thanksgiving_gift_exchanged_with_ann;
    thanksgiving_gift_exchanged_with_rick = other.thanksgiving_gift_exchanged_with_rick;
    thanksgiving_gift_exchanged_with_kai = other.thanksgiving_gift_exchanged_with_kai;
    thanksgiving_gift_exchanged_with_gray = other.thanksgiving_gift_exchanged_with_gray;
    thanksgiving_gift_exchanged_with_doctor = other.thanksgiving_gift_exchanged_with_doctor;
    thanksgiving_gift_exchanged_with_cliff = other.thanksgiving_gift_exchanged_with_cliff;
    thanksgiving_gift_exchanged_with_won = other.thanksgiving_gift_exchanged_with_won;
    thanksgiving_gift_exchanged_with_gourmet = other.thanksgiving_gift_exchanged_with_gourmet;
    thanksgiving_gift_interaction_state_with_rick = other.thanksgiving_gift_interaction_state_with_rick;
    thanksgiving_gift_interaction_state_with_kai = other.thanksgiving_gift_interaction_state_with_kai;
    thanksgiving_gift_interaction_state_with_gray = other.thanksgiving_gift_interaction_state_with_gray;
    thanksgiving_gift_interaction_state_with_doctor = other.thanksgiving_gift_interaction_state_with_doctor;
    thanksgiving_gift_interaction_state_with_cliff = other.thanksgiving_gift_interaction_state_with_cliff;
    thanksgiving_gift_interaction_state_with_won = other.thanksgiving_gift_interaction_state_with_won;
    thanksgiving_gift_interaction_state_with_gourmet = other.thanksgiving_gift_interaction_state_with_gourmet;

    festival_horse_race_invitation_event_state = other.festival_horse_race_invitation_event_state;
    festival_horse_race_player_entry_selected = other.festival_horse_race_player_entry_selected;
    spring_festival_horse_race_festival_active = other.spring_festival_horse_race_festival_active;
    spring_festival_horse_race_result = other.spring_festival_horse_race_result;
    cooking_festival_invitation_event_state = other.cooking_festival_invitation_event_state;
    cooking_festival_active = other.cooking_festival_active;
    cooking_festival_dish_category = other.cooking_festival_dish_category;
    cooking_festival_completed = other.cooking_festival_completed;
    cooking_festival_player_entered = other.cooking_festival_player_entered;
    cooking_festival_player_dish_rating = other.cooking_festival_player_dish_rating;
    frisbee_tournament_invitation_event_state = other.frisbee_tournament_invitation_event_state;
    frisbee_tournament_player_dog_entry_selected = other.frisbee_tournament_player_dog_entry_selected;
    beach_day_festival_active = other.beach_day_festival_active;
    frisbee_tournament_result = other.frisbee_tournament_result;
    chicken_festival_invitation_event_state = other.chicken_festival_invitation_event_state;
    chicken_festival_player_entry_selected = other.chicken_festival_player_entry_selected;
    chicken_festival_active = other.chicken_festival_active;
    chicken_festival_result = other.chicken_festival_result;
    cow_festival_invitation_event_state = other.cow_festival_invitation_event_state;
    cow_festival_player_entry_selected = other.cow_festival_player_entry_selected;
    cow_festival_session_state = other.cow_festival_session_state;
    cow_festival_player_result = other.cow_festival_player_result;
    fireworks_festival_active = other.fireworks_festival_active;
    fireworks_festival_partner = other.fireworks_festival_partner;
    music_festival_invitation_event_state = other.music_festival_invitation_event_state;
    music_festival_player_performance_accepted = other.music_festival_player_performance_accepted;
    music_festival_active = other.music_festival_active;
    harvest_festival_invitation_event_state = other.harvest_festival_invitation_event_state;
    harvest_festival_active = other.harvest_festival_active;
    harvest_festival_contributed_ingredient_accepted = other.harvest_festival_contributed_ingredient_accepted;
    harvest_festival_session_phase = other.harvest_festival_session_phase;
    daily_reset_event_flag = other.daily_reset_event_flag;
    moon_viewing_festival_event_state = other.moon_viewing_festival_event_state;
    unmapped_festival_flag = other.unmapped_festival_flag;
    festival_moon_viewing_partner_index = other.festival_moon_viewing_partner_index;

    fall_festival_horse_race_invitation_event_state = other.fall_festival_horse_race_invitation_event_state;
    fall_festival_horse_race_player_entry_selected = other.fall_festival_horse_race_player_entry_selected;
    fall_festival_horse_race_festival_active = other.fall_festival_horse_race_festival_active;
    fall_festival_horse_race_result = other.fall_festival_horse_race_result;
    sheep_festival_invitation_event_state = other.sheep_festival_invitation_event_state;
    sheep_festival_player_entry_selected = other.sheep_festival_player_entry_selected;
    sheep_festival_active = other.sheep_festival_active;
    sheep_festival_result = other.sheep_festival_result;
    pumpkin_festival_may_treat_visit_state = other.pumpkin_festival_may_treat_visit_state;
    pumpkin_festival_stu_treat_visit_state = other.pumpkin_festival_stu_treat_visit_state;
    pumpkin_festival_popuri_treat_visit_state = other.pumpkin_festival_popuri_treat_visit_state;
    pumpkin_festival_farmhouse_spouse_event_state = other.pumpkin_festival_farmhouse_spouse_event_state;
    winter_thanksgiving_unknown_before_popuri_gift = other.winter_thanksgiving_unknown_before_popuri_gift;

    winter_thanksgiving_gift_given_to_popuri = other.winter_thanksgiving_gift_given_to_popuri;
    winter_thanksgiving_unknown_before_ann_gift = other.winter_thanksgiving_unknown_before_ann_gift;
    winter_thanksgiving_gift_given_to_ann = other.winter_thanksgiving_gift_given_to_ann;
    winter_thanksgiving_unknown_before_elli_gift = other.winter_thanksgiving_unknown_before_elli_gift;
    winter_thanksgiving_gift_given_to_elli = other.winter_thanksgiving_gift_given_to_elli;
    winter_thanksgiving_unknown_before_karen_gift = other.winter_thanksgiving_unknown_before_karen_gift;
    winter_thanksgiving_gift_given_to_karen = other.winter_thanksgiving_gift_given_to_karen;
    winter_thanksgiving_unknown_before_mary_gift = other.winter_thanksgiving_unknown_before_mary_gift;
    winter_thanksgiving_gift_given_to_mary = other.winter_thanksgiving_gift_given_to_mary;
    winter_thanksgiving_farmhouse_spouse_gift_event_state =
        other.winter_thanksgiving_farmhouse_spouse_gift_event_state;
    winter_thanksgiving_gift_given_to_kai = other.winter_thanksgiving_gift_given_to_kai;
    winter_thanksgiving_gift_given_to_cliff = other.winter_thanksgiving_gift_given_to_cliff;
    winter_thanksgiving_gift_given_to_doctor = other.winter_thanksgiving_gift_given_to_doctor;
    winter_thanksgiving_gift_given_to_rick = other.winter_thanksgiving_gift_given_to_rick;
    winter_thanksgiving_gift_given_to_gray = other.winter_thanksgiving_gift_given_to_gray;
    winter_thanksgiving_gift_given_to_won = other.winter_thanksgiving_gift_given_to_won;
    winter_thanksgiving_gift_given_to_gourmet = other.winter_thanksgiving_gift_given_to_gourmet;
    starry_night_invitation_mail_delivery_event_state =
        other.starry_night_invitation_mail_delivery_event_state;

    festival_starry_night_host_index = other.festival_starry_night_host_index;
    starry_night_popuri_invitation_handled = other.starry_night_popuri_invitation_handled;
    starry_night_ann_invitation_handled = other.starry_night_ann_invitation_handled;
    starry_night_elli_invitation_handled = other.starry_night_elli_invitation_handled;
    starry_night_karen_invitation_handled = other.starry_night_karen_invitation_handled;
    starry_night_mary_invitation_handled = other.starry_night_mary_invitation_handled;
    starry_night_kai_invitation_handled = other.starry_night_kai_invitation_handled;
    starry_night_cliff_invitation_handled = other.starry_night_cliff_invitation_handled;
    starry_night_doctor_invitation_handled = other.starry_night_doctor_invitation_handled;
    starry_night_rick_invitation_handled = other.starry_night_rick_invitation_handled;
    starry_night_gray_invitation_handled = other.starry_night_gray_invitation_handled;
    starry_night_popuri_household_event_state = other.starry_night_popuri_household_event_state;
    starry_night_ann_household_event_state = other.starry_night_ann_household_event_state;
    starry_night_elli_household_event_state = other.starry_night_elli_household_event_state;
    starry_night_karen_household_event_state = other.starry_night_karen_household_event_state;
    starry_night_mary_household_event_state = other.starry_night_mary_household_event_state;
    starry_night_farmhouse_spouse_event_state = other.starry_night_farmhouse_spouse_event_state;
    starry_night_kai_event_state = other.starry_night_kai_event_state;
    starry_night_cliff_event_state = other.starry_night_cliff_event_state;
    starry_night_doctor_event_state = other.starry_night_doctor_event_state;
    starry_night_rick_event_state = other.starry_night_rick_event_state;
    starry_night_gray_event_state = other.starry_night_gray_event_state;

    thomas_stocking_delivery_event_state = other.thomas_stocking_delivery_event_state;
    thomas_stocking_gift_selection = other.thomas_stocking_gift_selection;
    new_years_eve_noodle_festival_event_state = other.new_years_eve_noodle_festival_event_state;
    new_year_sunrise_event_state = other.new_year_sunrise_event_state;
    new_year_sunrise_scene_write_marker = other.new_year_sunrise_scene_write_marker;

    karen_introduction_event_state = other.karen_introduction_event_state;
    popuri_introduction_event_state = other.popuri_introduction_event_state;
    ann_introduction_event_state = other.ann_introduction_event_state;
    mary_introduction_event_state = other.mary_introduction_event_state;
    elli_introduction_event_state = other.elli_introduction_event_state;

    recipe_learned_from_lillia = other.recipe_learned_from_lillia;
    recipe_learned_from_barley = other.recipe_learned_from_barley;
    recipe_learned_from_saibara = other.recipe_learned_from_saibara;
    recipe_learned_from_manna = other.recipe_learned_from_manna;
    recipe_learned_from_basil = other.recipe_learned_from_basil;
    recipe_learned_from_harris = other.recipe_learned_from_harris;
    recipe_learned_from_ellen = other.recipe_learned_from_ellen;
    recipe_learned_from_sasha = other.recipe_learned_from_sasha;
    recipe_learned_from_doctor = other.recipe_learned_from_doctor;
    recipe_learned_from_carter = other.recipe_learned_from_carter;
    recipe_learned_from_doug = other.recipe_learned_from_doug;
    recipe_learned_from_kai = other.recipe_learned_from_kai;
    recipe_learned_from_gotz = other.recipe_learned_from_gotz;
    recipe_learned_from_zack = other.recipe_learned_from_zack;
    recipe_learned_from_chef = other.recipe_learned_from_chef;

    gamecube_link_awl_player_profile_level = other.gamecube_link_awl_player_profile_level;
    gamecube_link_awl_child_profile_level = other.gamecube_link_awl_child_profile_level;
    gamecube_link_awl_takakura_profile_level = other.gamecube_link_awl_takakura_profile_level;
    gamecube_link_awl_romana_profile_level = other.gamecube_link_awl_romana_profile_level;
    gamecube_link_awl_lumina_profile_level = other.gamecube_link_awl_lumina_profile_level;
    gamecube_link_awl_sebastian_profile_level = other.gamecube_link_awl_sebastian_profile_level;
    gamecube_link_awl_wally_profile_level = other.gamecube_link_awl_wally_profile_level;
    gamecube_link_awl_chris_profile_level = other.gamecube_link_awl_chris_profile_level;
    gamecube_link_awl_hugh_profile_level = other.gamecube_link_awl_hugh_profile_level;
    gamecube_link_awl_grant_profile_level = other.gamecube_link_awl_grant_profile_level;
    gamecube_link_awl_samantha_profile_level = other.gamecube_link_awl_samantha_profile_level;
    gamecube_link_awl_kate_profile_level = other.gamecube_link_awl_kate_profile_level;
    gamecube_link_awl_galen_profile_level = other.gamecube_link_awl_galen_profile_level;
    gamecube_link_awl_nina_profile_level = other.gamecube_link_awl_nina_profile_level;
    gamecube_link_awl_daryl_profile_level = other.gamecube_link_awl_daryl_profile_level;
    gamecube_link_awl_gustafa_profile_level = other.gamecube_link_awl_gustafa_profile_level;
    gamecube_link_awl_cody_profile_level = other.gamecube_link_awl_cody_profile_level;
    gamecube_link_awl_kassey_profile_level = other.gamecube_link_awl_kassey_profile_level;
    gamecube_link_awl_patrick_profile_level = other.gamecube_link_awl_patrick_profile_level;
    gamecube_link_awl_murrey_profile_level = other.gamecube_link_awl_murrey_profile_level;
    gamecube_link_awl_tim_profile_level = other.gamecube_link_awl_tim_profile_level;
    gamecube_link_awl_lou_or_ruby_profile_level = other.gamecube_link_awl_lou_or_ruby_profile_level;
    gamecube_link_awl_nami_profile_level = other.gamecube_link_awl_nami_profile_level;
    gamecube_link_awl_rock_profile_level = other.gamecube_link_awl_rock_profile_level;
    gamecube_link_awl_griffin_profile_level = other.gamecube_link_awl_griffin_profile_level;
    gamecube_link_awl_muffy_profile_level = other.gamecube_link_awl_muffy_profile_level;
    gamecube_link_awl_carter_profile_level = other.gamecube_link_awl_carter_profile_level;
    gamecube_link_awl_flora_profile_level = other.gamecube_link_awl_flora_profile_level;
    gamecube_link_awl_vesta_profile_level = other.gamecube_link_awl_vesta_profile_level;
    gamecube_link_awl_marlin_profile_level = other.gamecube_link_awl_marlin_profile_level;
    gamecube_link_awl_celia_profile_level = other.gamecube_link_awl_celia_profile_level;
    gamecube_link_awl_hardy_profile_level = other.gamecube_link_awl_hardy_profile_level;
    gamecube_link_awl_van_profile_level = other.gamecube_link_awl_van_profile_level;
    gamecube_link_awl_mooky_profile_level = other.gamecube_link_awl_mooky_profile_level;
    gamecube_link_awl_nak_profile_level = other.gamecube_link_awl_nak_profile_level;
    gamecube_link_awl_nic_profile_level = other.gamecube_link_awl_nic_profile_level;
    gamecube_link_awl_flak_profile_level = other.gamecube_link_awl_flak_profile_level;

    tv_card_collector_chisato_episode_index = other.tv_card_collector_chisato_episode_index;
    tv_my_dear_princess_episode_index = other.tv_my_dear_princess_episode_index;
    tv_dueling_chefs_episode_index = other.tv_dueling_chefs_episode_index;
    tv_fairy_and_me_his_story_episode_index = other.tv_fairy_and_me_his_story_episode_index;
    tv_fairy_and_me_her_story_episode_index = other.tv_fairy_and_me_her_story_episode_index;
    tv_aaron_changes_episode_index = other.tv_aaron_changes_episode_index;
    tv_mechabot_ultror_episode_index = other.tv_mechabot_ultror_episode_index;
    tv_mechabot_genesis_reminder_index = other.tv_mechabot_genesis_reminder_index;
    tv_star_lily_bandit_girl_episode_index = other.tv_star_lily_bandit_girl_episode_index;
    tv_st_emerald_academy_episode_index = other.tv_st_emerald_academy_episode_index;
    tv_mine_research_group_episode_index = other.tv_mine_research_group_episode_index;
    tv_mineral_town_friends_profile_index = other.tv_mineral_town_friends_profile_index;
    tv_harvest_goddess_number_game_progress = other.tv_harvest_goddess_number_game_progress;
    tv_fishing_hour_segment_index = other.tv_fishing_hour_segment_index;

    gamecube_link_van_dialogue_pending = other.gamecube_link_van_dialogue_pending;
    gamecube_link_lou_or_ruby_dialogue_pending = other.gamecube_link_lou_or_ruby_dialogue_pending;
    gamecube_link_ellen_dialogue_pending = other.gamecube_link_ellen_dialogue_pending;
    gamecube_link_barley_dialogue_pending = other.gamecube_link_barley_dialogue_pending;
    gamecube_link_rick_dialogue_pending = other.gamecube_link_rick_dialogue_pending;
    gamecube_link_thomas_dialogue_pending = other.gamecube_link_thomas_dialogue_pending;
    gamecube_link_jeff_dialogue_pending = other.gamecube_link_jeff_dialogue_pending;
    gamecube_link_carter_dialogue_pending = other.gamecube_link_carter_dialogue_pending;
    gamecube_link_gotz_dialogue_pending = other.gamecube_link_gotz_dialogue_pending;
    gamecube_link_harvest_sprites_dialogue_pending = other.gamecube_link_harvest_sprites_dialogue_pending;
    gamecube_link_thomas_cooking_record_dialogue_pending =
        other.gamecube_link_thomas_cooking_record_dialogue_pending;
    gamecube_link_harris_murrey_dialogue_pending = other.gamecube_link_harris_murrey_dialogue_pending;
    gamecube_link_carter_strange_forest_creature_dialogue_pending =
        other.gamecube_link_carter_strange_forest_creature_dialogue_pending;
    gamecube_link_stu_valley_lizard_dialogue_pending = other.gamecube_link_stu_valley_lizard_dialogue_pending;
    gamecube_link_basil_tartan_dialogue_pending = other.gamecube_link_basil_tartan_dialogue_pending;
    gamecube_link_sasha_hugh_track_record_dialogue_pending =
        other.gamecube_link_sasha_hugh_track_record_dialogue_pending;
    gamecube_link_zack_takakura_dialogue_pending = other.gamecube_link_zack_takakura_dialogue_pending;
    gamecube_link_jeff_cody_dialogue_pending = other.gamecube_link_jeff_cody_dialogue_pending;
    gamecube_link_barley_land_turtle_dialogue_pending =
        other.gamecube_link_barley_land_turtle_dialogue_pending;
    gamecube_link_lillia_chihuahua_dialogue_pending = other.gamecube_link_lillia_chihuahua_dialogue_pending;
    gamecube_link_doug_griffin_dialogue_pending = other.gamecube_link_doug_griffin_dialogue_pending;
    gamecube_link_may_moving_teddy_bear_dialogue_pending =
        other.gamecube_link_may_moving_teddy_bear_dialogue_pending;
    gamecube_link_reserved_dialogue_pending_61 = other.gamecube_link_reserved_dialogue_pending_61;
    gamecube_link_reserved_dialogue_pending_62 = other.gamecube_link_reserved_dialogue_pending_62;
    gamecube_link_reserved_dialogue_pending_63 = other.gamecube_link_reserved_dialogue_pending_63;
    gamecube_link_reserved_dialogue_pending_64 = other.gamecube_link_reserved_dialogue_pending_64;
    gamecube_link_reserved_dialogue_pending_65 = other.gamecube_link_reserved_dialogue_pending_65;
    gamecube_link_reserved_dialogue_pending_66 = other.gamecube_link_reserved_dialogue_pending_66;
    gamecube_link_reserved_dialogue_pending_67 = other.gamecube_link_reserved_dialogue_pending_67;
    gamecube_link_reserved_dialogue_pending_68 = other.gamecube_link_reserved_dialogue_pending_68;
    gamecube_link_van_album_unlock_dialogue_pending = other.gamecube_link_van_album_unlock_dialogue_pending;
    gamecube_link_update_in_progress = other.gamecube_link_update_in_progress;
    gamecube_link_lou_or_ruby_recipes_learned = other.gamecube_link_lou_or_ruby_recipes_learned;
    gamecube_link_lou_or_ruby_reward_dialogues_pending =
        other.gamecube_link_lou_or_ruby_reward_dialogues_pending;
    gamecube_link_lou_or_ruby_recipe_unlocks_pending = other.gamecube_link_lou_or_ruby_recipe_unlocks_pending;
    gamecube_link_van_introduction_available = other.gamecube_link_van_introduction_available;
    gamecube_link_lou_or_ruby_introduction_available = other.gamecube_link_lou_or_ruby_introduction_available;
    gamecube_link_hundred_million_g_milestone_recorded = other.gamecube_link_hundred_million_g_milestone_recorded;
    gamecube_link_villager_friendship_milestone_recorded =
        other.gamecube_link_villager_friendship_milestone_recorded;
    gamecube_link_all_crops_shipped_milestone_recorded =
        other.gamecube_link_all_crops_shipped_milestone_recorded;
    gamecube_link_farm_animal_affection_milestone_recorded =
        other.gamecube_link_farm_animal_affection_milestone_recorded;
    gamecube_link_all_minerals_shipped_milestone_recorded =
        other.gamecube_link_all_minerals_shipped_milestone_recorded;
    gamecube_link_all_fish_species_caught_milestone_recorded =
        other.gamecube_link_all_fish_species_caught_milestone_recorded;
    gamecube_link_one_million_steps_milestone_recorded =
        other.gamecube_link_one_million_steps_milestone_recorded;
    gamecube_link_fifty_years_milestone_recorded = other.gamecube_link_fifty_years_milestone_recorded;
    gamecube_link_ten_thousand_fish_caught_milestone_recorded =
        other.gamecube_link_ten_thousand_fish_caught_milestone_recorded;
    gamecube_link_golden_lumber_on_farm_milestone_recorded =
        other.gamecube_link_golden_lumber_on_farm_milestone_recorded;
    gamecube_link_mountain_and_seaside_cottages_milestone_recorded =
        other.gamecube_link_mountain_and_seaside_cottages_milestone_recorded;
    gamecube_link_mythic_tool_milestone_recorded = other.gamecube_link_mythic_tool_milestone_recorded;
    gamecube_link_ten_frisbee_wins_milestone_recorded =
        other.gamecube_link_ten_frisbee_wins_milestone_recorded;
    gamecube_link_ten_festival_horse_race_wins_milestone_recorded =
        other.gamecube_link_ten_festival_horse_race_wins_milestone_recorded;
    gamecube_link_ten_chicken_festival_wins_milestone_recorded =
        other.gamecube_link_ten_chicken_festival_wins_milestone_recorded;
    gamecube_link_ten_cow_festival_wins_milestone_recorded =
        other.gamecube_link_ten_cow_festival_wins_milestone_recorded;
    gamecube_link_ten_sheep_festival_wins_milestone_recorded =
        other.gamecube_link_ten_sheep_festival_wins_milestone_recorded;
    gamecube_link_thomas_cooking_record_dialogue_stage =
        other.gamecube_link_thomas_cooking_record_dialogue_stage;
    gamecube_link_level = other.gamecube_link_level;

    jewel_of_truth_from_refrigerator_collected = other.jewel_of_truth_from_refrigerator_collected;
    jewel_of_truth_from_festival_horse_race_prize_exchange_collected =
        other.jewel_of_truth_from_festival_horse_race_prize_exchange_collected;
    jewel_of_truth_purchased_from_won = other.jewel_of_truth_purchased_from_won;
    jewel_of_truth_from_calendar_collected = other.jewel_of_truth_from_calendar_collected;
    jewel_of_truth_from_bookshelf_collected = other.jewel_of_truth_from_bookshelf_collected;
    jewel_of_truth_from_harvest_goddess_math_quiz_collected =
        other.jewel_of_truth_from_harvest_goddess_math_quiz_collected;
    jewel_of_truth_from_dog_house_collected = other.jewel_of_truth_from_dog_house_collected;
    jewel_of_truth_from_street_lamp_collected = other.jewel_of_truth_from_street_lamp_collected;
    jewel_of_truth_from_water_tank_collected = other.jewel_of_truth_from_water_tank_collected;
    golden_lumber_was_on_farm_at_day_start = other.golden_lumber_was_on_farm_at_day_start;
    harvest_goddess_offering_made_today = other.harvest_goddess_offering_made_today;
    harvest_goddess_offering_reward_cycle = other.harvest_goddess_offering_reward_cycle;
    kappa_cucumber_offering_made_today = other.kappa_cucumber_offering_made_today;
    kappa_cucumber_offering_reward_cycle = other.kappa_cucumber_offering_reward_cycle;
    church_confession_used_today = other.church_confession_used_today;
    entered_farmhouse_today = other.entered_farmhouse_today;
    kappa_marriage_blessing_received = other.kappa_marriage_blessing_received;
    shared_called_script_argument = other.shared_called_script_argument;

    rick_and_karen_rival_wedding_routing_state = other.rick_and_karen_rival_wedding_routing_state;
    popuri_and_kai_rival_wedding_routing_state = other.popuri_and_kai_rival_wedding_routing_state;
    mary_and_gray_rival_wedding_routing_state = other.mary_and_gray_rival_wedding_routing_state;
    elli_and_doctor_rival_wedding_routing_state = other.elli_and_doctor_rival_wedding_routing_state;
    ann_and_cliff_rival_wedding_routing_state = other.ann_and_cliff_rival_wedding_routing_state;
    wedding_anniversaries_elapsed = other.wedding_anniversaries_elapsed;

    frisbee_tournament_wins = other.frisbee_tournament_wins;
    festival_horse_race_wins = other.festival_horse_race_wins;
    chicken_festival_wins = other.chicken_festival_wins;
    cow_festival_wins = other.cow_festival_wins;
    sheep_festival_wins = other.sheep_festival_wins;
    cooking_festival_wins = other.cooking_festival_wins;
    shop_purchase_count_cyclic = other.shop_purchase_count_cyclic;
    queen_of_the_night_offerings_toward_pressed_flower =
        other.queen_of_the_night_offerings_toward_pressed_flower;
    unmapped_event_flag_1 = other.unmapped_event_flag_1;
    unmapped_event_flag_2 = other.unmapped_event_flag_2;
    harvest_goddess_rock_paper_scissors_100_win_achievement_recorded =
        other.harvest_goddess_rock_paper_scissors_100_win_achievement_recorded;
    harvest_goddess_number_guessing_100_win_achievement_recorded =
        other.harvest_goddess_number_guessing_100_win_achievement_recorded;
    gourmet_lunch_visit_occurred_this_month = other.gourmet_lunch_visit_occurred_this_month;
    gourmet_dinner_visit_occurred_this_month = other.gourmet_dinner_visit_occurred_this_month;

    girls_sleep_over_event_completed = other.girls_sleep_over_event_completed;
    event_unknown_after_girls_sleep_over = other.event_unknown_after_girls_sleep_over;
    u8 const popuri_request = other.popuri_cooking_request_state;
    popuri_cooking_request_state = popuri_request;
    ann_cooking_request_state = other.ann_cooking_request_state;
    elli_cooking_request_state = other.elli_cooking_request_state;
    karen_cooking_request_state = other.karen_cooking_request_state;
    mary_cooking_request_state = other.mary_cooking_request_state;
    won_purple_heart_apple_mixup_event_completed = other.won_purple_heart_apple_mixup_event_completed;
    won_apple_shuffle_game_introduced = other.won_apple_shuffle_game_introduced;
    farm_degree_event_flag = other.farm_degree_event_flag;
    won_item_selling_service_unlocked = other.won_item_selling_service_unlocked;
    hundred_question_quiz_score_reward_received = other.hundred_question_quiz_score_reward_received;
    all_seven_rings_completion_state = other.all_seven_rings_completion_state;

    tv_fairy_and_me_his_story_completed = other.tv_fairy_and_me_his_story_completed;
    tv_card_collector_chisato_completed = other.tv_card_collector_chisato_completed;
    tv_my_dear_princess_completed = other.tv_my_dear_princess_completed;
    tv_aaron_changes_completed = other.tv_aaron_changes_completed;
    tv_mechabot_ultror_completed = other.tv_mechabot_ultror_completed;
    tv_mechabot_genesis_completed = other.tv_mechabot_genesis_completed;
    tv_st_emerald_academy_completed = other.tv_st_emerald_academy_completed;
    tv_star_lily_bandit_girl_completed = other.tv_star_lily_bandit_girl_completed;
    tv_fairy_and_me_her_story_completed = other.tv_fairy_and_me_her_story_completed;
    fish_pond_large_fish_count = other.fish_pond_large_fish_count;
    fish_pond_medium_fish_count = other.fish_pond_medium_fish_count;
    fish_pond_small_fish_count = other.fish_pond_small_fish_count;

    rings.anniversary = other.rings.anniversary;
    rings.ten_million_steps = other.rings.ten_million_steps;
    rings.birthday = other.rings.birthday;
    rings.wedding = other.rings.wedding;
    rings.mailbox = other.rings.mailbox;
    rings.starry_night = other.rings.starry_night;
    rings.winter_thanksgiving = other.rings.winter_thanksgiving;
}

NpcCollection::NpcCollection(NpcCollection const & other)
    : church_visit_count(other.church_visit_count),
      church_visited_today(other.church_visited_today),
      beach_cafe_orders(other.beach_cafe_orders),
      blacksmith_purchases(other.blacksmith_purchases),
      average_friendship_bonus_stage(other.average_friendship_bonus_stage),
      has_child(other.has_child),
      zack_empty_bin_advice_cycle(other.zack_empty_bin_advice_cycle),
      child(other.child),
      wedding_date(other.wedding_date),
      locations(other.locations),
      lillia(other.lillia),
      rick(other.rick),
      popuri(other.popuri),
      barley(other.barley),
      may(other.may),
      saibara(other.saibara),
      gray(other.gray),
      duke(other.duke),
      manna(other.manna),
      basil(other.basil),
      anna(other.anna),
      mary(other.mary),
      thomas(other.thomas),
      harris(other.harris),
      ellen(other.ellen),
      stu(other.stu),
      jeff(other.jeff),
      sasha(other.sasha),
      karen(other.karen),
      doctor(other.doctor),
      elli(other.elli),
      carter(other.carter),
      cliff(other.cliff),
      doug(other.doug),
      ann(other.ann),
      kai(other.kai),
      gotz(other.gotz),
      zack(other.zack),
      won(other.won),
      gourmet(other.gourmet),
      harvest_goddess(other.harvest_goddess),
      kappa(other.kappa),
      van(other.van),
      lou(other.lou),
      staid(other.staid),
      nappy(other.nappy),
      bold(other.bold),
      chef(other.chef),
      aqua(other.aqua),
      hoggy(other.hoggy),
      timid(other.timid),
      work_targets(other.work_targets),
      days_since_pregnancy_event(other.days_since_pregnancy_event),
      npc_roster_tail_byte(other.npc_roster_tail_byte)
{
}

// agbcp requires a mutable reference for primitive-array copy initialization.
// This initializes only the destination storage; the source remains read-only.
Farm::Farm(Farm const & other)
    : name(other.name),
      stored_lumber_count(other.stored_lumber_count),
      has_horse(other.has_horse),
      beehive_honey_available(other.beehive_honey_available),
      field_power_berry_found(other.field_power_berry_found),
      horse_storage(const_cast<HorseStorage &>(other.horse_storage)),
      shipping_bin(other.shipping_bin),
      farm_house(other.farm_house),
      coop(other.coop),
      barn(other.barn),
      field(other.field)
{
}

// The old compiler accepts array copy-initializers through mutable references;
// these initialize destination members without modifying the source arrays.
Barn::Barn(Barn const & other)
    : upgrade_level(other.upgrade_level),
      stored_bushel_count(other.stored_bushel_count),
      has_cheese_maker(other.has_cheese_maker),
      has_yarn_maker(other.has_yarn_maker),
      stall_bushels(other.stall_bushels),
      pregnancy_stall_bushels(other.pregnancy_stall_bushels),
      has_contest_animal(other.has_contest_animal),
      contest_animal_index(other.contest_animal_index),
      longest_lived_cow_age(other.longest_lived_cow_age),
      longest_lived_sheep_age(other.longest_lived_sheep_age),
      pregnancy_stall_occupant(const_cast<Barn &>(other).pregnancy_stall_occupant),
      longest_lived_cow_name(other.longest_lived_cow_name),
      longest_lived_sheep_name(other.longest_lived_sheep_name),
      stalls(const_cast<Barn &>(other).stalls)
{
}

Coop::Coop(Coop const & other)
    : upgrade_level(other.upgrade_level),
      stored_bushel_count(other.stored_bushel_count),
      has_mayonnaise_maker(other.has_mayonnaise_maker),
      stall_bushels(other.stall_bushels),
      has_contest_animal(other.has_contest_animal),
      contest_animal_index(other.contest_animal_index),
      longest_lived_chicken_age(other.longest_lived_chicken_age),
      longest_lived_chicken_name(other.longest_lived_chicken_name),
      stalls(const_cast<Coop &>(other).stalls),
      egg(const_cast<Coop &>(other).egg),
      incubator(const_cast<Coop &>(other).incubator)
{
}

Dog::Dog(Dog const & other)
    : Pet(other), state(other.state), state_data(other.state_data),
      frisbee_record(other.frisbee_record),
      frisbee_throws_today(other.frisbee_throws_today),
      frisbee_gauge_limit(other.frisbee_gauge_limit)
{
}

Animal::Animal(Animal const & other)
    : Actor(other), name(other.name), age(other.age),
      festival_winner(other.festival_winner), brushed(other.brushed),
      talked(other.talked), affection(other.affection)
{
}

Farmer::Farmer(Farmer const & other)
    : name(other.name),
      spouse_nickname(other.spouse_nickname),
      birthday(other.birthday),
      location(other.location),
      tool_levels(other.tool_levels),
      num_power_berries(other.num_power_berries),
      has_mystic_berry(other.has_mystic_berry),
      owns_shipping_basket(other.owns_shipping_basket),
      owns_dog_ball(other.owns_dog_ball),
      stamina(other.stamina),
      fatigue_half_units(other.fatigue_half_units),
      watering_can_water(other.watering_can_water),
      step_count(other.step_count),
      kappa_gem_minutes(other.kappa_gem_minutes),
      consecutive_zero_fatigue_days(other.consecutive_zero_fatigue_days),
      deepest_mine_floor(other.deepest_mine_floor),
      mole_hit_count(other.mole_hit_count),
      days_since_first_rucksack_upgrade(other.days_since_first_rucksack_upgrade),
      outfit_color(other.outfit_color),
      outfit_refresh_pending(other.outfit_refresh_pending),
      held_item(other.held_item),
      held_tool(other.held_tool),
      rucksack(other.rucksack)
{
}

Rucksack::Rucksack(Rucksack const & other)
    : items(other.items), tools(other.tools)
{
}

Rucksack::~Rucksack()
{
}

MoneyAccount::MoneyAccount(MoneyAccount const & other)
    : balance(other.balance),
      daily_total_exceeded_five_digits(other.daily_total_exceeded_five_digits),
      balance_exceeded_eight_digits(other.balance_exceeded_eight_digits),
      balance_reached_limit(other.balance_reached_limit),
      daily_history(other.daily_history), seasonal_history(other.seasonal_history),
      daily_maximum(other.daily_maximum), seasonal_maximum(other.seasonal_maximum)
{
}

MoneyAccount::~MoneyAccount()
{
}
