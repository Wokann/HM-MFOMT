#ifndef NPC_SCHEDULE_DOCTOR_HH
#define NPC_SCHEDULE_DOCTOR_HH

#include "npc_schedule.hh"

extern "C" u32 SelectDoctorSchedule(GameStateSaveImage const * context);

struct DoctorScheduleData
{
#include "generated/npcs/doctor.hh"
};

extern "C" DoctorScheduleData const gDoctorScheduleData;

#endif // NPC_SCHEDULE_DOCTOR_HH
