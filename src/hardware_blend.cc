#include "hardware_blend.hh"
#include "gbaio.h"

#include <new>

HardwareBlendController::HardwareBlendController(HardwareDisplayState * display)
    : state(new HardwareBlendState(display))
{
}

HardwareBlendController::~HardwareBlendController()
{
    delete state;
}

HardwareDisplayState * HardwareBlendController::SetDisplay(HardwareDisplayState * display)
{
    struct HardwareDisplayState * previous = this->state->display;
    this->state->display = display;
    return previous;
}

void BeginHardwareBlend(HardwareBlendController * controller, i16 step, u32 mode, u32 mosaic)
{
    struct HardwareBlendState * state = controller->state;
    i32 magnitude = step < 0 ? -step : step;
    i16 signed_step = -magnitude;
    u8 enabled = mosaic != 0;
    state->step = signed_step;
    state->mode = mode;
    state->mosaic_enabled = enabled;
    state->progress = 0xffff;
}

void EndHardwareBlend(HardwareBlendController * controller, i16 step, u32 mode, u32 mosaic)
{
    struct HardwareBlendState * state = controller->state;
    i32 magnitude = step < 0 ? -step : step;
    u8 enabled = mosaic != 0;
    state->step = magnitude;
    state->mode = mode;
    state->mosaic_enabled = enabled;
    state->progress = 0;
}

i16 HardwareBlendController::SetStep(i16 step)
{
    i16 previous = this->state->step;
    this->state->step = step;
    return previous;
}

template<u32 Maximum>
inline u32 ScaleHardwareBlendProgress(u32 progress)
{
    if (progress >= 0xFFFF)
        return Maximum;
    if (progress == 0)
        return 0;
    return ((progress * (Maximum - 1)) >> 16) + 1;
}

bool HardwareBlendController::Update()
{
    HardwareBlendState * state = this->state;
    i32 step = state->step;
    if (step != 0)
    {
        u16 progress = state->progress;
        if (state->mode != BLEND_MODE_NONE)
        {
            u32 effect = 0;
            if (state->mode != BLEND_MODE_LIGHTEN)
            {
                if (state->mode == BLEND_MODE_DARKEN)
                    effect = BLDCNT_EFFECT_DARKEN;
            }
            else
                effect = BLDCNT_EFFECT_LIGHTEN;

            HardwareDisplayState * display = state->display;
            volatile u16 * control;
            if (display != 0)
            {
                u16 & shadow_control = display->registers.blend.control;
                control = &shadow_control;
            }
            else
                control = &REG_BLDCNT;
            *control = (*control & ~BLDCNT_EFFECT_MASK) | effect;

            volatile u16 * brightness;
            if (display != 0)
            {
                u16 & shadow_brightness = display->registers.blend_brightness;
                brightness = &shadow_brightness;
            }
            else
                brightness = &REG_BLDY;
            *brightness = ScaleHardwareBlendProgress<16>(progress);
        }

        if (state->mosaic_enabled)
        {
            u32 size = ScaleHardwareBlendProgress<15>(progress);
            size |= size << 4;
            size |= size << 8;
            volatile u16 * mosaic;
            if (state->display != 0)
            {
                u16 & shadow_mosaic = state->display->registers.mosaic;
                mosaic = &shadow_mosaic;
            }
            else
                mosaic = &REG_MOSAIC;
            *mosaic = size;
        }

        if ((step >= 0 && progress == 0xFFFF) || (step < 0 && progress == 0))
        {
            state->step = 0;
            return false;
        }
        i32 next = progress + step;
        if (next < 0)
            next = 0;
        else if (next > 0xFFFF)
            next = 0xFFFF;
        state->progress = next;
        return true;
    }
    return false;
}

i16 HardwareBlendController::GetStep() const
{
    return this->state->step;
}

bool HardwareBlendObject::Run()
{
    return blend.Update();
}

HardwareBlendObject::~HardwareBlendObject()
{
}

u32 HardwareBlendObject::IsActive() const
{
    return blend.GetStep() != 0;
}

i16 HardwareBlendObject::GetStep() const
{
    return blend.GetStep();
}

i16 HardwareBlendObject::SetStep(i16 step)
{
    return blend.SetStep(step);
}

void HardwareBlendObject::End(i16 step, u32 mode, u32 mosaic)
{
    EndHardwareBlend(&blend, step, mode, mosaic);
}
