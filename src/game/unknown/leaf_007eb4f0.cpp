/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"

/* _ZN14Object016ae088D1Ev, the complete destructor (tlg_game_object016ae088.h):
 * FUN_007ec5a0 gives the pool up and empties the list, then the members'
 * destructors run, last first, and the base's. FUN_007ec6e0, slot 1, is
 * the deleting one. */
// NONMATCHING: written to the depth the deleting destructor needs (4267 bytes in the base): every
// member with a teardown declared in order; the locked table's entry name copied and dropped
// before the pool's lock (0x7ebec8 to 0x7ebf08) is not written; not compared
Object016ae088::~Object016ae088()
{
    FUN_007ec5a0(this);
}

/* derived names: an entry put into the locked table under a name, with a
 * path (FUN_007f3430, 0x6b2 bytes, not written) */
void FUN_007f3430(Table016ae088 *table, const char *path, const Name &name);

/* FUN_007eab50: the constructor: the base's (colour 0xffe0c0a0, group 9,
 * id 0x9a), the members empty, the two skins' models and skeletons and the
 * three characters' names set, then the three characters' stands put into
 * the locked table, and the pool made with its bit 1 cleared when it was
 * made (0x7eb4af) */
// NONMATCHING: 405/522, 2443 bytes for 2455, in a mini with leaf_0139e0d0.cpp (round 1788B); the
// first 382 instructions are the base's (the members' clears, the seven names). Left: each stand's
// name made for FUN_007f3430 is kept in r15 across the call and released from the register in the
// base (`mov [rbp-0x38], r15d` at 0x7eb386, `test r15d, r15d` after the call), where here it is
// read again from its slot (`mov eax, [rbp-0x38]`): the base's unit knows FUN_007f3430 leaves the
// name alone, so its body is in this file (0x7f3430, 0x6b2 bytes, not written); the registers of
// the three calls and the places of `lea r14, [rbx+0x570]` and `add rbx, 0x2e98` follow.
// FORM TO REVIEW: the pool made through the cast to the shared reference (leaf_00500940.cpp's
// form; PoolRef01343090::make returns nothing, the base tests FUN_002054d0's result).
Object016ae088::Object016ae088(const Name &name)
    : Object016c81c0(name, 0xffe0c0a0, 9, 0x9a), name98("PhysicsRelation", false),
      name9c("default", false), unknown568(0), unknown2e00(1), unknown2e04(0), unknown2e78()
{
    name2e0c = Name("game/objects/chara/skin/condorA/condorE_model");
    name2e24 = Name("game/objects/chara/skin/condorA/condorE_skeleton");
    name2e10 = Name("game/objects/chara/skin/soldierA/soldierA_model");
    name2e28 = Name("game/objects/chara/skin/soldierA/soldierA_skeleton");
    name2e38 = Name("Player");
    name2e3c = Name("Condor");
    name2e40 = Name("Arico");
    FUN_007f3430(&table570, name2e38.string(), Name("B_stand"));
    FUN_007f3430(&table570, name2e3c.string(), Name("c_stand"));
    FUN_007f3430(&table570, name2e40.string(), Name("c_stand"));
    if (FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool2e98), 0, 0))
        pool2e98.get()->flags &= ~2;
}
