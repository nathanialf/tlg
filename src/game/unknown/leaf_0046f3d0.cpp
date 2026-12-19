/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a script C function: reads its first argument as an
 * object through FUN_00c8c290 with a reader of the frame (as
 * leaf_0046a860.cpp's); when it is a node of the type D_5939080 points to
 * (or one derived from it) whose components include one of the type
 * D_57d4a68 points to, pushes the first such component's flag at +0x9dc
 * and returns 1; else returns 0 (no results). */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

struct Component0046f3d0 : Object01343880 { /* derived name */
    u8 unknown34[0x9a8];
    bool flag9dc; /* +0x9dc */
};

// NONMATCHING: in a mini with func_00503fb0.cpp 78/88 at the base's 308 bytes: the null object and
// the failed walk now share the base's block (nodeArgument); left: the component lookup's index and
// found swap registers (ecx and edx where the base has edx and ecx; leaf_00468c40.cpp's class).
// Round 2088S (the allocator's debug output on the mini): the index and found are global ranges of
// equal size (592 each), so the lower virtual register, the index, is assigned first and takes rcx;
// every instruction of the region is the base's, so the base's order comes from the numbering (the
// found value's register surviving the coalescing) or a range the source makes longer
int FUN_0046f3d0(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    Component0046f3d0 *component = static_cast<Component0046f3d0 *>(
        static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
    if (!component)
        return 0;
    pushBoolean(state, component->flag9dc);
    return 1;
}
