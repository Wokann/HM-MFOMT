#include "entity.hh"

AEntity::AEntity(GameObjectBase * game_object, Location const & location)
    : game_object(game_object), location_map(location.map), normal_update_suspended(false), x_q16(location.x << 16), y_q16(location.y << 16)
{
}

void AEntity::RefreshVisualController()
{
    visual_controller = nullptr;

    if (game_object->GetCurrentMapId() != location_map)
        return;

    visual_controller = CreateVisualController();
}

void AEntity::ReleaseVisualController()
{
    visual_controller = nullptr;
}

void AEntity::Draw(EntityDrawContext const & context)
{
    if (visual_controller.Get() != nullptr)
        visual_controller->Draw(context);
}

void AEntity::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (visual_controller.Get() != nullptr)
        visual_controller->Update();
}

void AEntity::SetLocation(u32 map, i32 x, i32 y)
{
    SetMap(map);
    x_q16 = x << 16;
    y_q16 = y << 16;
}

Location AEntity::GetLocation() const
{
    return Location(location_map, x_q16 >> 16, y_q16 >> 16);
}

Box AEntity::GetBox() const
{
    return Box(x_q16 >> 16, y_q16 >> 16);
}

void AEntity::SetMap(u32 map)
{
    if (location_map != map)
    {
        location_map = map;
        RefreshVisualController();
    }
}

void AEntity::Update(EntityUpdateContext const & context)
{
    if (visual_controller.Get() != nullptr)
        visual_controller->Update();
}

bool AEntity::IsNormalUpdateSuspended() const
{
    return normal_update_suspended;
}

void AEntity::ResumeNormalUpdates()
{
    normal_update_suspended = false;
}

void AEntity::SuspendNormalUpdates()
{
    normal_update_suspended = true;
}
