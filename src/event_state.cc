#include "constants/events.h"
#include "constants/festivals.h"
#include "event_state.hh"
#include "utility/container_algorithms.hh"

#include <algorithm>

extern template u16 const * std::find(u16 const *, u16 const *, u16 const &);
extern template u16 * std::find(u16 *, u16 *, u16 const &);

bool GameEventState::HasRegisteredEvents() const
{
    return registered_variables.count != 0;
}

void GameEventState::RegisterEventVariable(u16 value)
{
    u16 const * const first = registered_variables.values;
    u16 const * const end = registered_variables.values + registered_variables.count;
    if (std::find(first, end, value) == end)
    {
        u16 const * const value_pointer = &value;
        u32 const old_count = registered_variables.count;
        if (old_count < ARRAY_COUNT(registered_variables.values))
        {
            u16 * const entry = registered_variables.values + old_count;
            if (entry != nullptr)
                *entry = *value_pointer;
            registered_variables.count = old_count + 1;
        }
    }
}

void GameEventState::RemoveEventVariable(u16 value)
{
    u16 * const first = registered_variables.values;
    u16 * const end = registered_variables.values + registered_variables.count;
    u16 * const entry = std::find(first, end, value);
    if (entry != end && registered_variables.count != 0)
    {
        u16 * const last = registered_variables.values + registered_variables.count;
        u16 * const next = entry + 1;
        // Shift the live entries left without clearing the vacated slot.
        if (next != last)
            copy_ptrs_inl(next, last, entry, __true_type());
        --registered_variables.count;
    }
}

bool GameEventState::IsActiveRomanceEvent(u16 value) const
{
    return active_romance_event == value;
}

void GameEventState::SetActiveRomanceEvent(u16 value)
{
    active_romance_event = value;
}

// The caller checks the event ID before clearing the active slot.
void GameEventState::ClearActiveRomanceEvent(u16)
{
    active_romance_event = 0xFFFF;
}

// Preserve the native omissions: inactive entry storage, list padding,
// five padding bits, Carter job flag and ten Starry Night invitation flags.
GameEventState::GameEventState()
{
    active_romance_event = 0xFFFF;

    rick_black_heart_response = 0;
    rick_purple_heart_response = 0;
    rick_blue_heart_response = 0;
    rick_nickname_event_state = 0;
    kai_purple_heart_response = 0;
    stu_and_may_schedules_disabled = 0;
    kai_yellow_heart_response = 0;
    kai_nickname_event_state = 0;
    cliff_unknown_after_purple_heart = 0;
    cliff_unknown_after_blue_heart = 0;
    cliff_yellow_heart_doug_followup_state = 0;
    cliff_nickname_event_state = 0;
    gray_purple_heart_response = 0;
    gray_yellow_heart_response = 0;
    gray_nickname_event_state = 0;
    doctor_black_heart_response = 0;
    doctor_unknown_after_blue_heart = 0;
    doctor_yellow_heart_response = 0;
    doctor_nickname_event_state = 0;

    rick_karen_wedding_attendance_deferred = 0;
    rick_karen_wedding_missed = 0;
    popuri_kai_wedding_attendance_deferred = 0;
    popuri_kai_wedding_missed = 0;
    ann_cliff_wedding_attendance_deferred = 0;
    ann_cliff_wedding_missed = 0;
    mary_gray_wedding_attendance_deferred = 0;
    mary_gray_wedding_missed = 0;
    elli_doctor_wedding_attendance_deferred = 0;
    elli_doctor_wedding_missed = 0;

    tv_shopping_refrigerator_delivery_state = 0;
    tv_shopping_shelf_delivery_state = 0;
    tv_shopping_kitchen_delivery_state = 0;
    tv_shopping_carpet_delivery_state = 0;
    tv_shopping_large_bed_delivery_state = 0;
    tv_shopping_knife_delivery_state = 0;
    tv_shopping_frying_pan_delivery_state = 0;
    tv_shopping_pot_delivery_state = 0;
    tv_shopping_mixer_delivery_state = 0;
    tv_shopping_whisk_delivery_state = 0;
    tv_shopping_rolling_pin_delivery_state = 0;
    tv_shopping_oven_delivery_state = 0;
    tv_shopping_seasoning_set_delivery_state = 0;
    tv_shopping_power_berry_delivery_state = 0;
    tv_shopping_mirror_delivery_state = 0;
    tv_shopping_clock_delivery_state = 0;

    kai_anniversary_event_state = 0;
    kai_fiftieth_anniversary_gift_event_state = 0;
    cliff_anniversary_event_state = 0;
    cliff_fiftieth_anniversary_gift_event_state = 0;
    doctor_anniversary_event_state = 0;
    doctor_fiftieth_anniversary_gift_event_state = 0;
    rick_anniversary_event_state = 0;
    rick_fiftieth_anniversary_gift_event_state = 0;
    gray_anniversary_event_state = 0;
    gray_fiftieth_anniversary_gift_event_state = 0;
    kai_child_birthday_event_state = 0;
    cliff_child_birthday_event_state = 0;
    doctor_child_birthday_event_state = 0;
    rick_child_birthday_event_state = 0;
    gray_child_birthday_event_state = 0;
    kai_spouse_birthday_event_state = 0;
    cliff_spouse_birthday_event_state = 0;
    doctor_spouse_birthday_event_state = 0;
    rick_spouse_birthday_event_state = 0;
    gray_spouse_birthday_event_state = 0;
    kai_player_birthday_event_state = 0;
    cliff_player_birthday_event_state = 0;
    doctor_player_birthday_event_state = 0;
    rick_player_birthday_event_state = 0;
    gray_player_birthday_event_state = 0;
    kai_pregnancy_event_state = 0;
    cliff_pregnancy_event_state = 0;
    doctor_pregnancy_event_state = 0;
    rick_pregnancy_event_state = 0;
    gray_pregnancy_event_state = 0;
    kai_childbirth_event_state = 0;
    cliff_childbirth_event_state = 0;
    doctor_childbirth_event_state = 0;
    rick_childbirth_event_state = 0;
    gray_childbirth_event_state = 0;
    kai_child_first_steps_event_state = 0;
    cliff_child_first_steps_event_state = 0;
    doctor_child_first_steps_event_state = 0;
    rick_child_first_steps_event_state = 0;
    gray_child_first_steps_event_state = 0;
    kai_spouse_collapse_event_state = 0;
    cliff_spouse_collapse_event_state = 0;
    doctor_spouse_collapse_event_state = 0;
    rick_spouse_collapse_event_state = 0;
    gray_spouse_collapse_event_state = 0;
    kai_child_injury_event_state = 0;
    cliff_child_injury_event_state = 0;
    doctor_child_injury_event_state = 0;
    rick_child_injury_event_state = 0;
    gray_child_injury_event_state = 0;

    barley_foal_offer_event_state = 0;
    barley_horse_year_evaluation_event_state = 0;
    horse_race_power_berry_obtained = 0;
    frisbee_tournament_power_berry_obtained = 0;
    barley_horse_evaluation_failure_days = 0;
    barley_replacement_foal_event_state = 0;
    event_guard_state_001 = 0;
    event_guard_state_002 = 0;
    festival_day_announcement_event_state = 0;
    player_collapse_recovery_event_state = 0;
    rick_and_popuri_rush_to_sick_lillia_event_state = 0;
    rick_and_popuri_sick_lillia_followup_today = 0;
    lillia_reads_rods_letter_event_state = 0;
    rick_confronts_kai_about_popuri_event_state = 0;
    karen_comforts_lonely_rick_event_state = 0;
    popuri_asks_kai_for_necklace_event_state = 0;
    popuri_plans_lillia_birthday_gift_event_state = 0;
    barley_and_doug_discuss_joannas_phone_call_event_state = 0;
    event_guard_state_003 = 0;
    event_guard_state_004 = 0;
    may_phone_call_with_joanna_event_state = 0;
    saibara_visits_ellen_event_1_state = 0;
    saibara_visits_ellen_event_2_state = 0;
    gray_and_kai_friendship_event_state = 0;
    event_guard_state_005 = 0;
    duke_grape_harvest_invitation_event_state = 0;
    grape_harvest_job_told_cliff = 0;
    grape_harvest_job_told_gray = 0;
    grape_harvest_job_told_basil = 0;
    grape_harvest_job_told_jeff = 0;
    cliff_permanent_winery_job_event_state = 0;
    cliff_winery_employment_status = CLIFF_WINERY_NOT_EMPLOYED;
    duke_and_manna_secret_drinking_argument_event_state = 0;
    manna_flatters_jeff_event_state = 0;
    basil_letter_advice_event_state = 0;
    basil_letter_advice_choice = 0;
    basil_publishing_award_event_state = 0;
    anna_cooking_lessons_invitation_event_state = 0;
    anna_cooking_lessons_accepted = 0;
    anna_cooking_lesson_event_state = 0;
    anna_cooking_lessons_completed_count = 0;
    mary_and_gray_book_and_health_event_state = 0;
    mary_married_life_and_writing_event_state = 0;

    farm_introduction_and_shipping_tutorial_event_state = 0;
    thomas_random_item_request_event_state = EVENT_LIFECYCLE_NOT_STARTED;
    thomas_random_item_request_item = 0;
    thomas_random_item_request_choice = 0;
    thomas_random_item_request_delivery_state = THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE;
    harris_aja_letter_advice_event_state = 0;
    harris_aja_letter_advice_choice = 0;
    harris_aja_letter_advice_days = 0;
    harris_aja_letter_rejection_followup_event_state = 0;
    ellen_white_flower_legend_event_state = 0;
    ellen_white_flower_discovery_event_state = 0;
    ellen_grandfathers_hidden_letter_event_state = 0;
    ellen_knits_stocking_event_state = 0;
    ellen_stocking_yarn_special_response_blocked = 0;
    event_guard_state_006 = 0;
    elli_and_stu_play_together_event_state = 0;
    won_offers_to_buy_jeffs_painting_event_state = 0;
    jeff_and_sasha_store_credit_lesson_event_state = 0;
    manna_ajas_departure_advice_from_friends_event_state = 0;
    lillia_and_sasha_reminisce_about_jeffs_marriage_event_state = 0;
    karen_and_duke_drinking_contest_event_state = 0;
    won_and_karen_first_meeting_at_zacks_house_event_state = 0;
    doctor_reflects_on_parents_and_medical_calling_event_state = 0;
    jeff_blood_type_correction_event_state = 0;
    elli_studies_medicine_for_ellens_legs_event_state = 0;
    elli_treats_stus_cold_event_state = 0;
    carter_confessional_dream_predicts_good_fortune_event_state = 0;
    carter_church_back_door_mushroom_secret_event_state = 0;
    player_sneaks_past_sleeping_carter_event_state = 0;
    cliff_collapses_in_snow_event_state = 0;
    cliff_collapse_followup_event_state = 0;
    cliff_collapse_followup_days = 0;
    cliff_leaves_mineral_town_event_state = 0;
    ann_mothers_death_anniversary_event_state = 0;
    doug_and_duke_argument_event_state = 0;
    doug_and_duke_argument_choice = 0;
    ann_gives_doug_birthday_present_event_state = 0;
    ann_and_cliff_sibling_comparison_argument_event_state = 0;
    popuri_brings_customers_to_kais_beach_cafe_event_state = 0;
    kai_returns_for_summer_event_state = 0;

    kai_return_greeting_event_state = 0;
    kai_leaves_after_summer_event_state = 0;
    gotz_loses_motivation_event_state = 0;
    gotz_work_suspended = 0;
    gotz_regains_motivation_event_state = 0;
    gotz_and_harris_patrol_discussion_event_state = 0;
    zack_visits_sick_lillia_event_state = 0;
    zack_gives_fishing_rod_event_state = 0;
    zack_congratulates_catching_every_fish_event_state = 0;
    won_introduction_event_state = 0;
    won_apple_challenge_event_state = 0;
    won_vase_purchase_event_state = 0;
    event_unknown_after_won_vase_purchase = 0;
    van_introduction_event_state = 0;
    event_guard_state_008 = 0;
    event_guard_state_009 = 0;
    lou_or_ruby_introduction_event_state = 0;
    event_guard_state_010 = 0;
    event_guard_state_011 = 0;
    harvest_sprite_tea_party_event_state = 0;

    harvest_goddess_first_offering_event_state = 0;
    harvest_goddess_matchmaking_event_state = 0;
    hidden_marriage_candidate_preference = HIDDEN_MARRIAGE_CANDIDATE_NOT_SELECTED;
    harvest_goddess_power_berry_event_state = 0;
    harvest_goddess_jewel_exchange_event_state = 0;
    event_unknown_after_goddess_jewel_exchange = 0;
    kappa_first_cucumber_offering_event_state = 0;
    collect_power_berry_event_state = 0;
    kappa_mystic_berry_reward_event_state = 0;
    kappa_daily_appearance_event_state = 0;
    unmapped_kappa_event_flag = 0;
    kappa_jewel_exchange_event_state = 0;
    event_unknown_after_kappa_jewel_exchange = 0;
    village_girls_cooking_request_event_state = 0;
    event_guard_state_014 = 0;
    event_guard_state_015 = 0;
    golden_lumber_anger_dialogue_phase = GOLDEN_LUMBER_ANGER_DIALOGUE_INACTIVE;
    golden_lumber_anger_event_today_state = 0;
    jewels_of_truth_exchange_retry_state = 0;
    jewels_of_truth_found_count = 0;
    jewels_of_truth_reward_state = 0;
    shooting_star_wish_event_state = 0;
    event_unknown_after_shooting_star_wish = 0;
    event_guard_state_017 = 0;

    achievement_walked_10000_steps_state = 0;
    achievement_walked_100000_steps_state = 0;
    achievement_walked_1000000_steps_state = 0;
    achievement_walked_10000000_steps_state = 0;
    achievement_walked_100000000_steps_state = 0;
    achievement_walked_1000000000_steps_state = 0;
    achievement_shipped_10000_items_state = 0;
    achievement_shipped_100000_items_state = 0;
    achievement_shipped_1000000_items_state = 0;
    achievement_shipped_10000000_items_state = 0;
    achievement_shipped_100000000_items_state = 0;
    achievement_shipped_1000000000_items_state = 0;
    achievement_shipped_every_item_kind_state = 0;
    achievement_caught_10000_fish_state = 0;
    achievement_caught_100000_fish_state = 0;
    achievement_caught_1000000_fish_state = 0;
    achievement_caught_10000000_fish_state = 0;
    achievement_caught_100000000_fish_state = 0;
    achievement_caught_1000000000_fish_state = 0;
    achievement_caught_every_fish_species_state = 0;
    achievement_reached_spring_mine_b100_state = 0;
    achievement_reached_spring_mine_b200_state = 0;
    achievement_reached_spring_mine_bottom_state = 0;
    achievement_collected_every_spring_mine_item_state = 0;
    achievement_collected_every_lake_mine_item_state = 0;

    unmapped_family_event_state_1 = 0;
    unmapped_family_event_state_2 = 0;
    kappa_anniversary_event_state = 0;
    kappa_fiftieth_anniversary_gift_event_state = 0;
    kappa_child_birthday_event_state = 0;
    kappa_spouse_birthday_event_state = 0;
    kappa_player_birthday_event_state = 0;
    kappa_pregnancy_event_state = 0;
    kappa_childbirth_event_state = 0;
    kappa_child_first_steps_event_state = 0;
    kappa_child_injury_event_state = 0;
    unmapped_family_event_state_3 = 0;
    unmapped_family_event_state_4 = 0;
    won_anniversary_event_state = 0;
    won_fiftieth_anniversary_gift_event_state = 0;
    won_child_birthday_event_state = 0;
    won_spouse_birthday_event_state = 0;
    won_player_birthday_event_state = 0;
    won_pregnancy_event_state = 0;
    won_childbirth_event_state = 0;
    won_child_first_steps_event_state = 0;
    won_child_injury_event_state = 0;
    unmapped_family_event_state_5 = 0;
    unmapped_family_event_state_6 = 0;
    gourmet_anniversary_event_state = 0;
    gourmet_fiftieth_anniversary_gift_event_state = 0;
    gourmet_child_birthday_event_state = 0;
    gourmet_spouse_birthday_event_state = 0;
    gourmet_player_birthday_event_state = 0;
    gourmet_pregnancy_event_state = 0;
    gourmet_childbirth_event_state = 0;
    gourmet_child_first_steps_event_state = 0;
    gourmet_child_injury_event_state = 0;
    event_guard_state_018 = 0;
    event_guard_state_019 = 0;
    event_guard_state_020 = 0;
    new_year_rice_cake_festival_event_state = 0;
    event_guard_state_021 = 0;

    spring_thanksgiving_gift_exchanged_with_karen = 0;
    spring_thanksgiving_gift_exchanged_with_popuri = 0;
    spring_thanksgiving_gift_exchanged_with_mary = 0;
    spring_thanksgiving_gift_exchanged_with_elli = 0;
    spring_thanksgiving_gift_exchanged_with_ann = 0;
    spring_thanksgiving_gift_exchanged_with_rick = 0;
    spring_thanksgiving_gift_exchanged_with_kai = 0;
    spring_thanksgiving_gift_exchanged_with_gray = 0;
    spring_thanksgiving_gift_exchanged_with_doctor = 0;
    spring_thanksgiving_gift_exchanged_with_cliff = 0;
    spring_thanksgiving_gift_exchanged_with_won = 0;
    spring_thanksgiving_gift_exchanged_with_gourmet = 0;
    thanksgiving_rick_gift_event_state = 0;
    thanksgiving_kai_gift_event_state = 0;
    thanksgiving_gray_gift_event_state = 0;
    thanksgiving_doctor_gift_event_state = 0;
    thanksgiving_cliff_gift_event_state = 0;
    thanksgiving_won_gift_event_state = 0;
    thanksgiving_gourmet_gift_event_state = 0;

    spring_horse_race_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    spring_horse_race_player_entry_selected = FESTIVAL_PLAYER_ENTRY_NOT_SELECTED;
    spring_horse_race_phase = FESTIVAL_PHASE_INACTIVE;
    spring_horse_race_result = FESTIVAL_HORSE_RACE_RESULT_NOT_WON;
    cooking_festival_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    cooking_festival_opening_phase = FESTIVAL_PHASE_INACTIVE;
    cooking_festival_dish_category = 0;
    cooking_festival_judging_phase = FESTIVAL_PHASE_INACTIVE;
    cooking_festival_player_entered = 0;
    cooking_festival_player_dish_rating = 0;
    frisbee_tournament_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    frisbee_tournament_player_dog_entry_selected = FESTIVAL_PLAYER_ENTRY_NOT_SELECTED;
    beach_day_festival_phase = FESTIVAL_PHASE_INACTIVE;
    frisbee_tournament_result = FESTIVAL_CONTEST_RESULT_NOT_WON;
    chicken_festival_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    chicken_festival_player_entry_selected = FESTIVAL_PLAYER_ENTRY_NOT_SELECTED;
    chicken_festival_phase = FESTIVAL_PHASE_INACTIVE;
    chicken_festival_result = FESTIVAL_CONTEST_RESULT_NOT_WON;
    cow_festival_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    cow_festival_player_entry_selected = FESTIVAL_PLAYER_ENTRY_NOT_SELECTED;
    cow_festival_phase = FESTIVAL_PHASE_INACTIVE;
    cow_festival_result = FESTIVAL_CONTEST_RESULT_NOT_WON;
    fireworks_festival_phase = FESTIVAL_PHASE_INACTIVE;
    fireworks_festival_partner = FESTIVAL_FIREWORKS_PARTNER_NONE;
    music_festival_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    music_festival_player_performance_accepted = 0;
    music_festival_phase = FESTIVAL_PHASE_INACTIVE;
    harvest_festival_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    harvest_festival_phase = FESTIVAL_PHASE_INACTIVE;
    harvest_festival_ingredient_accepted = 0;
    harvest_festival_session_phase = HARVEST_FESTIVAL_SESSION_BEFORE_MEAL;
    daily_reset_event_flag = 0;
    moon_viewing_festival_event_state = 0;
    unmapped_festival_flag = 0;
    moon_viewing_festival_partner = 0;

    fall_horse_race_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    fall_horse_race_player_entry_selected = FESTIVAL_PLAYER_ENTRY_NOT_SELECTED;
    fall_horse_race_phase = FESTIVAL_PHASE_INACTIVE;
    fall_horse_race_result = FESTIVAL_HORSE_RACE_RESULT_NOT_WON;
    sheep_festival_invitation_event_state = FESTIVAL_INVITATION_NOT_TRIGGERED;
    sheep_festival_player_entry_selected = FESTIVAL_PLAYER_ENTRY_NOT_SELECTED;
    sheep_festival_phase = FESTIVAL_PHASE_INACTIVE;
    sheep_festival_result = FESTIVAL_CONTEST_RESULT_NOT_WON;
    pumpkin_festival_may_treat_visit_event_state = 0;
    pumpkin_festival_stu_treat_visit_event_state = 0;
    pumpkin_festival_popuri_treat_visit_event_state = 0;
    pumpkin_festival_farmhouse_spouse_event_state = 0;
    winter_thanksgiving_unknown_before_popuri_gift = 0;

    winter_thanksgiving_gift_given_to_popuri = 0;
    winter_thanksgiving_unknown_before_ann_gift = 0;
    winter_thanksgiving_gift_given_to_ann = 0;
    winter_thanksgiving_unknown_before_elli_gift = 0;
    winter_thanksgiving_gift_given_to_elli = 0;
    winter_thanksgiving_unknown_before_karen_gift = 0;
    winter_thanksgiving_gift_given_to_karen = 0;
    winter_thanksgiving_unknown_before_mary_gift = 0;
    winter_thanksgiving_gift_given_to_mary = 0;
    winter_thanksgiving_farmhouse_spouse_gift_event_state = 0;
    winter_thanksgiving_gift_given_to_kai = 0;
    winter_thanksgiving_gift_given_to_cliff = 0;
    winter_thanksgiving_gift_given_to_doctor = 0;
    winter_thanksgiving_gift_given_to_rick = 0;
    winter_thanksgiving_gift_given_to_gray = 0;
    winter_thanksgiving_gift_given_to_won = 0;
    winter_thanksgiving_gift_given_to_gourmet = 0;
    starry_night_invitation_mail_delivery_event_state = 0;

    starry_night_host = STARRY_NIGHT_HOST_NONE;
    starry_night_popuri_household_event_state = 0;
    starry_night_ann_household_event_state = 0;
    starry_night_elli_household_event_state = 0;
    starry_night_karen_household_event_state = 0;
    starry_night_mary_household_event_state = 0;
    starry_night_farmhouse_spouse_event_state = 0;
    starry_night_kai_event_state = 0;
    starry_night_cliff_event_state = 0;
    starry_night_doctor_event_state = 0;
    starry_night_rick_event_state = 0;
    starry_night_gray_event_state = 0;

    thomas_stocking_delivery_event_state = 0;
    thomas_stocking_gift_selection = THOMAS_STOCKING_GIFT_NONE;
    new_years_eve_noodle_festival_event_state = 0;
    new_year_sunrise_event_state = 0;
    new_year_sunrise_scene_write_marker = 0;

    karen_introduction_event_state = 0;
    popuri_introduction_event_state = 0;
    ann_introduction_event_state = 0;
    mary_introduction_event_state = 0;
    elli_introduction_event_state = 0;

    recipe_learned_from_lillia = 0;
    recipe_learned_from_barley = 0;
    recipe_learned_from_saibara = 0;
    recipe_learned_from_manna = 0;
    recipe_learned_from_basil = 0;
    recipe_learned_from_harris = 0;
    recipe_learned_from_ellen = 0;
    recipe_learned_from_sasha = 0;
    recipe_learned_from_doctor = 0;
    recipe_learned_from_carter = 0;
    recipe_learned_from_doug = 0;
    recipe_learned_from_kai = 0;
    recipe_learned_from_gotz = 0;
    recipe_learned_from_zack = 0;
    recipe_learned_from_chef = 0;

    gamecube_link_awl_player_profile_level = 0;
    gamecube_link_awl_child_profile_level = 0;
    gamecube_link_awl_takakura_profile_level = 0;
    gamecube_link_awl_romana_profile_level = 0;
    gamecube_link_awl_lumina_profile_level = 0;
    gamecube_link_awl_sebastian_profile_level = 0;
    gamecube_link_awl_wally_profile_level = 0;
    gamecube_link_awl_chris_profile_level = 0;
    gamecube_link_awl_hugh_profile_level = 0;
    gamecube_link_awl_grant_profile_level = 0;
    gamecube_link_awl_samantha_profile_level = 0;
    gamecube_link_awl_kate_profile_level = 0;
    gamecube_link_awl_galen_profile_level = 0;
    gamecube_link_awl_nina_profile_level = 0;
    gamecube_link_awl_daryl_profile_level = 0;
    gamecube_link_awl_gustafa_profile_level = 0;
    gamecube_link_awl_cody_profile_level = 0;
    gamecube_link_awl_kassey_profile_level = 0;
    gamecube_link_awl_patrick_profile_level = 0;
    gamecube_link_awl_murrey_profile_level = 0;
    gamecube_link_awl_tim_profile_level = 0;
    gamecube_link_awl_lou_or_ruby_profile_level = 0;
    gamecube_link_awl_nami_profile_level = 0;
    gamecube_link_awl_rock_profile_level = 0;
    gamecube_link_awl_griffin_profile_level = 0;
    gamecube_link_awl_muffy_profile_level = 0;
    gamecube_link_awl_carter_profile_level = 0;
    gamecube_link_awl_flora_profile_level = 0;
    gamecube_link_awl_vesta_profile_level = 0;
    gamecube_link_awl_marlin_profile_level = 0;
    gamecube_link_awl_celia_profile_level = 0;
    gamecube_link_awl_hardy_profile_level = 0;
    gamecube_link_awl_van_profile_level = 0;
    gamecube_link_awl_mooky_profile_level = 0;
    gamecube_link_awl_nak_profile_level = 0;
    gamecube_link_awl_nic_profile_level = 0;
    gamecube_link_awl_flak_profile_level = 0;

    tv_card_collector_chisato_episode_index = 0;
    tv_my_dear_princess_episode_index = 0;
    tv_dueling_chefs_episode_index = 0;
    tv_fairy_and_me_his_story_episode_index = 0;
    tv_fairy_and_me_her_story_episode_index = 0;
    tv_aaron_changes_episode_index = 0;
    tv_mechabot_ultror_episode_index = 0;
    tv_mechabot_ultror_zero_episode_index = 0;
    tv_star_lily_bandit_girl_episode_index = 0;
    tv_st_emerald_academy_episode_index = 0;
    tv_mine_research_group_episode_index = 0;
    tv_mineral_town_friends_profile_index = 0;
    tv_harvest_goddess_number_game_progress = 0;
    tv_fishing_hour_segment_index = 0;

    gamecube_link_van_dialogue_pending = 0;
    gamecube_link_lou_or_ruby_dialogue_pending = 0;
    gamecube_link_ellen_dialogue_pending = 0;
    gamecube_link_barley_dialogue_pending = 0;
    gamecube_link_rick_dialogue_pending = 0;
    gamecube_link_thomas_dialogue_pending = 0;
    gamecube_link_jeff_dialogue_pending = 0;
    gamecube_link_carter_dialogue_pending = 0;
    gamecube_link_gotz_dialogue_pending = 0;
    gamecube_link_harvest_sprites_dialogue_pending = 0;
    gamecube_link_thomas_cooking_record_dialogue_pending = 0;
    gamecube_link_harris_murrey_dialogue_pending = 0;
    gamecube_link_carter_strange_forest_creature_dialogue_pending = 0;
    gamecube_link_stu_valley_lizard_dialogue_pending = 0;
    gamecube_link_basil_tartan_dialogue_pending = 0;
    gamecube_link_sasha_hugh_track_record_dialogue_pending = 0;
    gamecube_link_zack_takakura_dialogue_pending = 0;
    gamecube_link_jeff_cody_dialogue_pending = 0;
    gamecube_link_barley_land_turtle_dialogue_pending = 0;
    gamecube_link_lillia_chihuahua_dialogue_pending = 0;
    gamecube_link_doug_griffin_dialogue_pending = 0;
    gamecube_link_may_moving_teddy_bear_dialogue_pending = 0;
    gamecube_link_reserved_dialogue_pending_61 = 0;
    gamecube_link_reserved_dialogue_pending_62 = 0;
    gamecube_link_reserved_dialogue_pending_63 = 0;
    gamecube_link_reserved_dialogue_pending_64 = 0;
    gamecube_link_reserved_dialogue_pending_65 = 0;
    gamecube_link_reserved_dialogue_pending_66 = 0;
    gamecube_link_reserved_dialogue_pending_67 = 0;
    gamecube_link_reserved_dialogue_pending_68 = 0;
    gamecube_link_van_album_unlock_dialogue_pending = 0;
    gamecube_link_update_in_progress = 0;
    gamecube_link_lou_or_ruby_recipes_learned = 0;
    gamecube_link_lou_or_ruby_reward_dialogues_pending = 0;
    gamecube_link_lou_or_ruby_recipe_unlocks_pending = 0;
    gamecube_link_van_introduction_available = 0;
    gamecube_link_lou_or_ruby_introduction_available = 0;
    gamecube_link_hundred_million_g_milestone_recorded = 0;
    gamecube_link_villager_friendship_milestone_recorded = 0;
    gamecube_link_all_crops_shipped_milestone_recorded = 0;
    gamecube_link_farm_animal_affection_milestone_recorded = 0;
    gamecube_link_all_minerals_shipped_milestone_recorded = 0;
    gamecube_link_all_fish_species_caught_milestone_recorded = 0;
    gamecube_link_one_million_steps_milestone_recorded = 0;
    gamecube_link_fifty_years_milestone_recorded = 0;
    gamecube_link_ten_thousand_fish_caught_milestone_recorded = 0;
    gamecube_link_golden_lumber_on_farm_milestone_recorded = 0;
    gamecube_link_mountain_and_seaside_cottages_milestone_recorded = 0;
    gamecube_link_mythic_tool_milestone_recorded = 0;
    gamecube_link_ten_frisbee_wins_milestone_recorded = 0;
    gamecube_link_ten_horse_race_wins_milestone_recorded = 0;
    gamecube_link_ten_chicken_festival_wins_milestone_recorded = 0;
    gamecube_link_ten_cow_festival_wins_milestone_recorded = 0;
    gamecube_link_ten_sheep_festival_wins_milestone_recorded = 0;
    gamecube_link_thomas_cooking_record_dialogue_stage = 0;
    gamecube_link_level = 0;

    jewel_of_truth_from_refrigerator_collected = 0;
    jewel_of_truth_from_horse_race_prize_exchange_collected = 0;
    jewel_of_truth_purchased_from_won = 0;
    jewel_of_truth_from_calendar_collected = 0;
    jewel_of_truth_from_bookshelf_collected = 0;
    jewel_of_truth_from_harvest_goddess_math_quiz_collected = 0;
    jewel_of_truth_from_dog_house_collected = 0;
    jewel_of_truth_from_street_lamp_collected = 0;
    jewel_of_truth_from_water_tank_collected = 0;
    golden_lumber_was_on_farm_at_day_start = 0;
    harvest_goddess_offering_made_today = 0;
    harvest_goddess_offering_reward_cycle = 0;
    kappa_cucumber_offering_made_today = 0;
    kappa_cucumber_offering_reward_cycle = 0;
    church_confession_used_today = 0;
    entered_farmhouse_today = 0;
    kappa_marriage_blessing_received = 0;
    shared_called_script_argument = 0;

    rick_karen_rival_wedding_pending = 0;
    popuri_kai_rival_wedding_pending = 0;
    mary_gray_rival_wedding_pending = 0;
    elli_doctor_rival_wedding_pending = 0;
    ann_cliff_rival_wedding_pending = 0;
    wedding_anniversaries_elapsed = 0;

    frisbee_tournament_wins = 0;
    horse_race_wins = 0;
    chicken_festival_wins = 0;
    cow_festival_wins = 0;
    sheep_festival_wins = 0;
    cooking_festival_wins = 0;
    shop_purchase_cycle_count = 0;
    queen_of_the_night_offerings_toward_pressed_flower = 0;
    unmapped_event_flag_1 = 0;
    unmapped_event_flag_2 = 0;
    harvest_goddess_rock_paper_scissors_100_win_achievement_recorded = 0;
    harvest_goddess_number_guessing_100_win_achievement_recorded = 0;
    gourmet_lunch_visit_occurred_this_month = 0;
    gourmet_dinner_visit_occurred_this_month = 0;

    girls_sleep_over_event_completed = 0;
    event_unknown_after_girls_sleep_over = 0;
    popuri_cooking_request_state = GIRLS_COOKING_REQUEST_STATE_INACTIVE;
    ann_cooking_request_state = GIRLS_COOKING_REQUEST_STATE_INACTIVE;
    elli_cooking_request_state = GIRLS_COOKING_REQUEST_STATE_INACTIVE;
    karen_cooking_request_state = GIRLS_COOKING_REQUEST_STATE_INACTIVE;
    mary_cooking_request_state = GIRLS_COOKING_REQUEST_STATE_INACTIVE;
    won_purple_heart_apple_mixup_event_completed = 0;
    won_apple_shuffle_game_introduced = 0;
    farm_degree_100_point_event_recorded = 0;
    won_item_selling_service_unlocked = 0;
    hundred_question_quiz_score_reward_received = 0;
    all_seven_rings_obtained = 0;

    tv_fairy_and_me_his_story_completed = 0;
    tv_card_collector_chisato_completed = 0;
    tv_my_dear_princess_completed = 0;
    tv_aaron_changes_completed = 0;
    tv_mechabot_ultror_completed = 0;
    tv_mechabot_ultror_zero_completed = 0;
    tv_st_emerald_academy_completed = 0;
    tv_star_lily_bandit_girl_completed = 0;
    tv_fairy_and_me_her_story_completed = 0;
    fish_pond_large_fish_count = 0;
    fish_pond_medium_fish_count = 0;
    fish_pond_small_fish_count = 0;

    rings.anniversary = 0;
    rings.ten_million_steps = 0;
    rings.birthday = 0;
    rings.wedding = 0;
    rings.mailbox = 0;
    rings.starry_night = 0;
    rings.winter_thanksgiving = 0;
}
