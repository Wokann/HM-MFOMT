#include "prelude.h"
#include "scene_text_variables.hh"
#include FOMT_TEXT_INCLUDE(scene_text_variables.cc)
#include "game_state.hh"

GameSceneTextVariables::GameSceneTextVariables(GameStateSaveImage * image)
    : save(image) {}

static inline UiTextSubstitution MakeSceneTextSubstitution(char const * source)
{
    return UiTextSubstitution(true, FixedStr<31>(source));
}

UiTextSubstitution GameSceneTextVariables::Lookup(u32 code)
{
    switch (code) {
    case PLAYER_NAME:
        if (save->farm.HasGoldenLumber() &&
            save->event_state.golden_lumber_was_on_farm_at_day_start)
            return MakeSceneTextSubstitution(gText_Scene_GoldenLumberPlayerName);
        return MakeSceneTextSubstitution(save->farmer.GetName());
    case HORSE_NAME: {
        Horse const * horse = save->farm.GetHorse();
        return UiTextSubstitution(true,
            FixedStr<31>(horse != nullptr ? horse->GetName() : gText_Scene_NoHorseName));
    }
    case DOG_NAME:
        return MakeSceneTextSubstitution(save->dog.GetName());
    case PLAYER_NICKNAME:
        return MakeSceneTextSubstitution(save->farmer.GetNickname());
    case CHILD_NAME:
        if (save->npcs.GetChild() != nullptr)
            return MakeSceneTextSubstitution(save->npcs.GetChild()->GetName());
        return MakeSceneTextSubstitution(gText_Scene_NoChildName);
    case FARM_NAME:
        return MakeSceneTextSubstitution(save->farm.GetName());
    case VARIABLE_1:
    case VARIABLE_2:
    case VARIABLE_3:
    case VARIABLE_4:
        return UiTextSubstitution(true, FixedStr<31>(values[code - VARIABLE_1]));
    case LINK_PARTNER_FARM_NAME:
        return MakeSceneTextSubstitution(save->link_record.partner_farm_name);
    case LINK_PARTNER_PLAYER_NAME:
        return MakeSceneTextSubstitution(save->link_record.partner_player_name);
    case LINK_PARTNER_CHILD_NAME:
        return MakeSceneTextSubstitution(save->link_record.partner_child_name);
    }
    return UiTextSubstitution(false, FixedStr<31>());
}

void GameSceneTextVariables::Set(u32 slot, char const * text)
{
    FixedStr<MAX_VALUE_BYTES> value(text);
    values[slot] = value;
}
