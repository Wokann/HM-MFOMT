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
    /* +0E.0 */ u32 rick_black_heart_event_choice : 1;
    /* +0E.1 */ u32 rick_purple_heart_event_choice : 1;
    /* +0E.2 */ u32 rick_blue_heart_event_choice : 1;
    /* +0E.3 */ u32 rick_nickname_event_state : 2;
    /* +0E.5 */ u32 kai_purple_heart_event_choice : 2;
    /* +0E.7 */ u32 stu_and_may_schedules_disabled : 1;
    u8 unk_0F[0x1C - 0x0F];
    u32 : 5;
    /* +1C.5 */ u32 kai_pregnancy_event_state : 2;
    /* +1C.7 */ u32 cliff_pregnancy_event_state : 2;
    /* +1D.1 */ u32 doctor_pregnancy_event_state : 2;
    /* +1D.3 */ u32 rick_pregnancy_event_state : 2;
    /* +1D.5 */ u32 gray_pregnancy_event_state : 2;
    u32 : 17;
    u32 : 3;
    /* +20.3 */ u32 kai_spouse_collapse_event_state : 2;
    /* +20.5 */ u32 cliff_spouse_collapse_event_state : 2;
    /* +20.7 */ u32 doctor_spouse_collapse_event_state : 2;
    /* +21.1 */ u32 rick_spouse_collapse_event_state : 2;
    /* +21.3 */ u32 gray_spouse_collapse_event_state : 2;
    u32 : 19;
    u32 : 17;
    /* +26.1 */ u32 player_collapse_recovery_event_state : 2;
    u32 : 13;
    u32 : 18;
    /* +2A.2 */ u32 told_cliff_about_grape_harvest_job : 1;
    u32 : 4;
    /* +2A.7 */ u32 cliff_permanent_winery_job_event_state : 2;
    u32 : 7;
    u32 : 18;
    /* +2E.2 */ u32 thomas_random_item_request_event_state : 2;
    /* +2E.4 */ u32 thomas_random_item_requested_item_index : 4;
    /* +2F.0 */ u32 thomas_random_item_request_choice : 1;
    /* +2F.1 */ u32 thomas_random_item_request_delivery_state : 2;
    u32 : 5;
    u8 unk_30[0x34 - 0x30];
    u32 : 14;
    /* +35.6 */ u32 cliff_collapse_followup_event_state : 2;
    u32 : 2;
    /* +36.2 */ u32 cliff_leaves_mineral_town_event_state : 2;
    u32 : 9;
    /* +37.5 */ u32 popuri_brings_customers_to_kais_beach_cafe_event_state : 2;
    u32 : 1;
    u32 : 14;
    /* +39.6 */ u32 zack_gives_fishing_rod_event_state : 2;
    u32 : 11;
    /* +3B.3 */ u32 van_introduction_event_state : 2;
    u32 : 3;
    u32 : 1;
    /* +3C.1 */ u32 lou_or_ruby_introduction_event_state : 2;
    u32 : 15;
    /* +3E.2 */ u32 harvest_goddess_jewel_exchange_state : 2;
    u32 : 10;
    /* +3F.6 */ u32 kappa_daily_appearance_event_state : 2;
    u32 : 1;
    /* +40.1 */ u32 kappa_jewel_exchange_state : 2;
    u32 : 16;
    /* +42.3 */ u32 jewels_of_truth_found_count : 4;
    u32 : 2;
    /* +43.1 */ u32 shooting_star_wish_event_state : 2;
    u32 : 5;
    u32 : 22;
    /* +46.6 */ u32 achievement_shipped_every_item_kind_state : 2;
    u32 : 8;
    u32 : 12;
    /* +49.4 */ u32 achievement_collected_every_spring_mine_item_state : 2;
    /* +49.6 */ u32 achievement_collected_every_lake_mine_item_state : 2;
    u32 : 14;
    /* +4B.6 */ u32 kappa_pregnancy_event_state : 2;
    u32 : 20;
    /* +4E.4 */ u32 won_pregnancy_event_state : 2;
    u32 : 10;
    u32 : 10;
    /* +51.2 */ u32 gourmet_pregnancy_event_state : 2;
    u32 : 12;
    /* +53.0 */ u32 new_year_rice_cake_festival_event_state : 2;
    u32 : 31;
    /* +57.1 */ u32 festival_horse_race_player_entry_selected : 1;
    /* +57.2 */ u32 spring_festival_horse_race_festival_active : 2;
    u32 : 3;
    /* +57.7 */ u32 cooking_festival_active : 2;
    u32 : 3;
    /* +58.4 */ u32 cooking_festival_completed : 2;
    u32 : 6;
    /* +59.4 */ u32 frisbee_tournament_player_dog_entry_selected : 1;
    /* +59.5 */ u32 beach_day_festival_active : 2;
    u32 : 4;
    /* +5A.3 */ u32 chicken_festival_active : 2;
    u32 : 4;
    /* +5B.1 */ u32 cow_festival_session_state : 2;
    u32 : 9;
    /* +5C.4 */ u32 music_festival_active : 2;
    u32 : 2;
    /* +5D.0 */ u32 harvest_festival_active : 2;
    u32 : 3;
    /* +5D.5 */ u32 moon_viewing_festival_event_state : 2;
    u32 : 7;
    /* +5E.6 */ u32 fall_festival_horse_race_player_entry_selected : 1;
    /* +5E.7 */ u32 fall_festival_horse_race_festival_active : 2;
    u32 : 4;
    /* +5F.5 */ u32 sheep_festival_active : 2;
    u32 : 1;
    /* +60.0 */ u32 pumpkin_festival_may_treat_visit_state : 2;
    /* +60.2 */ u32 pumpkin_festival_stu_treat_visit_state : 2;
    /* +60.4 */ u32 pumpkin_festival_popuri_treat_visit_state : 2;
    u32 : 26;
    u8 unk_64[0x68 - 0x64];
    u32 : 11;
    /* +69.3 */ u32 new_years_eve_noodle_festival_event_state : 2;
    /* +69.5 */ u32 new_year_sunrise_event_state : 2;
    u32 : 17;
    u32 : 9;
    /* +6D.1 */ u32 gamecube_link_awl_player_profile_level : 2;
    /* +6D.3 */ u32 gamecube_link_awl_child_profile_level : 2;
    /* +6D.5 */ u32 gamecube_link_awl_takakura_profile_level : 2;
    /* +6D.7 */ u32 gamecube_link_awl_romana_profile_level : 2;
    /* +6E.1 */ u32 gamecube_link_awl_lumina_profile_level : 2;
    /* +6E.3 */ u32 gamecube_link_awl_sebastian_profile_level : 2;
    /* +6E.5 */ u32 gamecube_link_awl_wally_profile_level : 2;
    /* +6E.7 */ u32 gamecube_link_awl_chris_profile_level : 2;
    /* +6F.1 */ u32 gamecube_link_awl_hugh_profile_level : 2;
    /* +6F.3 */ u32 gamecube_link_awl_grant_profile_level : 2;
    /* +6F.5 */ u32 gamecube_link_awl_samantha_profile_level : 2;
    /* +6F.7 */ u32 gamecube_link_awl_kate_profile_level : 2;
    /* +70.1 */ u32 gamecube_link_awl_galen_profile_level : 2;
    /* +70.3 */ u32 gamecube_link_awl_nina_profile_level : 2;
    /* +70.5 */ u32 gamecube_link_awl_daryl_profile_level : 2;
    /* +70.7 */ u32 gamecube_link_awl_gustafa_profile_level : 2;
    /* +71.1 */ u32 gamecube_link_awl_cody_profile_level : 2;
    /* +71.3 */ u32 gamecube_link_awl_kassey_profile_level : 2;
    /* +71.5 */ u32 gamecube_link_awl_patrick_profile_level : 2;
    /* +71.7 */ u32 gamecube_link_awl_murrey_profile_level : 2;
    /* +72.1 */ u32 gamecube_link_awl_tim_profile_level : 2;
    /* +72.3 */ u32 gamecube_link_awl_lou_or_ruby_profile_level : 2;
    /* +72.5 */ u32 gamecube_link_awl_nami_profile_level : 2;
    /* +72.7 */ u32 gamecube_link_awl_rock_profile_level : 2;
    /* +73.1 */ u32 gamecube_link_awl_griffin_profile_level : 2;
    /* +73.3 */ u32 gamecube_link_awl_muffy_profile_level : 2;
    /* +73.5 */ u32 gamecube_link_awl_carter_profile_level : 2;
    /* +73.7 */ u32 gamecube_link_awl_flora_profile_level : 2;
    /* +74.1 */ u32 gamecube_link_awl_vesta_profile_level : 2;
    /* +74.3 */ u32 gamecube_link_awl_marlin_profile_level : 2;
    /* +74.5 */ u32 gamecube_link_awl_celia_profile_level : 2;
    /* +74.7 */ u32 gamecube_link_awl_hardy_profile_level : 2;
    /* +75.1 */ u32 gamecube_link_awl_van_profile_level : 2;
    /* +75.3 */ u32 gamecube_link_awl_mooky_profile_level : 2;
    /* +75.5 */ u32 gamecube_link_awl_nak_profile_level : 2;
    /* +75.7 */ u32 gamecube_link_awl_nic_profile_level : 2;
    /* +76.1 */ u32 gamecube_link_awl_flak_profile_level : 2;
    u32 : 13;
    u8 unk_78[0x80 - 0x78];
    u32 : 28;
    /* +83.4 */ u32 gamecube_link_lou_or_ruby_reward_dialogues_pending : 4;
    u8 unk_84[0x88 - 0x84];
    u32 : 4;
    /* +88.4 */ u32 jewel_of_truth_from_festival_horse_race_prize_exchange_collected : 1;
    /* +88.5 */ u32 jewel_of_truth_purchased_from_won : 1;
    u32 : 6;
    /* +89.4 */ u32 golden_lumber_was_on_farm_at_day_start : 1;
    u32 : 15;
    /* +8B.4 */ u32 rick_and_karen_rival_wedding_routing_state : 1;
    /* +8B.5 */ u32 popuri_and_kai_rival_wedding_routing_state : 1;
    /* +8B.6 */ u32 mary_and_gray_rival_wedding_routing_state : 1;
    /* +8B.7 */ u32 elli_and_doctor_rival_wedding_routing_state : 1;
    /* +8C.0 */ u32 ann_and_cliff_rival_wedding_routing_state : 1;
    u32 : 31;
    u8 unk_90[0x9C - 0x90];
    /* +9C.0 */ u32 anniversary_ring_obtained : 1;
    /* +9C.1 */ u32 ten_million_steps_ring_obtained : 1;
    /* +9C.2 */ u32 birthday_ring_obtained : 1;
    /* +9C.3 */ u32 wedding_ring_obtained : 1;
    /* +9C.4 */ u32 mailbox_ring_obtained : 1;
    /* +9C.5 */ u32 starry_night_ring_obtained : 1;
    /* +9C.6 */ u32 winter_thanksgiving_ring_obtained : 1;
    u32 : 25;
};

#endif // EVENT_STATE_HH
