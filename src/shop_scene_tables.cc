#pragma implementation "scene_gift_wrapping.hh"
#pragma implementation "scene_blacksmith_upgrade.hh"
#pragma implementation "scene_tool_chest.hh"
#pragma implementation "scene_shelf.hh"
#pragma implementation "scene_rucksack.hh"
#pragma implementation "scene_refrigerator.hh"
#pragma implementation "scene_yodel_ranch_shop.hh"
#pragma implementation "scene_carpenter_shop.hh"
#pragma implementation "scene_blacksmith_shop.hh"
#pragma implementation "scene_beach_cafe_shop.hh"
#pragma implementation "scene_special_merchant_shop.hh"
#pragma implementation "scene_winery_shop.hh"
#pragma implementation "scene_won_shop.hh"
#pragma implementation "scene_inn_shop.hh"
#pragma implementation "scene_clinic_shop.hh"
#pragma implementation "scene_supermarket.hh"
#pragma implementation "scene_poultry_farm_shop.hh"

// agbcp emits these class tables in reverse declaration order. Keep the
// native shop/storage table run together, separate from the later text data.
// The result transition's factory and implicit destructor share this owner.
#include "scene_gift_wrapping.hh"
#include "scene_blacksmith_upgrade.hh"
#include "scene_tool_chest.hh"
#include "scene_shelf.hh"
#include "scene_rucksack.hh"
#include "scene_refrigerator.hh"
#include "scene_yodel_ranch_shop.hh"
#include "scene_carpenter_shop.hh"
#include "scene_blacksmith_shop.hh"
#include "scene_beach_cafe_shop.hh"
#include "scene_special_merchant_shop.hh"
#include "scene_winery_shop.hh"
#include "scene_won_shop.hh"
#include "scene_inn_shop.hh"
#include "scene_clinic_shop.hh"
#include "scene_supermarket.hh"
#include "scene_poultry_farm_shop.hh"

SceneOwner BlacksmithShopResultTransition::CreateScene()
{
    SceneTransition * next = continuation.release();
    return SceneOwner(new BlacksmithShopResultScene(SceneTransitionOwner(next), save, has_purchased));
}
