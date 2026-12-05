/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2560.h"

/* derived name: the constructor (0xa83f20): its base Object016aed28 is built
 * from the name passed on (FUN_0083dcb0), the Name at +0x580 starts empty;
 * then the base's Names at +0x544 and +0x548 are set to the volume's enter
 * and leave events, interned as references (`mov ecx, 1`), and slot 48 is
 * called through the vtable as a tail call */
Object016b2560::Object016b2560(const Name &name) : Object016aed28(name)
{
    name544 = Name("Ai2.AttrVolume.OnEnter", true);
    name548 = Name("Ai2.AttrVolume.OnLeave", true);
    slot48();
}

/* derived name: the complete destructor (the class in tlg_game_object016b2560.h) */
Object016b2560::~Object016b2560() {}

/* derived name: slot 48, FUN_00a840a0 (its pointer at 0x16b26f0): empty */
void Object016b2560::slot48() {}
