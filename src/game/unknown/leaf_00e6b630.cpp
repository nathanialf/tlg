/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b62b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a reader of the frame's argument for FUN_00c8c290 (as
 * leaf_00e76250.cpp's) */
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

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e75d30.cpp) */

/* the script functions' registry (+0x40 of the game) as far as the word at
 * +0x7128, set while the "Tick" function runs (leaf_013a64a0.cpp) */
struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x7128];
    int ticking; /* +0x7128 */
};

extern Type00503fb0
    *D_59391e0; /* derived name: a type of node that stands for another (leaf_00e76250.cpp) */

/* derived name: a node of the type D_5939080 points to taken out of the
 * world (not written) */
void FUN_00c57220(Object016b9108 *node); /* derived name */

/* derived name: a script C function: with an argument, the object it names
 * is taken out of the world: while the scripts' tick runs a node is marked
 * (bit 7 of the word at +0x24) and anything else handed to the world
 * (FUN_01370460) for later; otherwise a node goes through FUN_00c57220 and a
 * component of the type D_59391e0 points to by its node's slot 6 under the
 * world's write lock (FUN_00e76250's form). Returns no result. */
int FUN_00e6b630(lua_State *state) /* derived name */
{
    if (argumentCount(state) > 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        if (Object016b9108 *found = object) {
            const bool ticking = D_5938c40->functions->ticking != 0;
            const bool node = found->isKindOf(D_5939080);
            if (ticking) {
                if (node)
                    static_cast<Object016b85e0 *>(found)->unknown24 |= 0x80;
                else
                    FUN_01370460(D_5938c40->world, static_cast<Component00503fb0 *>(found));
            } else if (node) {
                FUN_00c57220(found);
            } else if (found->isKindOf(D_59391e0)) {
                if (Object016b85e0 *parent = static_cast<Component00503fb0 *>(found)->node) {
                    D_5938c40->world->lockWrite();
                    parent->removeChild(found);
                    D_5938c40->world->unlockWrite();
                }
            }
        }
    }
    return 0;
}
