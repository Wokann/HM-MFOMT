#ifndef HARDWARE_MANAGER_LIFETIMES_HH
#define HARDWARE_MANAGER_LIFETIMES_HH

#include "hardware_manager.hh"

#pragma interface "hardware_manager_lifetimes.hh"

inline HardwareManagerCommandGroup::~HardwareManagerCommandGroup() {}

inline HardwareManagerBindingRestore::~HardwareManagerBindingRestore()
{
    gCurrentHardwareVBlankBinding = previous;
}

#pragma interface "hardware_vblank_registration.cc"

inline HardwareManagerPreviousBinding::~HardwareManagerPreviousBinding()
{
}

#endif // HARDWARE_MANAGER_LIFETIMES_HH
