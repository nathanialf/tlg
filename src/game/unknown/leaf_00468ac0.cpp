/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "Soldier_SetCaptureFlag"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x223026): reads
 * its first argument as an object through FUN_00c8c290 with a reader of the
 * frame (as leaf_0046f650.cpp's); when it is a node of the type D_5939080
 * points to (or one derived from it), hands FUN_004889c0 the object reached
 * from the pointer at 0x57c9390 through +0x38 and +0x900 and, when the
 * second argument is true, the node's first component of the type D_57d49c0
 * points to, else null; returns 0 (no results). The C function's own name
 * is unknown. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

/* derived names: the object the pointer at 0x57c9390 holds, its settings
 * reached through +0x38 and +0x900; not traced */
struct Settings057c9390; /* derived name */

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Settings057c9390 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d49c0; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object);  /* derived name */
void FUN_004889c0(Settings057c9390 *settings, Component00503fb0 *component); /* derived name */

// NONMATCHING: in a probe with func_00503fb0.cpp's isKindOf, 388 bytes against 372, every block the
// base's (the argument's truth read first, the settings' loads threaded into each of its three
// outcomes): the null for a false boolean is made before its compare (`xor esi, esi; cmp dword
// [rax+8], 0`) where the base splits that edge into a block of its own (`xor esi, esi; jmp`,
// tail-merged with the nil outcome's at 0x468b7f); the loop's alignment padding follows
int FUN_00468ac0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        bool capture = toBoolean(state, 2);
        FUN_004889c0(D_57c9390->unknown38->unknown900,
                     capture ? node->findComponent(D_57d49c0) : 0);
    }
    return 0;
}
