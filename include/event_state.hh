#ifndef EVENT_STATE_HH
#define EVENT_STATE_HH

#include "prelude.h"

#include <string.h>

// Registration holds at most three variable IDs. Only [values, values +
// count) is live; the final two bytes are the list's natural alignment padding.
// Copying neither clears inactive entries nor copies that padding.
struct GameEventVariableList {
    GameEventVariableList() : count(0) {}
    GameEventVariableList(GameEventVariableList const & other) : count(0)
    {
        u32 const copied_count = other.count;
        if (copied_count != 0)
            memmove(values, other.values, copied_count * sizeof(values[0]));
        count = copied_count;
    }

    u32 count;
    u16 values[3];
};

enum RingIndex {
    RING_ANNIVERSARY,
    RING_TEN_MILLION_STEPS,
    RING_BIRTHDAY,
    RING_WEDDING,
    RING_MAILBOX,
    RING_STARRY_NIGHT,
    RING_WINTER_THANKSGIVING,
};

struct ObtainedRings {
    // The seven saved flags occupy the low byte, in script variable order.
    i32 ShiftToSignBit(RingIndex ring) const
    {
        u32 flags = *reinterpret_cast<u8 const *>(this);
        return static_cast<i32>(flags << (31 - ring));
    }

    u32 anniversary : 1;
    u32 ten_million_steps : 1;
    u32 birthday : 1;
    u32 wedding : 1;
    u32 mailbox : 1;
    u32 starry_night : 1;
    u32 winter_thanksgiving : 1;
};

// Saved at +0x2164.
struct GameEventState {
    GameEventState();
    GameEventState(GameEventState const & other);
    bool HasRegisteredEvents() const;
    void RegisterEventVariable(u16 value);
    void RemoveEventVariable(u16 value);
    bool IsActiveRomanceEvent(u16 value) const;
    void SetActiveRomanceEvent(u16 value);
    void ClearActiveRomanceEvent(u16 event_id);

    // Three deduplicated event VARIABLE IDs; these are not script IDs.
    GameEventVariableList registered_variables;
    // Separate from the three-entry registration list; FFFF means none.
    u16 active_romance_event;

    u32 rick_black_heart_event_choice : 1;
    u32 rick_purple_heart_event_choice : 1;
    u32 rick_blue_heart_event_choice : 1;
    u32 rick_nickname_event_state : 2;
    u32 kai_purple_heart_event_choice : 2;
    u32 stu_and_may_schedules_disabled : 1;
    u32 kai_yellow_heart_event_choice : 1;
    u32 kai_nickname_event_state : 2;
    u32 cliff_unknown_after_purple_heart : 1;
    u32 cliff_unknown_after_blue_heart : 1;
    u32 cliff_yellow_heart_event_choice : 1;
    u32 cliff_nickname_event_state : 2;
    u32 gray_purple_heart_event_choice : 1;
    u32 gray_yellow_heart_event_choice : 1;
    u32 gray_nickname_event_state : 2;
    u32 doctor_black_heart_event_choice : 1;
    u32 doctor_unknown_after_blue_heart : 1;
    u32 doctor_yellow_heart_event_choice : 1;
    u32 doctor_nickname_event_state : 2;

    u32 rick_karen_wedding_attendance_deferred : 1;
    u32 rick_karen_wedding_missed : 1;
    u32 popuri_kai_wedding_attendance_deferred : 1;
    u32 popuri_kai_wedding_missed : 1;
    u32 ann_cliff_wedding_attendance_deferred : 1;
    u32 ann_cliff_wedding_missed : 1;
    u32 mary_gray_wedding_attendance_deferred : 1;
    u32 mary_gray_wedding_missed : 1;
    u32 elli_doctor_wedding_attendance_deferred : 1;
    u32 elli_doctor_wedding_missed : 1;

    u32 tv_shopping_refrigerator_delivery_state : 2;
    u32 tv_shopping_shelf_delivery_state : 2;
    u32 tv_shopping_kitchen_delivery_state : 2;
    u32 tv_shopping_carpet_delivery_state : 2;
    u32 tv_shopping_large_bed_delivery_state : 2;
    u32 tv_shopping_knife_delivery_state : 2;
    u32 tv_shopping_frying_pan_delivery_state : 2;
    u32 tv_shopping_pot_delivery_state : 2;
    u32 tv_shopping_mixer_delivery_state : 2;
    u32 tv_shopping_whisk_delivery_state : 2;
    u32 tv_shopping_rolling_pin_delivery_state : 2;
    u32 tv_shopping_oven_delivery_state : 2;
    u32 tv_shopping_seasoning_set_delivery_state : 2;
    u32 tv_shopping_power_berry_delivery_state : 2;
    u32 tv_shopping_mirror_delivery_state : 2;
    u32 tv_shopping_clock_delivery_state : 2;

    u32 kai_anniversary_event_state : 2;
    u32 kai_anniversary_morning_reminder_state : 2;
    u32 cliff_anniversary_event_state : 2;
    u32 cliff_anniversary_morning_reminder_state : 2;
    u32 doctor_anniversary_event_state : 2;
    u32 doctor_anniversary_morning_reminder_state : 2;
    u32 rick_anniversary_event_state : 2;
    u32 rick_anniversary_morning_reminder_state : 2;
    u32 gray_anniversary_event_state : 2;
    u32 gray_anniversary_morning_reminder_state : 2;
    u32 kai_child_birthday_event_state : 2;
    u32 cliff_child_birthday_event_state : 2;
    u32 doctor_child_birthday_event_state : 2;
    u32 rick_child_birthday_event_state : 2;
    u32 gray_child_birthday_event_state : 2;
    u32 kai_family_event_child_stage_1_state : 2;
    u32 cliff_family_event_child_stage_1_state : 2;
    u32 doctor_family_event_child_stage_1_state : 2;
    u32 rick_family_event_child_stage_1_state : 2;
    u32 gray_family_event_child_stage_1_state : 2;
    u32 kai_family_event_child_stage_2_state : 2;
    u32 cliff_family_event_child_stage_2_state : 2;
    u32 doctor_family_event_child_stage_2_state : 2;
    u32 rick_family_event_child_stage_2_state : 2;
    u32 gray_family_event_child_stage_2_state : 2;
    u32 kai_pregnancy_event_state : 2;
    u32 cliff_pregnancy_event_state : 2;
    u32 doctor_pregnancy_event_state : 2;
    u32 rick_pregnancy_event_state : 2;
    u32 gray_pregnancy_event_state : 2;
    u32 kai_childbirth_event_state : 2;
    u32 cliff_childbirth_event_state : 2;
    u32 doctor_childbirth_event_state : 2;
    u32 rick_childbirth_event_state : 2;
    u32 gray_childbirth_event_state : 2;
    u32 kai_child_first_steps_event_state : 2;
    u32 cliff_child_first_steps_event_state : 2;
    u32 doctor_child_first_steps_event_state : 2;
    u32 rick_child_first_steps_event_state : 2;
    u32 gray_child_first_steps_event_state : 2;
    u32 kai_spouse_collapse_event_state : 2;
    u32 cliff_spouse_collapse_event_state : 2;
    u32 doctor_spouse_collapse_event_state : 2;
    u32 rick_spouse_collapse_event_state : 2;
    u32 gray_spouse_collapse_event_state : 2;
    u32 kai_child_injury_event_state : 2;
    u32 cliff_child_injury_event_state : 2;
    u32 doctor_child_injury_event_state : 2;
    u32 rick_child_injury_event_state : 2;
    u32 gray_child_injury_event_state : 2;

    u32 barley_foal_offer_event_state : 2;
    u8 barley_horse_year_evaluation_event_state : 2;
    u32 festival_horse_race_power_berry_obtained : 1;
    u32 frisbee_tournament_power_berry_obtained : 1;
    u32 : 5; // +23 bit 5 through +24 bit 1: untouched padding.
    u32 days_since_failed_horse_year_evaluation : 7;
    u8 barley_replacement_foal_event_state : 2;
    u8 event_guard_state_001 : 2;
    u8 event_guard_state_002 : 2;
    u32 festival_day_announcement_event_state : 2;
    u8 player_collapse_recovery_event_state : 2;
    u8 rick_and_popuri_rush_to_sick_lillia_event_state : 2;
    u32 rick_and_popuri_sick_lillia_followup_state : 1;
    u32 lillia_reads_rods_letter_event_state : 2;
    u32 rick_confronts_kai_about_popuri_event_state : 2;
    u32 karen_comforts_lonely_rick_event_state : 2;
    u32 popuri_asks_kai_for_necklace_event_state : 2;
    u32 popuri_plans_lillia_birthday_gift_event_state : 2;
    u32 barley_and_doug_discuss_joannas_phone_call_event_state : 2;
    u32 event_guard_state_003 : 2;
    u32 event_guard_state_004 : 2;
    u32 may_phone_call_with_joanna_event_state : 2;
    u32 saibara_visits_ellen_event_1_state : 2;
    u32 saibara_visits_ellen_event_2_state : 2;
    u32 gray_and_kai_friendship_event_state : 2;
    u32 event_guard_state_005 : 2;
    u32 duke_grape_harvest_invitation_event_state : 2;
    u32 told_cliff_about_grape_harvest_job : 1;
    u32 told_gray_about_grape_harvest_job : 1;
    u32 told_basil_about_grape_harvest_job : 1;
    u32 told_jeff_about_grape_harvest_job : 1;
    u32 told_carter_about_grape_harvest_job : 1; // Preserved by the native constructor.
    u32 cliff_permanent_winery_job_event_state : 2;
    u32 cliff_winery_employment_status : 2;
    u32 duke_and_manna_missing_juice_argument_event_state : 2;
    u32 manna_flatters_jeff_event_state : 2;
    u32 basil_letter_advice_event_state : 2;
    u32 basil_letter_advice_choice : 1;
    u32 basil_publishing_award_event_state : 2;
    u32 anna_cooking_lessons_invitation_event_state : 2;
    u32 anna_cooking_lessons_accepted : 1;
    u32 anna_cooking_lesson_event_state : 2;
    u32 anna_cooking_lessons_completed_count : 3;
    u32 mary_and_gray_book_and_health_event_state : 2;
    u32 mary_married_life_and_writing_event_state : 2;

    u32 farm_introduction_and_shipping_tutorial_state : 2;
    u32 thomas_random_item_request_event_state : 2;
    u32 thomas_random_item_requested_item_index : 4;
    u32 thomas_random_item_request_choice : 1;
    u32 thomas_random_item_request_delivery_state : 2;
    u32 harris_aja_letter_advice_event_state : 2;
    u32 harris_aja_letter_advice_choice : 1;
    u32 days_since_harris_aja_letter_advice : 5;
    u32 harris_aja_letter_rejection_followup_state : 2;
    u32 ellen_white_flower_legend_event_state : 2;
    u32 ellen_white_flower_discovery_event_state : 2;
    u32 ellen_grandfathers_hidden_letter_event_state : 2;
    u32 ellen_knits_stocking_event_state : 2;
    u32 ellen_stocking_yarn_special_response_blocked : 1;
    u32 event_guard_state_006 : 2;
    u32 elli_and_stu_play_together_event_state : 2;
    u32 won_offers_to_buy_jeffs_painting_event_state : 2;
    u32 jeff_and_sasha_store_credit_lesson_event_state : 2;
    u32 manna_ajas_departure_advice_from_friends_event_state : 2;
    u32 lillia_and_sasha_reminisce_about_jeffs_marriage_event_state : 2;
    u32 karen_and_duke_drinking_contest_event_state : 2;
    u32 won_and_karen_first_meeting_at_zacks_house_event_state : 2;
    u32 doctor_reflects_on_parents_and_medical_calling_event_state : 2;
    u32 jeff_blood_type_correction_event_state : 2;
    u32 elli_studies_medicine_for_ellens_legs_event_state : 2;
    u32 elli_treats_stus_cold_event_state : 2;
    u32 carter_confessional_dream_predicts_good_fortune_event_state : 2;
    u32 carter_church_back_door_mushroom_secret_event_state : 2;
    u32 player_sneaks_past_sleeping_carter_event_state : 2;
    u32 cliff_collapses_in_snow_event_state : 2;
    u32 cliff_collapse_followup_event_state : 2;
    u32 cliff_collapse_followup_delay_day_counter : 2;
    u32 cliff_leaves_mineral_town_event_state : 2;
    u32 ann_mothers_death_anniversary_event_state : 2;
    u32 doug_and_duke_argument_event_state : 2;
    u32 doug_and_duke_argument_choice : 1;
    u32 ann_gives_doug_birthday_present_event_state : 2;
    u32 ann_and_cliff_sibling_comparison_argument_event_state : 2;
    u32 popuri_brings_customers_to_kais_beach_cafe_event_state : 2;
    u32 kai_returns_for_summer_event_state : 2;

    u32 kai_return_greeting_event_state : 2;
    u32 kai_leaves_after_summer_event_state : 2;
    u32 gotz_loses_motivation_event_state : 2;
    u32 gotz_work_suspended : 1;
    u32 gotz_regains_motivation_event_state : 2;
    u32 gotz_and_harris_patrol_discussion_event_state : 2;
    u32 zack_visits_sick_lillia_event_state : 2;
    u32 zack_gives_fishing_rod_event_state : 2;
    u32 zack_congratulates_catching_every_fish_event_state : 2;
    u32 won_introduction_event_state : 2;
    u32 won_apple_challenge_event_state : 2;
    u32 won_vase_purchase_event_state : 2;
    u32 event_unknown_after_won_vase_purchase : 3;
    u32 van_introduction_event_state : 2;
    u32 event_guard_state_008 : 2;
    u32 event_guard_state_009 : 2;
    u32 lou_or_ruby_introduction_event_state : 2;
    u32 event_guard_state_010 : 2;
    u32 event_guard_state_011 : 2;
    u32 harvest_sprite_tea_party_event_state : 2;

    u32 harvest_goddess_first_offering_event_state : 2;
    u32 harvest_goddess_ten_offerings_matchmaking_event_state : 2;
    u32 harvest_goddess_chosen_as_favorite_value : 3;
    u32 harvest_goddess_ten_offerings_power_berry_state : 2;
    u32 harvest_goddess_jewel_exchange_state : 2;
    u32 event_unknown_after_goddess_jewel_exchange : 4;
    u32 kappa_first_cucumber_offering_state : 2;
    u32 collect_power_berry_event_state : 2;
    u32 kappa_mystic_berry_reward_state : 2;
    u32 kappa_daily_appearance_event_state : 2;
    u32 unmapped_kappa_event_flag : 1;
    u32 kappa_jewel_exchange_state : 2;
    u32 event_unknown_after_kappa_jewel_exchange : 4;
    u32 village_girls_cooking_request_event_state : 2;
    u32 event_guard_state_014 : 2;
    u32 event_guard_state_015 : 2;
    u32 golden_lumber_anger_dialogue_variant_state : 2;
    u32 golden_lumber_anger_event_today_state : 2;
    u32 jewels_of_truth_exchange_retry_state : 2;
    u32 jewels_of_truth_found_count : 4;
    u32 jewels_of_truth_reward_state : 2;
    u32 shooting_star_wish_event_state : 2;
    u32 event_unknown_after_shooting_star_wish : 1;
    u32 event_guard_state_017 : 2;

    u32 achievement_walked_10000_steps_state : 2;
    u32 achievement_walked_100000_steps_state : 2;
    u32 achievement_walked_1000000_steps_state : 2;
    u32 achievement_walked_10000000_steps_state : 2;
    u32 achievement_walked_100000000_steps_state : 2;
    u32 achievement_walked_1000000000_steps_state : 2;
    u32 achievement_shipped_10000_items_state : 2;
    u32 achievement_shipped_100000_items_state : 2;
    u32 achievement_shipped_1000000_items_state : 2;
    u32 achievement_shipped_10000000_items_state : 2;
    u32 achievement_shipped_100000000_items_state : 2;
    u32 achievement_shipped_1000000000_items_state : 2;
    u32 achievement_shipped_every_item_kind_state : 2;
    u32 achievement_caught_10000_fish_state : 2;
    u32 achievement_caught_100000_fish_state : 2;
    u32 achievement_caught_1000000_fish_state : 2;
    u32 achievement_caught_10000000_fish_state : 2;
    u32 achievement_caught_100000000_fish_state : 2;
    u32 achievement_caught_1000000000_fish_state : 2;
    u32 achievement_caught_every_fish_species_state : 2;
    u32 achievement_reached_spring_mine_b100_state : 2;
    u32 achievement_reached_spring_mine_b200_state : 2;
    u32 achievement_reached_spring_mine_bottom_state : 2;
    u32 achievement_collected_every_spring_mine_item_state : 2;
    u32 achievement_collected_every_lake_mine_item_state : 2;

    u32 unmapped_family_event_state_1 : 2;
    u32 unmapped_family_event_state_2 : 2;
    u32 kappa_anniversary_and_birthday_event_state : 2;
    u32 kappa_fiftieth_anniversary_gift_event_state : 2;
    u32 kappa_family_event_child_stage_1_state : 2;
    u32 kappa_family_event_child_stage_2_state : 2;
    u32 kappa_family_event_child_stage_3_state : 2;
    u32 kappa_pregnancy_event_state : 2;
    u32 kappa_childbirth_event_state : 2;
    u32 kappa_child_first_steps_event_state : 2;
    u32 kappa_child_injury_event_state : 2;
    u32 unmapped_family_event_state_3 : 2;
    u32 unmapped_family_event_state_4 : 2;
    u32 won_anniversary_and_birthday_event_state : 2;
    u32 won_fiftieth_anniversary_gift_event_state : 2;
    u32 won_family_event_child_stage_1_state : 2;
    u32 won_family_event_child_stage_2_state : 2;
    u32 won_family_event_child_stage_3_state : 2;
    u32 won_pregnancy_event_state : 2;
    u32 won_childbirth_event_state : 2;
    u32 won_child_first_steps_event_state : 2;
    u32 won_child_injury_event_state : 2;
    u32 unmapped_family_event_state_5 : 2;
    u32 unmapped_family_event_state_6 : 2;
    u32 gourmet_anniversary_and_birthday_event_state : 2;
    u32 gourmet_fiftieth_anniversary_gift_event_state : 2;
    u32 gourmet_family_event_child_stage_1_state : 2;
    u32 gourmet_family_event_child_stage_2_state : 2;
    u32 gourmet_family_event_child_stage_3_state : 2;
    u32 gourmet_pregnancy_event_state : 2;
    u32 gourmet_childbirth_event_state : 2;
    u32 gourmet_child_first_steps_event_state : 2;
    u32 gourmet_child_injury_event_state : 2;
    u32 event_guard_state_018 : 2;
    u32 event_guard_state_019 : 2;
    u32 event_guard_state_020 : 2;
    u32 new_year_rice_cake_festival_event_state : 2;
    u32 event_guard_state_021 : 2;

    u32 spring_thanksgiving_gift_exchanged_with_karen : 1;
    u32 spring_thanksgiving_gift_exchanged_with_popuri : 1;
    u32 spring_thanksgiving_gift_exchanged_with_mary : 1;
    u32 spring_thanksgiving_gift_exchanged_with_elli : 1;
    u32 spring_thanksgiving_gift_exchanged_with_ann : 1;
    u32 thanksgiving_gift_exchanged_with_rick : 2;
    u32 thanksgiving_gift_exchanged_with_kai : 1;
    u32 thanksgiving_gift_exchanged_with_gray : 1;
    u32 thanksgiving_gift_exchanged_with_doctor : 1;
    u32 thanksgiving_gift_exchanged_with_cliff : 1;
    u32 thanksgiving_gift_exchanged_with_won : 1;
    u32 thanksgiving_gift_exchanged_with_gourmet : 1;
    u32 thanksgiving_gift_interaction_state_with_rick : 2;
    u32 thanksgiving_gift_interaction_state_with_kai : 2;
    u32 thanksgiving_gift_interaction_state_with_gray : 2;
    u32 thanksgiving_gift_interaction_state_with_doctor : 2;
    u32 thanksgiving_gift_interaction_state_with_cliff : 2;
    u32 thanksgiving_gift_interaction_state_with_won : 2;
    u32 thanksgiving_gift_interaction_state_with_gourmet : 2;

    u32 festival_horse_race_invitation_event_state : 2;
    u32 festival_horse_race_player_entry_selected : 1;
    u32 spring_festival_horse_race_festival_active : 2;
    u32 spring_festival_horse_race_result : 1;
    u32 cooking_festival_invitation_event_state : 2;
    u32 cooking_festival_active : 2;
    u32 cooking_festival_dish_category : 3;
    u32 cooking_festival_completed : 2;
    u32 cooking_festival_player_entered : 1;
    u32 cooking_festival_player_dish_rating : 3;
    u32 frisbee_tournament_invitation_event_state : 2;
    u32 frisbee_tournament_player_dog_entry_selected : 1;
    u32 beach_day_festival_active : 2;
    u32 frisbee_tournament_result : 1;
    u32 chicken_festival_invitation_event_state : 2;
    u32 chicken_festival_player_entry_selected : 1;
    u32 chicken_festival_active : 2;
    u32 chicken_festival_result : 1;
    u32 cow_festival_invitation_event_state : 2;
    u32 cow_festival_player_entry_selected : 1;
    u32 cow_festival_session_state : 2;
    u32 cow_festival_player_result : 1;
    u32 fireworks_festival_active : 2;
    u32 fireworks_festival_partner : 3;
    u32 music_festival_invitation_event_state : 2;
    u32 music_festival_player_performance_accepted : 1;
    u32 music_festival_active : 2;
    u32 harvest_festival_invitation_event_state : 2;
    u32 harvest_festival_active : 2;
    u32 harvest_festival_contributed_ingredient_accepted : 1;
    u32 harvest_festival_session_phase : 1;
    u32 daily_reset_event_flag : 1;
    u32 moon_viewing_festival_event_state : 2;
    bool unmapped_festival_flag : 1;
    u32 festival_moon_viewing_partner_index : 4;

    u32 fall_festival_horse_race_invitation_event_state : 2;
    u32 fall_festival_horse_race_player_entry_selected : 1;
    u32 fall_festival_horse_race_festival_active : 2;
    u32 fall_festival_horse_race_result : 1;
    u32 sheep_festival_invitation_event_state : 2;
    u32 sheep_festival_player_entry_selected : 1;
    u32 sheep_festival_active : 2;
    u32 sheep_festival_result : 1;
    u32 pumpkin_festival_may_treat_visit_state : 2;
    u32 pumpkin_festival_stu_treat_visit_state : 2;
    u32 pumpkin_festival_popuri_treat_visit_state : 2;
    u32 pumpkin_festival_farmhouse_spouse_event_state : 2;
    u32 winter_thanksgiving_unknown_before_popuri_gift : 2;

    u32 winter_thanksgiving_gift_given_to_popuri : 1;
    u32 winter_thanksgiving_unknown_before_ann_gift : 2;
    u32 winter_thanksgiving_gift_given_to_ann : 1;
    u32 winter_thanksgiving_unknown_before_elli_gift : 2;
    u32 winter_thanksgiving_gift_given_to_elli : 1;
    u32 winter_thanksgiving_unknown_before_karen_gift : 2;
    u32 winter_thanksgiving_gift_given_to_karen : 1;
    u32 winter_thanksgiving_unknown_before_mary_gift : 2;
    u32 winter_thanksgiving_gift_given_to_mary : 1;
    u32 winter_thanksgiving_farmhouse_spouse_gift_event_state : 2;
    u32 winter_thanksgiving_gift_given_to_kai : 1;
    u32 winter_thanksgiving_gift_given_to_cliff : 1;
    u32 winter_thanksgiving_gift_given_to_doctor : 1;
    u32 winter_thanksgiving_gift_given_to_rick : 1;
    u32 winter_thanksgiving_gift_given_to_gray : 1;
    u32 winter_thanksgiving_gift_given_to_won : 1;
    u32 winter_thanksgiving_gift_given_to_gourmet : 1;
    u32 starry_night_invitation_mail_delivery_event_state : 2;

    u32 festival_starry_night_host_index : 4;
    u32 starry_night_popuri_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_ann_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_elli_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_karen_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_mary_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_kai_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_cliff_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_doctor_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_rick_invitation_handled : 1; // Preserved by the native constructor.
    u32 starry_night_gray_invitation_handled : 1; // Preserved by the native constructor.
    u16 starry_night_popuri_household_event_state : 2;
    u16 starry_night_ann_household_event_state : 2;
    u16 starry_night_elli_household_event_state : 2;
    u16 starry_night_karen_household_event_state : 2;
    u16 starry_night_mary_household_event_state : 2;
    u16 starry_night_farmhouse_spouse_event_state : 2;
    u16 starry_night_kai_event_state : 2;
    u16 starry_night_cliff_event_state : 2;
    u16 starry_night_doctor_event_state : 2;
    u16 starry_night_rick_event_state : 2;
    u16 starry_night_gray_event_state : 2;

    u32 thomas_stocking_delivery_event_state : 2;
    u32 thomas_stocking_gift_selection : 3;
    u32 new_years_eve_noodle_festival_event_state : 2;
    u32 new_year_sunrise_event_state : 2;
    u32 new_year_sunrise_scene_write_marker : 1;

    u32 karen_introduction_event_state : 2;
    u32 popuri_introduction_event_state : 2;
    u32 ann_introduction_event_state : 2;
    u32 mary_introduction_event_state : 2;
    u32 elli_introduction_event_state : 2;

    u32 recipe_learned_from_lillia : 1;
    u32 recipe_learned_from_barley : 1;
    u32 recipe_learned_from_saibara : 1;
    u32 recipe_learned_from_manna : 1;
    u32 recipe_learned_from_basil : 1;
    u32 recipe_learned_from_harris : 1;
    u32 recipe_learned_from_ellen : 1;
    u32 recipe_learned_from_sasha : 1;
    u32 recipe_learned_from_doctor : 1;
    u32 recipe_learned_from_carter : 1;
    u32 recipe_learned_from_doug : 1;
    u32 recipe_learned_from_kai : 1;
    u32 recipe_learned_from_gotz : 1;
    u32 recipe_learned_from_zack : 1;
    u32 recipe_learned_from_chef : 1;

    u32 gamecube_link_awl_player_profile_level : 2;
    u32 gamecube_link_awl_child_profile_level : 2;
    u32 gamecube_link_awl_takakura_profile_level : 2;
    u32 gamecube_link_awl_romana_profile_level : 2;
    u32 gamecube_link_awl_lumina_profile_level : 2;
    u32 gamecube_link_awl_sebastian_profile_level : 2;
    u32 gamecube_link_awl_wally_profile_level : 2;
    u32 gamecube_link_awl_chris_profile_level : 2;
    u32 gamecube_link_awl_hugh_profile_level : 2;
    u32 gamecube_link_awl_grant_profile_level : 2;
    u32 gamecube_link_awl_samantha_profile_level : 2;
    u32 gamecube_link_awl_kate_profile_level : 2;
    u32 gamecube_link_awl_galen_profile_level : 2;
    u32 gamecube_link_awl_nina_profile_level : 2;
    u32 gamecube_link_awl_daryl_profile_level : 2;
    u32 gamecube_link_awl_gustafa_profile_level : 2;
    u32 gamecube_link_awl_cody_profile_level : 2;
    u32 gamecube_link_awl_kassey_profile_level : 2;
    u32 gamecube_link_awl_patrick_profile_level : 2;
    u32 gamecube_link_awl_murrey_profile_level : 2;
    u32 gamecube_link_awl_tim_profile_level : 2;
    u32 gamecube_link_awl_lou_or_ruby_profile_level : 2;
    u32 gamecube_link_awl_nami_profile_level : 2;
    u32 gamecube_link_awl_rock_profile_level : 2;
    u32 gamecube_link_awl_griffin_profile_level : 2;
    u32 gamecube_link_awl_muffy_profile_level : 2;
    u32 gamecube_link_awl_carter_profile_level : 2;
    u32 gamecube_link_awl_flora_profile_level : 2;
    u32 gamecube_link_awl_vesta_profile_level : 2;
    u32 gamecube_link_awl_marlin_profile_level : 2;
    u32 gamecube_link_awl_celia_profile_level : 2;
    u32 gamecube_link_awl_hardy_profile_level : 2;
    u32 gamecube_link_awl_van_profile_level : 2;
    u32 gamecube_link_awl_mooky_profile_level : 2;
    u32 gamecube_link_awl_nak_profile_level : 2;
    u32 gamecube_link_awl_nic_profile_level : 2;
    u32 gamecube_link_awl_flak_profile_level : 2;

    u32 tv_card_collector_chisato_episode_index : 4;
    u32 tv_my_dear_princess_episode_index : 6;
    u32 tv_dueling_chefs_episode_index : 4;
    u32 tv_fairy_and_me_his_story_episode_index : 6;
    u32 tv_fairy_and_me_her_story_episode_index : 6;
    u32 tv_aaron_changes_episode_index : 6;
    u32 tv_mechabot_ultror_episode_index : 6;
    u32 tv_mechabot_genesis_reminder_index : 6;
    u32 tv_star_lily_bandit_girl_episode_index : 6;
    u32 tv_st_emerald_academy_episode_index : 4;
    u32 tv_mine_research_group_episode_index : 4;
    u32 tv_mineral_town_friends_profile_index : 6;
    u32 tv_harvest_goddess_number_game_progress : 3;
    u32 tv_fishing_hour_segment_index : 2;

    u32 gamecube_link_van_dialogue_pending : 1;
    u32 gamecube_link_lou_or_ruby_dialogue_pending : 1;
    u32 gamecube_link_ellen_dialogue_pending : 1;
    u32 gamecube_link_barley_dialogue_pending : 1;
    u32 gamecube_link_rick_dialogue_pending : 1;
    u32 gamecube_link_thomas_dialogue_pending : 1;
    u32 gamecube_link_jeff_dialogue_pending : 1;
    u32 gamecube_link_carter_dialogue_pending : 1;
    u32 gamecube_link_gotz_dialogue_pending : 1;
    u32 gamecube_link_harvest_sprites_dialogue_pending : 1;
    u32 gamecube_link_thomas_cooking_record_dialogue_pending : 1;
    u32 gamecube_link_harris_murrey_dialogue_pending : 1;
    u32 gamecube_link_carter_strange_forest_creature_dialogue_pending : 1;
    u32 gamecube_link_stu_valley_lizard_dialogue_pending : 1;
    u32 gamecube_link_basil_tartan_dialogue_pending : 1;
    u32 gamecube_link_sasha_hugh_track_record_dialogue_pending : 1;
    u32 gamecube_link_zack_takakura_dialogue_pending : 1;
    u32 gamecube_link_jeff_cody_dialogue_pending : 1;
    u32 gamecube_link_barley_land_turtle_dialogue_pending : 1;
    u32 gamecube_link_lillia_chihuahua_dialogue_pending : 1;
    u32 gamecube_link_doug_griffin_dialogue_pending : 1;
    u32 gamecube_link_may_moving_teddy_bear_dialogue_pending : 1;
    u32 gamecube_link_reserved_dialogue_pending_61 : 1;
    u32 gamecube_link_reserved_dialogue_pending_62 : 1;
    u32 gamecube_link_reserved_dialogue_pending_63 : 1;
    u32 gamecube_link_reserved_dialogue_pending_64 : 1;
    u32 gamecube_link_reserved_dialogue_pending_65 : 1;
    u32 gamecube_link_reserved_dialogue_pending_66 : 1;
    u32 gamecube_link_reserved_dialogue_pending_67 : 1;
    u32 gamecube_link_reserved_dialogue_pending_68 : 1;
    u32 gamecube_link_van_album_unlock_dialogue_pending : 1;
    u32 gamecube_link_update_in_progress : 1;
    u32 gamecube_link_lou_or_ruby_recipes_learned : 4;
    u32 gamecube_link_lou_or_ruby_reward_dialogues_pending : 4;
    u32 gamecube_link_lou_or_ruby_recipe_unlocks_pending : 4;
    u32 gamecube_link_van_introduction_available : 1;
    u32 gamecube_link_lou_or_ruby_introduction_available : 1;
    u32 gamecube_link_hundred_million_g_milestone_recorded : 1;
    u32 gamecube_link_villager_friendship_milestone_recorded : 1;
    u32 gamecube_link_all_crops_shipped_milestone_recorded : 1;
    u32 gamecube_link_farm_animal_affection_milestone_recorded : 1;
    u32 gamecube_link_all_minerals_shipped_milestone_recorded : 1;
    u32 gamecube_link_all_fish_species_caught_milestone_recorded : 1;
    u32 gamecube_link_one_million_steps_milestone_recorded : 1;
    u32 gamecube_link_fifty_years_milestone_recorded : 1;
    u32 gamecube_link_ten_thousand_fish_caught_milestone_recorded : 1;
    u32 gamecube_link_golden_lumber_on_farm_milestone_recorded : 1;
    u32 gamecube_link_mountain_and_seaside_cottages_milestone_recorded : 1;
    u32 gamecube_link_mythic_tool_milestone_recorded : 1;
    u32 gamecube_link_ten_frisbee_wins_milestone_recorded : 1;
    u32 gamecube_link_ten_festival_horse_race_wins_milestone_recorded : 1;
    u32 gamecube_link_ten_chicken_festival_wins_milestone_recorded : 1;
    u32 gamecube_link_ten_cow_festival_wins_milestone_recorded : 1;
    u32 gamecube_link_ten_sheep_festival_wins_milestone_recorded : 1;
    u32 gamecube_link_thomas_cooking_record_dialogue_stage : 4;
    u32 gamecube_link_level : 8;

    u32 jewel_of_truth_from_refrigerator_collected : 1;
    u32 jewel_of_truth_from_festival_horse_race_prize_exchange_collected : 1;
    u32 jewel_of_truth_purchased_from_won : 1;
    u32 jewel_of_truth_from_calendar_collected : 1;
    u32 jewel_of_truth_from_bookshelf_collected : 1;
    u32 jewel_of_truth_from_harvest_goddess_math_quiz_collected : 1;
    u32 jewel_of_truth_from_dog_house_collected : 1;
    u32 jewel_of_truth_from_street_lamp_collected : 1;
    u32 jewel_of_truth_from_water_tank_collected : 1;
    u32 golden_lumber_was_on_farm_at_day_start : 1;
    u32 harvest_goddess_offering_made_today : 1;
    u32 harvest_goddess_offering_reward_cycle : 4;
    u32 kappa_cucumber_offering_made_today : 1;
    u32 kappa_cucumber_offering_reward_cycle : 4;
    u32 church_confession_used_today : 1;
    u32 entered_farmhouse_today : 1;
    u32 kappa_marriage_blessing_received : 1;
    u32 shared_called_script_argument : 2;

    u32 rick_and_karen_rival_wedding_routing_state : 1;
    u32 popuri_and_kai_rival_wedding_routing_state : 1;
    u32 mary_and_gray_rival_wedding_routing_state : 1;
    u32 elli_and_doctor_rival_wedding_routing_state : 1;
    u32 ann_and_cliff_rival_wedding_routing_state : 1;
    u32 wedding_anniversaries_elapsed : 6;

    u32 frisbee_tournament_wins : 8;
    u32 festival_horse_race_wins : 8;
    u32 chicken_festival_wins : 8;
    u32 cow_festival_wins : 8;
    u32 sheep_festival_wins : 8;
    u32 cooking_festival_wins : 8;
    u32 shop_purchase_count_cyclic : 8;
    u32 queen_of_the_night_offerings_toward_pressed_flower : 8;
    u32 unmapped_event_flag_1 : 1;
    u32 unmapped_event_flag_2 : 1;
    u32 harvest_goddess_rock_paper_scissors_100_win_achievement_recorded : 1;
    u32 harvest_goddess_number_guessing_100_win_achievement_recorded : 1;
    u32 gourmet_lunch_visit_occurred_this_month : 1;
    u32 gourmet_dinner_visit_occurred_this_month : 1;

    u32 girls_sleep_over_event_completed : 1;
    u32 event_unknown_after_girls_sleep_over : 1;
    u32 popuri_cooking_request_state : 2;
    u32 ann_cooking_request_state : 2;
    u32 elli_cooking_request_state : 2;
    u32 karen_cooking_request_state : 2;
    u32 mary_cooking_request_state : 2;
    u32 won_purple_heart_apple_mixup_event_completed : 1;
    u32 won_apple_shuffle_game_introduced : 1;
    u32 farm_degree_event_flag : 1;
    u32 won_item_selling_service_unlocked : 1;
    u32 hundred_question_quiz_score_reward_received : 1;
    u32 all_seven_rings_completion_state : 1;

    u32 tv_fairy_and_me_his_story_completed : 1;
    u32 tv_card_collector_chisato_completed : 1;
    u32 tv_my_dear_princess_completed : 1;
    u32 tv_aaron_changes_completed : 1;
    u32 tv_mechabot_ultror_completed : 1;
    u32 tv_mechabot_genesis_completed : 1;
    u32 tv_st_emerald_academy_completed : 1;
    u32 tv_star_lily_bandit_girl_completed : 1;
    u32 tv_fairy_and_me_her_story_completed : 1;
    u32 fish_pond_large_fish_count : 8;
    u32 fish_pond_medium_fish_count : 8;
    u32 fish_pond_small_fish_count : 8;

    ObtainedRings rings;
};

#endif // EVENT_STATE_HH
