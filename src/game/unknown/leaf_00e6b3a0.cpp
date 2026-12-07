/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b62b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a reader of the frame's arguments from one on for
 * FUN_00c8c290 (as leaf_00e6b630.cpp's and leaf_00e778e0.cpp's) */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int first)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = first - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                              sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e75d30.cpp) */
extern Type00503fb0
    *D_59391e0; /* derived name: a type of node that stands for another (leaf_00e76250.cpp) */
extern const Type00503fb0 *D_5948b00; /* derived name: a group of nodes (leaf_00ca2f80.cpp) */

void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */
void FUN_00d47a90(Object016b9108 *parent, Object016b9108 *child);           /* derived name */

/* derived names: the script C function "Connect" (FUN_00e6e060 registers
 * it): with two arguments or more holding objects, the first a node: a
 * second that is a node is put under the first (FUN_00c55dd0, flag 1 when
 * the third argument is 2), or through FUN_00d47a90 when the third is 1 and
 * the first is of the type D_5948b00 points to; a second of the type
 * D_59391e0 points to is handed to the first's addChild under the world's
 * write lock (FUN_00e6b630's form). Returns 0 (no results). */
int FUN_00e6b3a0(lua_State *state) /* derived name */
{
    if (argumentCount(state) >= 2) {
        Object016b9108 *read = 0;
        ArgumentReader00c8c290 first(state, 0);
        FUN_00c8c290(&first, &read);
        if (Object016b9108 *parent = read) {
            Object016b9108 *readChild = 0;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8c290(&second, &readChild);
            if (Object016b9108 *child = readChild) {
                const bool special = int(toNumber(state, 3)) == 1;
                const bool flag = int(toNumber(state, 3)) == 2;
                if (parent->isKindOf(D_5939080)) {
                    if (child->isKindOf(D_5939080)) {
                        if (special && parent->isKindOf(D_5948b00))
                            FUN_00d47a90(parent, child);
                        else
                            FUN_00c55dd0(static_cast<Object016b85e0 *>(child),
                                         static_cast<Object016b85e0 *>(parent), flag);
                    } else if (child->isKindOf(D_59391e0)) {
                        D_5938c40->world->lockWrite();
                        static_cast<Object016b85e0 *>(parent)->addChild(child);
                        D_5938c40->world->unlockWrite();
                    }
                }
            }
        }
    }
    return 0;
}
