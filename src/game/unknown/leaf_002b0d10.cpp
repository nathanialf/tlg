/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: a reader of a frame's argument for FUN_00c8c290 and
 * FUN_00c91140 (as leaf_0034e3d0.cpp's): the argument's index from the top
 * is its number less one less the count of arguments */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int argument)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            argument - 1 -
            (int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);              /* derived name */

/* derived names: an object of the type D_57cb390 points to: its names at
 * +0x250, searched unless the int at +0x29c is set and bit 5 of the flags
 * at +0x288 is not */
struct Object002b0d10 : Object016b9108 /* derived name */
{
    u8 unknown24[0x22c];
    Array05943280<Name> names; /* +0x250 */
    u8 unknown268[0x20];
    u32 flags288; /* +0x288 */
    u8 unknown28c[0x10];
    int unknown29c; /* +0x29c */

    /* derived name: whether the name is one of the object's names */
    bool isIn(const Name &name) const
    {
        if (unknown29c && !(flags288 & 0x20))
            return false;
        for (unsigned i = 0; i < names.size(); i++)
            if (names.at(i) == name)
                return true;
        return false;
    }
};

extern Type00503fb0 *D_57cb390; /* derived name */

/* derived names: a script C function: the object its first argument names
 * (of the type D_57cb390 points to) and a name its second argument holds;
 * pushes a table { isIn = whether the name is one of the object's } and
 * returns 1, else returns 0 */
// NONMATCHING: 8/119, 467 bytes against 468 (round 608D; round 1264D: single-unit 6/119 at 458 bytes, in a mini with func_00503fb0.cpp 5/121 at 476, the first difference at instruction 4 in both). The base converts an int (`vcvtsi2ss xmm0, xmm0, ebx`, ebx
// 1 or 0 set in the search loop, 0 already before FUN_00d91880) where the build folds the bool into a select of
// 0.0 and 1.0 (InstCombine FoldOpIntoPhi on a phi of constants with one use), so the base's phi had a second use or
// a non-constant arm; the search compares the name first (`cmp r14d, [rcx+rsi*4]`); the return value is kept in
// r15d, five callee-saved registers to the build's four
int FUN_002b0d10(lua_State *state) /* derived name */
{
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 reader(state, 1);
    FUN_00c8c290(&reader, &read);
    if (!read || !read->isKindOf(D_57cb390))
        return 0;
    Object002b0d10 *object = static_cast<Object002b0d10 *>(read);
    Name name;
    ArgumentReader00c8c290 nameReader(state, 2);
    FUN_00c91140(&nameReader, &name);
    if (!name.index)
        return 0;
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, "isIn", 4);
    pushInteger(state, object->isIn(name));
    setTable(state);
    return 1;
}
