/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af2d8.h"

/* 0x87fe50: the base made, the members made in order (the groups, records
 * and elements each emptied as they are made), then slot 7 called */
// NONMATCHING: the groups' reset (+0xa0, +0xc8): the base keeps clear(0) a call (FUN_01372960)
// where the unit stage here inlines it into Group00880310::reset (cost 195, threshold 225), which
// then leaves the group's constructor too costly (495) to inline. The entry's destructor (235) is
// deferred out of clear by the inliner's secondary cost, since clear has one call site in this unit
// (Inliner.cpp shouldInline: total 195 < 235); in the base's unit it is inlined, so clear had more
// sites there (FUN_00885840 and FUN_00886300 call it with a count): the unit wants them. With
// reset out of line the rest up to the tail is the base's; the tail's byte stores merge in pairs
// (+0x220/+0x221, +0x228/+0x229) where the base stores each byte.
Object016af2d8::Object016af2d8(const Name &name)
    : Object016c81c0(name, 0xffffffff, 0, 0), forceDisableTriDock(0), unknown9c(0), unknown208(0),
      unknown20c(0), unknown210(-1), unknown214(false), unknown218(0), unknown21c(0),
      unknown220(true), unknown221(false), unknown222(false), unknown224(0),
      colorSprayDebugColor{0, 0, 0, 0xff, 1.0f}, unknown230(false), firstPowerOnGame(1),
      guideProgressNumber(0), unknown248(0)
{
    slot7();
}
