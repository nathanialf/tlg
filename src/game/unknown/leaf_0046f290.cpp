/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "Soldier_StartReleaseHold"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x2234ca): reads
 * its first argument as an object through FUN_00c8c290 with a reader of the
 * frame (as leaf_0046f650.cpp's); when it is a node of the type D_5939080
 * points to (or one derived from it) whose first component of the type
 * D_57d4a68 points to has its int at +0x47c at 0, the component's node is
 * handed to FUN_00459230 and the int made 5; returns 0 (no results). The C
 * function's own name is unknown. */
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

/* derived names: the component of the type D_57d4a68 points to, as far as
 * this function reads it: an int at +0x47c */
struct Component0046f290 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x3f0];
    int unknown47c; /* +0x47c */
};

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00459230(const Object016b9108 *object);                            /* derived name */

int FUN_0046f290(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Component0046f290 *component = static_cast<Component0046f290 *>(
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68));
        if (component && component->unknown47c == 0) {
            FUN_00459230(component->node);
            component->unknown47c = 5;
        }
    }
    return 0;
}
