/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "DelTrackingExt" (registered through
 * FUN_00c89b70, lea at 0x1d5ad5): with exactly one argument, reads it as an
 * object through FUN_00c8c290 with a reader of the frame (as
 * leaf_0046f650.cpp's); when it is a node of the type D_5939080 points to
 * (or one derived from it) with a component of the type D_581c760 points
 * to, the component is handed to FUN_00830610 with the object at +0x138 of
 * D_57c9390; returns 0 (no results). The C function's own name is unknown. */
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

struct Member057c9390_138; /* derived name */

struct Object057c9390 { /* derived name */
    u8 unknown0[0x138];
    Member057c9390_138 *unknown138; /* +0x138 */
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_581c760; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object);  /* derived name */
void FUN_00830610(Member057c9390_138 *member, Component00503fb0 *component); /* derived name */

int FUN_00830d10(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        if (object && object->isKindOf(D_5939080)) {
            Component00503fb0 *component =
                static_cast<Object016b85e0 *>(object)->findComponent(D_581c760);
            if (component)
                FUN_00830610(D_57c9390->unknown138, component);
        }
    }
    return 0;
}
