/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "Soldier_DropOrPutbackWeapon"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x223102): reads
 * its first argument as an object through FUN_00c8c290 with a reader of the
 * frame (as leaf_0046f650.cpp's); when it is a node of the type D_5939080
 * points to (or one derived from it) with a component of the type D_57d4a68
 * points to: with a true second argument, a component that holds a weapon
 * (+0x360) in the state 8 (+0x368) has the int at +0x520 copied to +0x36c
 * and its weapon replaced by none (FUN_00431100 with -1); else the
 * component is handed to FUN_0045c670 with whether the second argument is
 * nil. Returns 0 (no results). The C function's own name is unknown. */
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

/* derived names: the soldier's component (leaf_00431030.cpp's object), as
 * far as this function reads it */
struct Object00431030 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x2d4];
    Object016b9108 *weapon; /* +0x360: FUN_00431100 compares it with its weapon */
    int unknown368;         /* +0x368 */
    int unknown36c;         /* +0x36c */
    u8 unknown370[0x1b0];
    int unknown520; /* +0x520 */
};

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object);    /* derived name */
void FUN_00431100(Object00431030 *self, Object016b9108 *weapon, int unknown2); /* derived name */
void FUN_0045c670(Object00431030 *self, bool nil);                             /* derived name */

/* derived name: whether an argument is nil (tag 0): false past the frame's
 * top (`test byte [rax], 0xf; sete` at 0x4691ab) */
static inline bool isNil(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    return value < state->top && (value->type & 0xf) == 0;
}

int FUN_00469060(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Object00431030 *soldier = static_cast<Object00431030 *>(
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68));
        if (soldier) {
            if (toBoolean(state, 2)) {
                if (soldier->weapon && soldier->unknown368 == 8) {
                    soldier->unknown36c = soldier->unknown520;
                    FUN_00431100(soldier, 0, -1);
                }
            } else {
                FUN_0045c670(soldier, isNil(state, 2));
            }
        }
    }
    return 0;
}
