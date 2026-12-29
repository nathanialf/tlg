/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_treasure.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the script C function "IsTreasureEquipmentHandAblilities" (FUN_002212a0 registers it
 * through FUN_00c89b70, lea at 0x22223a; the same
 * body as FUN_002a5810): reads its first argument as a
 * Name (FUN_00c91140) and pushes whether the object at 0x5827190 is there
 * and holds it; returns 1. */
// NONMATCHING (in a mini with leaf_00c91140.cpp): 87/91, 310 bytes as the base (round 604D: FUN_00c91140 defined, the Name's index
// kept; the result a statement of its own, so the copy is released before the push). Left: the
// array's object in rcx where the base has rdi (`mov rdi, [D_5827190]`, the loop's index then in edi)
// Refuted (round 2992D): D_5827190 read once into a local
int FUN_002a5950(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    bool held = D_5827190 && D_5827190->has(name);
    pushBoolean(state, held);
    return 1;
}
