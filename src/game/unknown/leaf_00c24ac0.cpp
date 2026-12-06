/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016bda38.h"
#include "tlg_game_string01331840.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_593ab28; /* derived name: the material's type (leaf_00c248e0.cpp) */

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_008b6580.cpp) */
void FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived names: a script C function (FUN_001bd010 registers it, lea at
 * 0x1c3fca): the first argument's string names a material, under
 * "game/materials/" unless the string holds that already; the object the
 * name gives in the record at +0x38 of the object the pointer at 0x5938c40
 * holds (FUN_00d44120) is looked for, and whether it is a material (of
 * D_593ab28's type) pushed as the number 1 or 0. Returns 1. */
// NONMATCHING: 72/154, 615 bytes against 597, in a mini with func_00503fb0.cpp: the type walk and the
// two lookups are the base's; the base keeps the string's null test after the frame's test (`xor ebx,
// ebx` ... `xor ecx, ecx; test rbx, rbx` at 0xc24aff: the string in rbx, the state in r15, the result
// in rcx), where this build threads the frame's `jae` straight to the push and the registers follow
// (round 1075D, 2 compiles; no source form found for the kept join)
int FUN_00c24ac0(lua_State *state) /* derived name */
{
    HksObject *first = state->base;
    const char *path = first < state->top ? FUN_00db6b20(state, first, 0) : 0;
    Object016b9108 *material = 0;
    Member05938c40_38 *record;
    if (path && (record = D_5938c40->unknown38) && *path) {
        Object016b9108 *found = 0;
        if (strstr(path, "game/materials/")) {
            Name name(Name::intern(path));
            FUN_00d44120(record, &found, name, 0);
        } else {
            String01331840 text;
            FUN_01331840(&text, "game/materials/%s", path);
            Name name(text);
            FUN_00d44120(record, &found, name, 0);
        }
        material = found && found->isKindOf(D_593ab28) ? found : 0;
    }
    pushNumber(state, material ? 1.0f : 0.0f);
    return 1;
}
