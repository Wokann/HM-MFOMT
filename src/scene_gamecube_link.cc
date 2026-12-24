#include "constants/entities.h"
#include "constants/link.h"
#include "obj_palette_collection.hh"
#include "prelude.h"
#pragma implementation "scene_gamecube_link_callbacks.hh"
#include "scene_gamecube_link.hh"
#include "game_state.hh"
#include "hardware_blend_owner.hh"
#include "interrupt.h"
#include "interrupt_table.h"
#include "obj_tile_collection.hh"

GameCubeLinkUiCore::GameCubeLinkUiCore(GameStateSaveImage * image)
    : result(GAMECUBE_LINK_RESULT_CANCELED_OR_FAILED),
      data(new GameCubeLinkSaveData(image)), save(image),
      ui(0, 29, 0, 0, ObjTileCollection(), ObjPaletteCollection()),
      music(1), link_ui_initial_byte(0), phase(LINK_PHASE_SHOW_RESTRICTION), phase_changed(true)
{
}

GameCubeLinkUiCore::~GameCubeLinkUiCore()
{
}

void GameCubeLinkUiCore::Run()
{
    EnableHardwareForcedBlank(this);
    WriteHardwareDisplayFlags(GetHardwareDisplayState(&this->state)->registers.background_control[0], BGCNT_SCREENBASE(29) | BGCNT_MOSAIC);
    WriteHardwareDisplayFlags(GetHardwareDisplayState(&this->state)->registers.background_control[1], BGCNT_SCREENBASE(30) | BGCNT_MOSAIC | BGCNT_PRIORITY(1));
    WriteHardwareDisplayFlags(GetHardwareDisplayState(&this->state)->registers.background_control[2], BGCNT_SCREENBASE(31) | BGCNT_MOSAIC | BGCNT_PRIORITY(2));
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], 0x8000);
    GetHardwareDisplayState(&this->state)->SetDisplayFlags(DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    CopyHardwareDma3(gUiSharedTiles, BG_CHAR_BLOCKS[0], gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], 32);
    FillHardwareDma3(0x03FF03FF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    OpenUiWindow(&ui);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
    SetUiWindowNameplate(&ui, save->npcs.GetCharacterName(ENTITY_HARVEST_GODDESS));
    ExchangeInterruptHandler(IRQ_INDEX_SERIAL, HandleJoyBusInterrupt);
    AcknowledgeAndEnableInterrupts(INTR_FLAG_SERIAL);
    SetInterruptNestingMask(IRQ_INDEX_VBLANK, INTR_FLAG_SERIAL);
    WriteHardwareDisplayRegister(*GetHardwareDisplayState(&this->state),
        REG_BASE + REG_OFFSET_BLDCNT, BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state)));
    blend.object->blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    bool finished = false;
    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        Update();
        previous_ui_state = ui.GetState();
        HardwareCoreState * input = GetHardwareCoreState(&this->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
        HardwareLinkedList * links = GetHardwareCommandList(&this->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
        HardwareMusicPlayerSlot * player = &music;
        ui_state = ui.Update(&input->input, sprites, display, links, interrupts, player);
        if (phase_changed) {
            phase_changed = false;
            switch (phase) {
            case LINK_PHASE_SHOW_RESTRICTION: break;
            case LINK_PHASE_WAIT_FOR_RESTRICTION: break;
            case LINK_PHASE_ASK_TO_EXCHANGE: break;
            case LINK_PHASE_WAIT_FOR_CHOICE: break;
            case LINK_PHASE_START_TRANSFER: break;
            case LINK_PHASE_WAIT_FOR_TRANSFER: break;
            case LINK_PHASE_WAIT_FOR_ERROR:
                switch (GetResult()) {
                case TRANSFER_SUCCESS: break;
                case TRANSFER_CANCELED_OR_FAILED:
                    SetUiWindowText(&ui, gText_LinkCommunication_QuitCommunication);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    break;
                case TRANSFER_CANCELED_BY_PARTNER:
                    SetUiWindowText(&ui, gText_LinkCommunication_OtherPlayerCanceled);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    break;
                case TRANSFER_RECORD_REJECTED:
                    SetUiWindowText(&ui, gText_LinkCommunication_IncompatibleGameData);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    break;
                }
                break;
            case LINK_PHASE_WAIT_FOR_MESSAGE: break;
            case LINK_PHASE_FADE_OUT: break;
            }
        }
        switch (phase) {
        case LINK_PHASE_SHOW_RESTRICTION:
            SetUiWindowText(&ui, gText_LinkCommunication_ExchangeRestriction);
            ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
            SetPhase(LINK_PHASE_WAIT_FOR_RESTRICTION);
            break;
        case LINK_PHASE_WAIT_FOR_RESTRICTION:
            if (ui_state == UI_WINDOW_READY)
                SetPhase(LINK_PHASE_ASK_TO_EXCHANGE);
            break;
        case LINK_PHASE_ASK_TO_EXCHANGE:
            SetUiWindowPromptChoices(&ui, gText_LinkCommunication_ActionQuestion,
                gText_LinkCommunication_Yes, gText_LinkCommunication_No, nullptr, nullptr, nullptr);
            ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
            SetPhase(LINK_PHASE_WAIT_FOR_CHOICE);
            break;
        case LINK_PHASE_WAIT_FOR_CHOICE:
            if (ui_state == UI_WINDOW_READY) {
                switch (ui.GetChoiceResult()) {
                case LINK_CHOICE_YES:
                    SetPhase(LINK_PHASE_START_TRANSFER);
                    break;
                case LINK_CHOICE_NO:
                    SetUiWindowText(&ui, gText_LinkCommunication_Declined);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    SetPhase(LINK_PHASE_WAIT_FOR_MESSAGE);
                    result = GAMECUBE_LINK_RESULT_CANCELED_OR_FAILED;
                    break;
                }
            }
            break;
        case LINK_PHASE_START_TRANSFER: {
            PrepareGameCubeLinkOutgoingData(data.Get());
            u32 local_code = GetGameCubeLinkLocalGameCode(data.Get());
            u32 remote_code = GetGameCubeLinkRemoteGameCode(data.Get());
            GameCubeLinkSaveIds * ids = GetGameCubeLinkSaveIds(data.Get());
            void const * outgoing = GetGameCubeLinkOutgoingPacket(data.Get());
            u32 outgoing_size = GetGameCubeLinkOutgoingSize(data.Get());
            void * incoming = GetGameCubeLinkIncomingPacket(data.Get());
            u32 incoming_size = GetGameCubeLinkIncomingSize(data.Get());
            Initialize(local_code, remote_code, ids, outgoing, outgoing_size, incoming, incoming_size);
            SetPhase(LINK_PHASE_WAIT_FOR_TRANSFER);
            break;
        }
        case LINK_PHASE_WAIT_FOR_TRANSFER:
            phase_changed = true;
            if (IsFinished()) {
                if (GetResult() == TRANSFER_SUCCESS) {
                    SetUiWindowText(&ui, gText_LinkCommunication_Complete);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    SetPhase(LINK_PHASE_WAIT_FOR_MESSAGE);
                    result = GAMECUBE_LINK_RESULT_SUCCESS;
                    save->link_record.SetPartnerSaveId(GetGameCubeLinkReceivedSaveId(data.Get()));
                    copy_n_ptrs(GetGameCubeLinkReceivedMilestones(data.Get()),
                        ARRAY_COUNT(save->link_record.received_milestones), save->link_record.received_milestones);
                    char farm_name[16];
                    DecodeGameCubeLinkReceivedFarmName(data.Get(), farm_name);
                    save->link_record.partner_farm_name = farm_name;
                    char player_name[16];
                    DecodeGameCubeLinkReceivedPlayerName(data.Get(), player_name);
                    save->link_record.partner_player_name = player_name;
                    char child_name[16];
                    DecodeGameCubeLinkReceivedChildName(data.Get(), child_name);
                    save->link_record.partner_child_name = child_name;
                } else {
                    SetPhase(LINK_PHASE_WAIT_FOR_ERROR);
                }
            }
            break;
        case LINK_PHASE_WAIT_FOR_ERROR:
            if (ui.GetState() == UI_WINDOW_READY) {
                switch (GetResult()) {
                case TRANSFER_RECORD_REJECTED:
                    SetUiWindowText(&ui, gText_LinkCommunication_QuitCommunication);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    SetPhase(LINK_PHASE_WAIT_FOR_MESSAGE);
                    result = GAMECUBE_LINK_RESULT_INCOMPATIBLE_SAVE_DATA;
                    break;
                case TRANSFER_CANCELED_BY_PARTNER:
                    SetUiWindowText(&ui, gText_LinkCommunication_QuitCommunication);
                    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    // fall through
                default:
                    SetPhase(LINK_PHASE_WAIT_FOR_MESSAGE);
                    result = GAMECUBE_LINK_RESULT_CANCELED_OR_FAILED;
                    break;
                }
            }
            break;
        case LINK_PHASE_WAIT_FOR_MESSAGE:
            if (ui_state == UI_WINDOW_READY) {
                ResetJoyBusLinkRegisters();
                finished = true;
                {
                    HardwareBlendObject & fade = *blend.object;
                    i16 step = BLEND_STEP_NORMAL;
                    fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
                }
                GetHardwareCommandList(&this->state)->Append(blend.object);
                SetPhase(LINK_PHASE_FADE_OUT);
            }
            break;
        case LINK_PHASE_FADE_OUT:
            break;
        }
        DispatchStateAction();
        bool queued = blend.IsQueued();
        if (finished && !queued)
            return;
    } while (true);
}

GameCubeLinkUiScene::GameCubeLinkUiScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new GameCubeLinkUiCore(image)), continuation(next)
{
}

GameCubeLinkUiScene::~GameCubeLinkUiScene()
{
}

i32 GameCubeLinkUiScene::GetResult()
{
    return core->result;
}

SceneTransitionOwner GameCubeLinkUiScene::Run()
{
    core->Run();
    return continuation;
}

extern "C" void MarkPhaseChanged__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->phase_changed = true;
}

extern "C" void SetPhase__18GameCubeLinkUiCoreUi(GameCubeLinkUiCore * core, u32 next)
{
    core->SetPhase(next);
}

// These are the direct ABI entries. The inline callback bodies also supply
// the compiler-generated entries that adjust the JoyBus base pointer.
extern "C" void ActRetry__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::ActRetry();
}

extern "C" u32 PollRetry__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    return core->GameCubeLinkUiCore::PollRetry();
}

extern "C" void EnterRetry__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterRetry();
}

extern "C" void ActPayload__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::ActPayload();
}

extern "C" void EnterPayload__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterPayload();
}

extern "C" u32 PollDecision__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    u8 pressed = ::GetHardwarePressedKeys(&core->state) & B_BUTTON;
    if (pressed != 0)
        return LINK_INPUT_CANCEL;
    return LINK_INPUT_NONE;
}

extern "C" void EnterDecision__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterDecision();
}

extern "C" void ActConfirmation__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::ActConfirmation();
}

extern "C" u32 PollConfirmation__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    u32 result = LINK_INPUT_NONE;
    switch (core->dialogue_phase) {
    case LINK_DIALOGUE_WAIT_FOR_MESSAGE:
        if (core->ui.GetState() == UI_WINDOW_READY) {
            core->dialogue_phase = LINK_DIALOGUE_WAIT_FOR_CHOICE;
            SetUiWindowPromptChoices(&core->ui, gText_LinkCommunication_ProceedQuestion,
                gText_LinkCommunication_Yes, gText_LinkCommunication_No,
                nullptr, nullptr, nullptr);
        }
        break;
    case LINK_DIALOGUE_WAIT_FOR_CHOICE:
        if (core->ui.GetState() == UI_WINDOW_READY) {
            switch (core->ui.GetChoiceResult()) {
            case LINK_CHOICE_YES: result = LINK_INPUT_YES; break;
            case LINK_CHOICE_NO: result = LINK_INPUT_NO; break;
            }
        }
        break;
    }
    return result;
}

extern "C" void EnterConfirmation__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterConfirmation();
}

extern "C" void EnterRecordCheck__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterRecordCheck();
}

extern "C" void EnterMetadata__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterMetadata();
}

extern "C" u32 PollConnect__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    u8 pressed = ::GetHardwarePressedKeys(&core->state) & B_BUTTON;
    if (pressed != 0)
        return LINK_INPUT_CANCEL;
    return LINK_INPUT_NONE;
}

extern "C" void EnterConnect__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    core->GameCubeLinkUiCore::EnterConnect();
}

extern "C" u32 GetPressedKeys__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    return core->GameCubeLinkUiCore::GetPressedKeys();
}

extern "C" u32 GetHeldKeys__18GameCubeLinkUiCore(GameCubeLinkUiCore * core)
{
    return core->GameCubeLinkUiCore::GetHeldKeys();
}

i32 GameCubeLinkUiCore::GetUiResult() const
{
    return result;
}

LinkWordProtocol::LinkWordProtocol()
    : current_state(&gLinkWordProtocolFinished), next_state(nullptr), finished(true)
{
}

LinkWordProtocol::~LinkWordProtocol()
{
}

void LinkWordProtocol::Initialize(u32 local_code, u32 remote_code, GameCubeLinkSaveIds * ids,
    void const * new_outgoing, u32 new_outgoing_size, void * new_incoming, u32 new_incoming_size)
{
    ConfigureGameCodes(local_code, remote_code);
    save_ids = ids;
    outgoing = new_outgoing;
    outgoing_size = new_outgoing_size;
    incoming = new_incoming;
    incoming_size = new_incoming_size;
    next_state = &gLinkWordProtocolConnect;
    finished = false;
}

void LinkWordProtocol::Update()
{
    UpdateTransport();
    if (next_state != nullptr) {
        current_state = next_state;
        next_state = nullptr;
        (this->*current_state->enter)();
        (this->*current_state->start)();
    }
    u32 input = (this->*current_state->poll)();
    (this->*current_state->update)(input);
}

void LinkWordProtocol::DispatchStateAction()
{
    (this->*current_state->action)();
}

bool LinkWordProtocol::IsFinished()
{
    return finished;
}

i32 LinkWordProtocol::GetResult()
{
    return result;
}

void LinkWordProtocol::StartConnect()
{
    StartTransport();
    BeginHandshake();
}

void LinkWordProtocol::UpdateConnect(u32 input)
{
    if (input == LINK_INPUT_CANCEL)
        CancelTransfer();
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkWordProtocolRetry;
        } else if (WasTransferCanceled()) {
            result = TRANSFER_CANCELED_OR_FAILED;
            next_state = &gLinkWordProtocolFinished;
        } else {
            next_state = &gLinkWordProtocolMetadata;
        }
    }
}

void LinkWordProtocol::StartMetadata()
{
    ExchangeWord(save_ids->local_save_id, 0);
}

void LinkWordProtocol::UpdateMetadata(u32 input)
{
    if (IsTransferComplete()) {
        if (HasTransferError())
            next_state = &gLinkWordProtocolRetry;
        else
            next_state = &gLinkWordProtocolRecordCheck;
    }
}

void LinkWordProtocol::StartRecordCheck()
{
    save_ids->received_partner_save_id = GetReceivedWord();
    if (AcceptLocalRecordCheck())
        ExchangeWord(0, 0);
    else
        ExchangeWord(1, 0);
}

void LinkWordProtocol::UpdateRecordCheck(u32 input)
{
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkWordProtocolRetry;
        } else if (DidPartnerAcceptRecord()) {
            if (NeedsPartnerChangeConfirmation()) {
                next_state = &gLinkWordProtocolConfirmation;
            } else {
                accepted = true;
                next_state = &gLinkWordProtocolDecision;
            }
        } else {
            result = TRANSFER_RECORD_REJECTED;
            next_state = &gLinkWordProtocolFinished;
        }
    }
}

void LinkWordProtocol::StartConfirmation()
{
}

void LinkWordProtocol::UpdateConfirmation(u32 input)
{
    switch (input) {
    case LINK_INPUT_YES:
        accepted = true;
        next_state = &gLinkWordProtocolDecision;
        break;
    case LINK_INPUT_NO:
        accepted = false;
        next_state = &gLinkWordProtocolDecision;
        break;
    }
}

void LinkWordProtocol::StartDecision()
{
    if (accepted)
        ExchangeWord(0, 1);
    else
        ExchangeWord(1, 1);
}

void LinkWordProtocol::UpdateDecision(u32 input)
{
    if (input == LINK_INPUT_CANCEL)
        CancelTransfer();
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkWordProtocolRetry;
        } else if (WasTransferCanceled()) {
            result = TRANSFER_CANCELED_OR_FAILED;
            next_state = &gLinkWordProtocolFinished;
        } else if (!accepted) {
            result = TRANSFER_CANCELED_OR_FAILED;
            next_state = &gLinkWordProtocolFinished;
        } else if (!DidPartnerAcceptTransfer()) {
            result = TRANSFER_CANCELED_BY_PARTNER;
            next_state = &gLinkWordProtocolFinished;
        } else {
            next_state = &gLinkWordProtocolPayload;
        }
    }
}

void LinkWordProtocol::StartPayload()
{
    ExchangeBuffers(outgoing, outgoing_size, incoming, incoming_size);
}

void LinkWordProtocol::UpdatePayload(u32 input)
{
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkWordProtocolRetry;
        } else {
            result = TRANSFER_SUCCESS;
            next_state = &gLinkWordProtocolFinished;
        }
    }
}

void LinkWordProtocol::StartFinished()
{
    finished = true;
    StopTransport();
}

void LinkWordProtocol::UpdateFinished(u32 input)
{
}

void LinkWordProtocol::StartRetry()
{
}

void LinkWordProtocol::UpdateRetry(u32 input)
{
    switch (input) {
    case LINK_INPUT_YES:
        next_state = &gLinkWordProtocolConnect;
        break;
    case LINK_INPUT_NO:
        result = TRANSFER_CANCELED_OR_FAILED;
        next_state = &gLinkWordProtocolFinished;
        break;
    }
}

LinkBlockProtocol::LinkBlockProtocol()
    : current_state(&gLinkBlockProtocolFinished), next_state(nullptr), finished(true)
{
}

LinkBlockProtocol::~LinkBlockProtocol()
{
}

void LinkBlockProtocol::Initialize(u32 local_code, u32 remote_code, GameCubeLinkSaveIds * ids,
    void const * new_outgoing, u32 new_outgoing_size, void * new_incoming, u32 new_incoming_size)
{
    ConfigureGameCodes(local_code, remote_code);
    save_ids = ids;
    outgoing = new_outgoing;
    outgoing_size = new_outgoing_size;
    incoming = new_incoming;
    incoming_size = new_incoming_size;
    next_state = &gLinkBlockProtocolConnect;
    finished = false;
}

void LinkBlockProtocol::Update()
{
    UpdateTransport();
    if (next_state != nullptr) {
        current_state = next_state;
        next_state = nullptr;
        (this->*current_state->enter)();
        (this->*current_state->start)();
    }
    u32 input = (this->*current_state->poll)();
    (this->*current_state->update)(input);
}

void LinkBlockProtocol::DispatchStateAction()
{
    (this->*current_state->action)();
}

bool LinkBlockProtocol::IsFinished()
{
    return finished;
}

i32 LinkBlockProtocol::GetResult()
{
    return result;
}

void LinkBlockProtocol::StartConnect()
{
    StartTransport();
    BeginHandshake();
}

void LinkBlockProtocol::UpdateConnect(u32 input)
{
    if (input == LINK_INPUT_CANCEL)
        CancelTransfer();
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkBlockProtocolRetry;
        } else if (WasTransferCanceled()) {
            result = TRANSFER_CANCELED_OR_FAILED;
            next_state = &gLinkBlockProtocolFinished;
        } else {
            next_state = &gLinkBlockProtocolMetadata;
        }
    }
}

void LinkBlockProtocol::StartMetadata()
{
    ExchangeBuffers(save_ids, sizeof(received_record), received_record, sizeof(received_record));
}

void LinkBlockProtocol::UpdateMetadata(u32 input)
{
    if (IsTransferComplete()) {
        if (HasTransferError())
            next_state = &gLinkBlockProtocolRetry;
        else
            next_state = &gLinkBlockProtocolRecordCheck;
    }
}

void LinkBlockProtocol::StartRecordCheck()
{
    save_ids->received_partner_save_id = received_record[0];
    if (AcceptLocalRecordCheck())
        ExchangeWord(0, 0);
    else
        ExchangeWord(1, 0);
}

void LinkBlockProtocol::UpdateRecordCheck(u32 input)
{
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkBlockProtocolRetry;
        } else if (DidPartnerAcceptRecord()) {
            if (NeedsPartnerChangeConfirmation()) {
                next_state = &gLinkBlockProtocolConfirmation;
            } else {
                accepted = true;
                next_state = &gLinkBlockProtocolDecision;
            }
        } else {
            result = TRANSFER_RECORD_REJECTED;
            next_state = &gLinkBlockProtocolFinished;
        }
    }
}

void LinkBlockProtocol::StartConfirmation()
{
}

void LinkBlockProtocol::UpdateConfirmation(u32 input)
{
    switch (input) {
    case LINK_INPUT_YES:
        accepted = true;
        next_state = &gLinkBlockProtocolDecision;
        break;
    case LINK_INPUT_NO:
        accepted = false;
        next_state = &gLinkBlockProtocolDecision;
        break;
    }
}

void LinkBlockProtocol::StartDecision()
{
    if (accepted)
        ExchangeWord(0, 1);
    else
        ExchangeWord(1, 1);
}

void LinkBlockProtocol::UpdateDecision(u32 input)
{
    if (input == LINK_INPUT_CANCEL)
        CancelTransfer();
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkBlockProtocolRetry;
        } else if (WasTransferCanceled()) {
            result = TRANSFER_CANCELED_OR_FAILED;
            next_state = &gLinkBlockProtocolFinished;
        } else if (!accepted) {
            result = TRANSFER_CANCELED_OR_FAILED;
            next_state = &gLinkBlockProtocolFinished;
        } else if (!DidPartnerAcceptTransfer()) {
            result = TRANSFER_CANCELED_BY_PARTNER;
            next_state = &gLinkBlockProtocolFinished;
        } else {
            next_state = &gLinkBlockProtocolPayload;
        }
    }
}

void LinkBlockProtocol::StartPayload()
{
    ExchangeBuffers(outgoing, outgoing_size, incoming, incoming_size);
}

void LinkBlockProtocol::UpdatePayload(u32 input)
{
    if (IsTransferComplete()) {
        if (HasTransferError()) {
            next_state = &gLinkBlockProtocolRetry;
        } else {
            result = TRANSFER_SUCCESS;
            next_state = &gLinkBlockProtocolFinished;
        }
    }
}

void LinkBlockProtocol::StartFinished()
{
    finished = true;
    StopTransport();
}

void LinkBlockProtocol::UpdateFinished(u32 input)
{
}

void LinkBlockProtocol::StartRetry()
{
}

void LinkBlockProtocol::UpdateRetry(u32 input)
{
    switch (input) {
    case LINK_INPUT_YES:
        next_state = &gLinkBlockProtocolConnect;
        break;
    case LINK_INPUT_NO:
        result = TRANSFER_CANCELED_OR_FAILED;
        next_state = &gLinkBlockProtocolFinished;
        break;
    }
}

void LinkBlockProtocol::ActRetry()
{
}

u32 LinkBlockProtocol::PollRetry()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterRetry()
{
}

void LinkBlockProtocol::ActFinished()
{
}

u32 LinkBlockProtocol::PollFinished()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterFinished()
{
}

void LinkBlockProtocol::ActPayload()
{
}

u32 LinkBlockProtocol::PollPayload()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterPayload()
{
}

void LinkBlockProtocol::ActDecision()
{
}

u32 LinkBlockProtocol::PollDecision()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterDecision()
{
}

void LinkBlockProtocol::ActConfirmation()
{
}

u32 LinkBlockProtocol::PollConfirmation()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterConfirmation()
{
}

void LinkBlockProtocol::ActRecordCheck()
{
}

u32 LinkBlockProtocol::PollRecordCheck()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterRecordCheck()
{
}

void LinkBlockProtocol::ActMetadata()
{
}

u32 LinkBlockProtocol::PollMetadata()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterMetadata()
{
}

void LinkBlockProtocol::ActConnect()
{
}

u32 LinkBlockProtocol::PollConnect()
{
    return LINK_INPUT_NONE;
}

void LinkBlockProtocol::EnterConnect()
{
}

u32 LinkBlockProtocol::GetReceivedSaveId()
{
    return save_ids->received_partner_save_id;
}

void LinkWordProtocol::ActRetry()
{
}

u32 LinkWordProtocol::PollRetry()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterRetry()
{
}

void LinkWordProtocol::ActFinished()
{
}

u32 LinkWordProtocol::PollFinished()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterFinished()
{
}

void LinkWordProtocol::ActPayload()
{
}

u32 LinkWordProtocol::PollPayload()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterPayload()
{
}

void LinkWordProtocol::ActDecision()
{
}

u32 LinkWordProtocol::PollDecision()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterDecision()
{
}

void LinkWordProtocol::ActConfirmation()
{
}

u32 LinkWordProtocol::PollConfirmation()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterConfirmation()
{
}

void LinkWordProtocol::ActRecordCheck()
{
}

u32 LinkWordProtocol::PollRecordCheck()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterRecordCheck()
{
}

void LinkWordProtocol::ActMetadata()
{
}

u32 LinkWordProtocol::PollMetadata()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterMetadata()
{
}

void LinkWordProtocol::ActConnect()
{
}

u32 LinkWordProtocol::PollConnect()
{
    return LINK_INPUT_NONE;
}

void LinkWordProtocol::EnterConnect()
{
}

u32 LinkWordProtocol::GetReceivedSaveId()
{
    return save_ids->received_partner_save_id;
}

// Preserve the physical order of this read-only ROM block: regional dialog,
// state descriptors, character codes, protocol identifiers, then runtime strings.
#include FOMT_TEXT_INCLUDE(scene_gamecube_link.cc)

extern "C" {

LinkWordProtocolState const gLinkWordProtocolConnect = {
    &LinkWordProtocol::StartConnect,
    &LinkWordProtocol::UpdateConnect,
    &LinkWordProtocol::EnterConnect,
    &LinkWordProtocol::PollConnect,
    &LinkWordProtocol::ActConnect,
};

LinkWordProtocolState const gLinkWordProtocolMetadata = {
    &LinkWordProtocol::StartMetadata,
    &LinkWordProtocol::UpdateMetadata,
    &LinkWordProtocol::EnterMetadata,
    &LinkWordProtocol::PollMetadata,
    &LinkWordProtocol::ActMetadata,
};

LinkWordProtocolState const gLinkWordProtocolRecordCheck = {
    &LinkWordProtocol::StartRecordCheck,
    &LinkWordProtocol::UpdateRecordCheck,
    &LinkWordProtocol::EnterRecordCheck,
    &LinkWordProtocol::PollRecordCheck,
    &LinkWordProtocol::ActRecordCheck,
};

LinkWordProtocolState const gLinkWordProtocolConfirmation = {
    &LinkWordProtocol::StartConfirmation,
    &LinkWordProtocol::UpdateConfirmation,
    &LinkWordProtocol::EnterConfirmation,
    &LinkWordProtocol::PollConfirmation,
    &LinkWordProtocol::ActConfirmation,
};

LinkWordProtocolState const gLinkWordProtocolDecision = {
    &LinkWordProtocol::StartDecision,
    &LinkWordProtocol::UpdateDecision,
    &LinkWordProtocol::EnterDecision,
    &LinkWordProtocol::PollDecision,
    &LinkWordProtocol::ActDecision,
};

LinkWordProtocolState const gLinkWordProtocolPayload = {
    &LinkWordProtocol::StartPayload,
    &LinkWordProtocol::UpdatePayload,
    &LinkWordProtocol::EnterPayload,
    &LinkWordProtocol::PollPayload,
    &LinkWordProtocol::ActPayload,
};

LinkWordProtocolState const gLinkWordProtocolFinished = {
    &LinkWordProtocol::StartFinished,
    &LinkWordProtocol::UpdateFinished,
    &LinkWordProtocol::EnterFinished,
    &LinkWordProtocol::PollFinished,
    &LinkWordProtocol::ActFinished,
};

LinkWordProtocolState const gLinkWordProtocolRetry = {
    &LinkWordProtocol::StartRetry,
    &LinkWordProtocol::UpdateRetry,
    &LinkWordProtocol::EnterRetry,
    &LinkWordProtocol::PollRetry,
    &LinkWordProtocol::ActRetry,
};

LinkBlockProtocolState const gLinkBlockProtocolConnect = {
    &LinkBlockProtocol::StartConnect,
    &LinkBlockProtocol::UpdateConnect,
    &LinkBlockProtocol::EnterConnect,
    &LinkBlockProtocol::PollConnect,
    &LinkBlockProtocol::ActConnect,
};

LinkBlockProtocolState const gLinkBlockProtocolMetadata = {
    &LinkBlockProtocol::StartMetadata,
    &LinkBlockProtocol::UpdateMetadata,
    &LinkBlockProtocol::EnterMetadata,
    &LinkBlockProtocol::PollMetadata,
    &LinkBlockProtocol::ActMetadata,
};

LinkBlockProtocolState const gLinkBlockProtocolRecordCheck = {
    &LinkBlockProtocol::StartRecordCheck,
    &LinkBlockProtocol::UpdateRecordCheck,
    &LinkBlockProtocol::EnterRecordCheck,
    &LinkBlockProtocol::PollRecordCheck,
    &LinkBlockProtocol::ActRecordCheck,
};

LinkBlockProtocolState const gLinkBlockProtocolConfirmation = {
    &LinkBlockProtocol::StartConfirmation,
    &LinkBlockProtocol::UpdateConfirmation,
    &LinkBlockProtocol::EnterConfirmation,
    &LinkBlockProtocol::PollConfirmation,
    &LinkBlockProtocol::ActConfirmation,
};

LinkBlockProtocolState const gLinkBlockProtocolDecision = {
    &LinkBlockProtocol::StartDecision,
    &LinkBlockProtocol::UpdateDecision,
    &LinkBlockProtocol::EnterDecision,
    &LinkBlockProtocol::PollDecision,
    &LinkBlockProtocol::ActDecision,
};

LinkBlockProtocolState const gLinkBlockProtocolPayload = {
    &LinkBlockProtocol::StartPayload,
    &LinkBlockProtocol::UpdatePayload,
    &LinkBlockProtocol::EnterPayload,
    &LinkBlockProtocol::PollPayload,
    &LinkBlockProtocol::ActPayload,
};

LinkBlockProtocolState const gLinkBlockProtocolFinished = {
    &LinkBlockProtocol::StartFinished,
    &LinkBlockProtocol::UpdateFinished,
    &LinkBlockProtocol::EnterFinished,
    &LinkBlockProtocol::PollFinished,
    &LinkBlockProtocol::ActFinished,
};

LinkBlockProtocolState const gLinkBlockProtocolRetry = {
    &LinkBlockProtocol::StartRetry,
    &LinkBlockProtocol::UpdateRetry,
    &LinkBlockProtocol::EnterRetry,
    &LinkBlockProtocol::PollRetry,
    &LinkBlockProtocol::ActRetry,
};

}
