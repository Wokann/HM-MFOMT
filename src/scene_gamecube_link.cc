#include "scene_gamecube_link.hh"

extern char const gGameCubeLinkBadAlloc[] = "bad_alloc";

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
