/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_object016b3c10.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names). FUN_00ae5fd0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b3c10::~Object016b3c10() {}

/* derived names: the constructor (FUN_00ae5ad0): the names empty and the two
 * records made, then the name "DEFAULT" and the fields set in this order */
// NONMATCHING: 745 bytes against 773 single-unit (round 1337C, 2 compiles): every store's value and the
// Name work are the base's; the vector chunks differ (cookbook 13180, SLP's chunks of 16 in program
// order): the base stores each Float4A (+0x30, +0xe0, +0xf0, the records' +0x10) as one aligned 16-byte
// store and the record's two points apart (`vmovups [+0x1a0]`, `vmovaps [+0x1b0]`), with ymm runs only at
// +0xb0 and +0x110 (0x110..0x12c: 0, 0, 0, 1.0f, 0, 0, 1, 0 in one 32-byte constant); here the lanes join
// their neighbours (ymm at +0x28, +0xec, +0x1a0, +0x1d0). Next: which stores are one vector in the IR
// (the Float4A values) and the int/float split of +0x110..+0x13c that lets one chain cover +0x110..+0x12c.
// Round 1342C (no compile): the member list is refuted for +0x30, +0xe0, +0xf0 by the base's order: their
// stores (0xae5c59, 0xae5cbb, 0xae5ce5) follow the "DEFAULT" Name's calls (0xae5b8c to 0xae5c16), which a
// member-list store could not pass; only the records' points are member-list stores (before 0xae5b8c)
Object016b3c10::Object016b3c10(const Name &name)
    : Object016b9108(name), record1a0(0.57f, 0.05f, 0.37f, 0.2f),
      record1d0(0.55f, 0.13f, 0.6f, 0.4f)
{
    name24 = Name("DEFAULT");
    unknown28 = 0.0f;
    unknown2c = -1.0f;
    unknown30 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown40 = -1.0f;
    unknown44 = -1.0f;
    unknown48 = 0.2f;
    unknown4c[0] = 0.0f;
    unknown4c[1] = 0.0f;
    unknown4c[2] = 0.0f;
    unknown4c[3] = 0.0f;
    unknown5c = 1.0f;
    unknown60 = 0.0f;
    unknown64 = FLT_MAX;
    unknown68 = 0.2f;
    unknown6c = FLT_MAX;
    unknown70 = FLT_MAX;
    unknown74 = FLT_MAX;
    unknown78 = 1.0f;
    unknown7c[0] = 0.0f;
    unknown7c[1] = 0.0f;
    unknown7c[2] = 0.0f;
    unknown7c[3] = 0.0f;
    unknown90[0] = 0.0f;
    unknown90[1] = 0.0f;
    unknown90[2] = 0.0f;
    unknown90[3] = 0.0f;
    unknowna0 = 0.0f;
    unknowna4 = 1.5f;
    unknowna8 = 1.2f;
    unknownac = 10;
    unknownb0 = FLT_MAX;
    unknownb4 = FLT_MAX;
    unknownb8 = FLT_MAX;
    unknownbc = 1.0f;
    unknownc0 = 1.0f;
    unknownc4 = 1.0f;
    unknownc8 = 0.2f;
    unknowncc = -1.0f;
    unknownd0 = -1.0f;
    unknowne0 = Float4A(0.0f, 0.0f, 0.0f, -1.0f);
    unknownf0 = Float4A(1.0f, 0.0f, 1.0f, 1.0f);
    unknown100 = 0.0f;
    unknown104 = -1.0f;
    unknown108 = 0.0f;
    unknown110[0] = 0.0f;
    unknown110[1] = 0.0f;
    unknown110[2] = 0.0f;
    unknown11c = 1.0f;
    unknown120 = 0.0f;
    unknown124 = 0.0f;
    unknown128 = 1;
    unknown12c = 0;
    unknown130 = 1;
    unknown134 = 0;
    unknown138 = 1;
    unknown13c = 0;
    unknown140 = 1.0f;
    unknown144 = 1.0f;
    unknown148 = 1;
    unknown14c = 0;
    unknown204 = 0;
    unknown158[0] = 0.0f;
    unknown158[1] = 0.0f;
    unknown158[2] = 0.0f;
    unknown158[3] = 0.0f;
    unknown168 = 0;
    unknown200 = -1.0f;
    name208.release();
    unknown20c = 0;
    unknown170 = 2;
    unknown174[0] = 0;
    unknown174[1] = 0;
    unknown174[2] = 0;
    unknown180 = 0.2f;
    unknown184 = 3.0f;
    unknown188 = 1.0f;
    unknown18c = 0.0f;
    unknown190 = 0;
}
