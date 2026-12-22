#include "prelude.h"

#pragma implementation "ui_vcount.hh"
#include "ui_vcount.hh"
#include "shop_common.hh"
#include "gbaio.h"

extern "C" {
ShopScreenCore * const * gUiVCountContext;
}

extern "C" void HandleUiVCountInterrupt()
{
    UpdateUiVCount(*gUiVCountContext);
}

UiVCountBinding::UiVCountBinding(ShopScreenCore * const & input)
    : value(input), guard(INTR_FLAG_VCOUNT), context(value),
      previous_handler(ExchangeInterruptHandler(IRQ_INDEX_VCOUNT, HandleUiVCountInterrupt))
{
    AcknowledgeAndEnableInterrupts(INTR_FLAG_VCOUNT);
}

UiVCountBinding::~UiVCountBinding()
{
    DisableInterrupts(INTR_FLAG_VCOUNT);
    ExchangeInterruptHandler(IRQ_INDEX_VCOUNT, previous_handler);
}
