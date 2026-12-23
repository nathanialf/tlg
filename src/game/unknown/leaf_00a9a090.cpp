/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2c50.h"

/* FUN_00a9a090: the locator takes the parent's settings, field by field in
 * their order (each Name by its assignment, the vectors by aligned 16-byte
 * moves) */
void FUN_00a9a090(Object016b2c50 *locator, Object016b2c50 *parent) /* derived name */
{
    locator->aiType = parent->aiType;
    locator->locatorName = parent->locatorName;
    locator->attributes = parent->attributes;
    locator->subAttributes = parent->subAttributes;
    locator->subAttributesStr = parent->subAttributesStr;
    locator->offsetPos = parent->offsetPos;
    locator->offsetRot = parent->offsetRot;
    locator->angle = parent->angle;
    locator->priority = parent->priority;
    locator->parentBoneAssetName = parent->parentBoneAssetName;
    locator->parentBoneIndex = parent->parentBoneIndex;
    locator->systemAttributes = parent->systemAttributes;
}
