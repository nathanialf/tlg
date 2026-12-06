/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: what the holder keeps at +0x6b8, as this function reads
 * it: a flag at +0x60, a position at +0x70, a rotation at +0x80 and three
 * numbers from +0x90 */
struct Target00336530 { /* derived name */
    u8 unknown0[0x60];
    int valid60; /* +0x60 */
    u8 unknown64[0xc];
    Float4A position; /* +0x70 */
    Float4A rotation; /* +0x80 */
    float value90;    /* +0x90 */
    float value94;    /* +0x94 */
    float value98;    /* +0x98 */
};

/* derived name: the holder of tlg_game_command003e4440.h as this function
 * reads it */
struct Holder00336530 : public Object016b9108 { /* derived name */
    u8 unknown24[0x694];
    Target00336530 *target6b8; /* +0x6b8 */
};

/* the keys of the table (lengths from the calls: 3, 4, 8, 8 and 5) */
extern const char D_14b26b3[4]; /* derived name */
extern const char D_1565898[5]; /* derived name */
extern const char D_156589d[9]; /* derived name */
extern const char D_15658a6[9]; /* derived name */
extern const char D_14ccd38[6]; /* derived name */

/* derived names: a script C function: its first argument an object of the
 * type D_5829020 points to, its second read as an integer; nothing is
 * returned without the object or while the holder's target is not set
 * (+0x60). With the integer set, the target's position, rotation and its
 * three numbers are pushed and 5 is returned; else one table with them
 * under five keys, and 1.
 * NONMATCHING: mini (with func_00503fb0.cpp) 756 bytes against 745 (round 1125E, 3 compiles):
 * the object a value after its read (base: kept in rbx, not read again after the second
 * argument's call) and the two readers in slots of their own (with objectArgument() inlined the
 * slots are shared); left a second null test of the object after the walk and the result's
 * register (base: r14d through one exit, five callee-saved registers). Lead: the object copied to
 * the holder after an early `return 0` on the failed test, before the second reader. */
int FUN_00336530(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    Holder00336530 *holder =
        object && object->isKindOf(D_5829020) ? static_cast<Holder00336530 *>(object) : 0;
    if (!holder)
        return 0;
    long separate = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d080(&second, &separate);
    Target00336530 *target = holder->target6b8;
    if (!target->valid60)
        return 0;
    if (separate) {
        FUN_00c8aa70(state, &target->position);
        FUN_00c8ab10(state, &target->rotation);
        pushNumber(state, target->value90);
        pushNumber(state, target->value94);
        pushNumber(state, target->value98);
        return 5;
    }
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_14b26b3, sizeof D_14b26b3 - 1);
    FUN_00c8aa70(state, &target->position);
    setTable(state);
    FUN_013aacc0(state, D_1565898, sizeof D_1565898 - 1);
    FUN_00c8ab10(state, &target->rotation);
    setTable(state);
    FUN_013aacc0(state, D_156589d, sizeof D_156589d - 1);
    pushNumber(state, target->value90);
    setTable(state);
    FUN_013aacc0(state, D_15658a6, sizeof D_15658a6 - 1);
    pushNumber(state, target->value94);
    setTable(state);
    FUN_013aacc0(state, D_14ccd38, sizeof D_14ccd38 - 1);
    pushNumber(state, target->value98);
    setTable(state);
    return 1;
}
