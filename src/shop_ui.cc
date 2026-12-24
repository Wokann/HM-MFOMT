#include "shop_ui.hh"
#include "ui_state.hh"

void SetShopMessageText(ShopScreenCore * core, char const * text)
{
    UiStateOwner & ui = core->dialog;

    EnableUiWindowSounds(ui, UI_SOUND_TEXT);
    EnableUiWindowSounds(ui, UI_SOUND_WAIT);
    EnableUiWindowSounds(ui, UI_SOUND_OPEN);
    EnableUiWindowSounds(ui, UI_SOUND_UNUSED);
    EnableUiWindowSounds(ui, UI_SOUND_MOVE_CHOICE);
    EnableUiWindowSounds(ui, UI_SOUND_CONFIRM_CHOICE);

    SetUiWindowText(&ui, text);
}

void SetShopDescriptionText(ShopScreenCore * core, char const * text)
{
    UiStateOwner & ui = core->dialog;
    DisableUiWindowSounds(ui, UI_SOUND_TEXT);
    DisableUiWindowSounds(ui, UI_SOUND_WAIT);
    DisableUiWindowSounds(ui, UI_SOUND_OPEN);
    DisableUiWindowSounds(ui, UI_SOUND_UNUSED);
    DisableUiWindowSounds(ui, UI_SOUND_MOVE_CHOICE);
    DisableUiWindowSounds(ui, UI_SOUND_CONFIRM_CHOICE);
    SetUiWindowTextAtSpeedWithVariables(&ui,
        text, 0, nullptr);
}

u8 IsShopCancelReady(ShopScreenCore const * core)
{
    return core->cancel_ready;
}

u8 IsShopConfirmReady(ShopScreenCore const * core)
{
    return core->confirm_ready;
}

void SetVCountCompareRegister(void * receiver, u16 line)
{
    REG_DISPSTAT = REG_DISPSTAT & 0xFF;
    REG_DISPSTAT = REG_DISPSTAT | (line << 8);
}
