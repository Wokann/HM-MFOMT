#ifndef SCENE_SPRITE_INDEXED_HH
#define SCENE_SPRITE_INDEXED_HH

#include "scene_sprite.hh"

#pragma interface "scene_sprite_indexed.hh"

struct GameSceneIndexedSprite : GameSceneSpriteBase {
    GameSceneIndexedSprite(IndexedResourceProvider * resource, u32 index,
        GameObjectBase * world, u32 size_shift, i32 const * palette_kinds,
        u32 palette_count, bool refresh_palettes);
    GameSceneIndexedSprite(IndexedResourceProvider * resource, u32 index,
        GameObjectBase * world, u32 size_shift, i32 palette_kind, bool refresh_palettes);

    IndexedResourceHandle handle;
    u8 tiles_pending_upload;
    u8 upload_palettes_each_group;
    u8 palette_uploaded;
    u8 first_frame_pending;

    inline void SetResource(IndexedResourceProvider * resource, u32 index);
    inline void SetAnimation(u32 index);
    inline IndexedResourceUpdateResult UpdateAnimation();
    inline void Draw(GameSceneSpriteDrawContext const & context, i32 x, i32 y,
        u32 priorities, u32 sort_key);
};


// These accessors belong to the ordinary sprite interface. They remain
// available for inlining; the native ROM has no separate accessor entries.
#pragma interface "scene_sprite.hh"

inline void GameSceneIndexedSprite::SetResource(IndexedResourceProvider * resource, u32 index)
{
    InitializeIndexedResourceHandle(&handle, resource, index);
    tiles_pending_upload = 1;
    palette_uploaded = 0;
    first_frame_pending = 1;
}

inline void GameSceneIndexedSprite::SetAnimation(u32 index)
{
    ResolveIndexedResourceHandle(&handle, index);
    tiles_pending_upload = 1;
    palette_uploaded = 0;
    first_frame_pending = 1;
}

inline IndexedResourceUpdateResult GameSceneIndexedSprite::UpdateAnimation()
{
    if (first_frame_pending == 0) {
        IndexedResourceUpdateResult result = UpdateIndexedResourceHandle(&handle);
        if (result.flags.group_changed)
            tiles_pending_upload = 1;
        return result;
    }
    first_frame_pending = 0;
    IndexedResourceUpdateResult initial;
    initial.value = INDEXED_RESOURCE_GROUP_CHANGED;
    return initial;
}

inline void GameSceneIndexedSprite::Draw(GameSceneSpriteDrawContext const & context,
    i32 x, i32 y, u32 priorities, u32 sort_key)
{
    IndexedResourceGroupResult const & group = handle.GetGroupData();
    u32 submitted = SubmitGameSceneSprite(this, context.buffer, x, y,
        priorities, sort_key, group.sprites, world);
    if (submitted != 0 && tiles_pending_upload) {
        QueueTileUpload(*context.queue, group.tiles);
        if (upload_palettes_each_group)
            UploadPalettes(group.palettes, 1);
        else if (!palette_uploaded) {
            UploadPalettes(group.palettes, 1);
            palette_uploaded = 1;
        }
        tiles_pending_upload = 0;
    }
}



#endif // SCENE_SPRITE_INDEXED_HH
