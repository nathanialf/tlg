/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"

/* _ZN14Object016ae088D1Ev, the complete destructor (tlg_game_object016ae088.h):
 * FUN_007ec5a0 gives the pool up and empties the list, then the members'
 * destructors run, last first, and the base's. FUN_007ec6e0, slot 1, is
 * the deleting one. */
// NONMATCHING: written to the depth the deleting destructor needs (4267 bytes in the base): every
// member with a teardown declared in order; not compared
Object016ae088::~Object016ae088()
{
    FUN_007ec5a0(this);
}

/* FUN_007eab50: the constructor: the base's (colour 0xffe0c0a0, group 9,
 * id 0x9a), the members empty; then the two skins' models and skeletons and
 * the three characters' names, the characters' stands put into the locked
 * table, and the pool made with its bit 1 cleared when it was made
 * (0x7eb4af). The class's initialise step is another function, FUN_007ec700,
 * which the game's start calls (0x1ddcfa). */
// NONMATCHING: 476/522, 2455 B equal: &table570 and &pool2e98 are values of
// the entry block, shared with the members' constructors (EarlyCSE); the base
// forms each where the calls first use it (0x7eb34e, 0x7eb4a1)
Object016ae088::Object016ae088(const Name &name)
    : Object016c81c0(name, 0xffe0c0a0, 9, 0x9a), name98("PhysicsRelation", false),
      defValue("default", false), playingCharaNum(0), playable(1), forcePlayable(0), unknown2e78(0),
      unknown2e7c(0), unknown2e80(0), cmdToScript(0), setupByScript(0), isBoyAnimePlaying(0),
      flags(0), dbgFlags(0)
{
    Arico_MshName = Name("game/objects/chara/skin/condorA/condorE_model");
    Arico_SklName = Name("game/objects/chara/skin/condorA/condorE_skeleton");
    Soldier_MshName = Name("game/objects/chara/skin/soldierA/soldierA_model");
    Soldier_SklName = Name("game/objects/chara/skin/soldierA/soldierA_skeleton");
    name2e38 = Name("Player");
    name2e3c = Name("Condor");
    name2e40 = Name("Arico");
    table570.add(name2e38.string(), Name("B_stand"));
    table570.add(name2e3c.string(), Name("c_stand"));
    table570.add(name2e40.string(), Name("c_stand"));
    if (pool2e98.make(0, 0))
        pool2e98.get()->flags &= ~2;
}
