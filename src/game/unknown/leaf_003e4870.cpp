/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a91c8.h"

/* derived name: the constructor (tlg_game_object016a91c8.h): its base
 * Object016b9108 is built from the name passed on, the Names start empty;
 * then the body sets every field again in the class's order: the fifteen
 * Names emptied, DeadMinSpeed and HitRange set between them (0x3e4692,
 * 0x3e4699). The first six are known to be empty and leave nothing; the
 * nine from RangeAction[3] are tested (0x3e469e to 0x3e4860). */
Object016a91c8::Object016a91c8(const Name &name) : Object016b9108(name)
{
    Sender.release();
    EquipSoldierSender.release();
    DeadMinSpeed = 3.40282347e+38f;
    HitRange = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    ForceSamplingAssetName.release();
    for (int i = 0; i < 4; ++i)
        RangeAction[i].release();
    for (int i = 0; i < 4; ++i)
        RangeActionL[i].release();
    for (int i = 0; i < 4; ++i)
        RangeActionHardType[i].release();
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names). FUN_003e4bf0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a91c8::~Object016a91c8() {}
