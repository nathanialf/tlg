/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2388.h"

/* derived name: the constructor (FUN_00a773b0, C1; called by the creator
 * FUN_00a73ff0): the base built from the name, the vptr, the names empty,
 * the arrays empty (each lock word stored apart); then the body: the four
 * rows and nine ints from +0x30 cleared (one memset of the stores), the three names released (each reloaded: the
 * arrays' lock words are atomic stores), the ints and the aligned value
 * after them cleared */
Object016b2388::Object016b2388(const Name &name) : Object016b9108(name)
{
    unknown30.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown40.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown50.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown60.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown70 = 0;
    unknown74 = 0;
    unknown78 = 0;
    unknown7c = 0;
    unknown80 = 0;
    unknown84 = 0;
    unknown88 = 0;
    unknown8c = 0;
    unknown90 = 0;
    name94.release();
    name98.release();
    name9c.release();
    unknowna0 = 0;
    unknowna4 = 0;
    unknowna8 = 0;
    unknownac = 0;
    unknownb0 = 0;
    unknownb4 = 0;
    unknownb8 = 0;
    unknownbc = 0;
    unknownc0 = 0;
    unknownd0.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknowne0 = 0;
    unknownf0.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown100.set(0.0f, 0.0f, 0.0f, 0.0f);
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names). FUN_00a77730, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b2388::~Object016b2388() {}

/* derived name: the copy (FUN_00a77750): the base's part left as it is, the
 * fields from +0x30 copied one by one in the order of the stores (the ints
 * from +0xa0 as 0xa77909 to 0xa77974 take them), the three names, then the
 * two arrays (one test of the same object for both, `cmp rbx, r14` at
 * 0xa77910) */
Object016b2388 &Object016b2388::operator=(const Object016b2388 &other)
{
    unknown30 = other.unknown30;
    unknown40 = other.unknown40;
    unknown50 = other.unknown50;
    unknown60 = other.unknown60;
    unknown70 = other.unknown70;
    unknown74 = other.unknown74;
    unknown78 = other.unknown78;
    unknown7c = other.unknown7c;
    unknown80 = other.unknown80;
    unknown84 = other.unknown84;
    unknown88 = other.unknown88;
    unknown8c = other.unknown8c;
    unknown90 = other.unknown90;
    name94 = other.name94;
    name98 = other.name98;
    name9c = other.name9c;
    unknowna0 = other.unknowna0;
    unknownb4 = other.unknownb4;
    unknownbc = other.unknownbc;
    unknownb8 = other.unknownb8;
    unknowna4 = other.unknowna4;
    unknowna8 = other.unknowna8;
    unknownac = other.unknownac;
    unknownb0 = other.unknownb0;
    unknownc0 = other.unknownc0;
    unknownd0 = other.unknownd0;
    unknowne0 = other.unknowne0;
    unknownf0 = other.unknownf0;
    unknown100 = other.unknown100;
    array110.assignOwned(other.array110);
    array128.assignOwned(other.array128);
    return *this;
}
