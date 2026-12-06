/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a script C function: reads its first argument as an object
 * through FUN_00c8c290 and, when it is a node of the type D_5939080 points to
 * (or one derived from it), its second as an int (FUN_00c8c570, 1 without
 * one); under the world's reader lock the node and every node below it get
 * bit 4 of their flags cleared (FUN_002a85d0) for a non-zero value, set
 * (FUN_002a8610) for zero. Returns 0 (no results). */
/* a reader of one argument of the frame (tlg_game_command003e4440.h's,
 * whose header declares the pointer at 0x5938c40 as another class) */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

class ValueNames00c8c570; /* tlg_game_command003e4440.h */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8c570(ArgumentReader00c8c290 *reader, int *value, ValueNames00c8c570 *names);

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

void FUN_002a85d0(Object016b85e0 *node); /* derived name */
void FUN_002a8610(Object016b85e0 *node); /* derived name */

int FUN_002a6270(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 objectReader(state);
    FUN_00c8c290(&objectReader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        int value = 1;
        ArgumentReader00c8c290 valueReader(state, 1);
        FUN_00c8c570(&valueReader, &value, 0);
        D_5938c40->world->lockRead();
        if (value)
            FUN_002a85d0(node);
        else
            FUN_002a8610(node);
        D_5938c40->world->unlockRead();
    }
    return 0;
}
