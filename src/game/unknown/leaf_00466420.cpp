/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component0043c0c0.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * tlg_game_command003e4440.h's, which declares 0x5938c40 as another class) */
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

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the soldier component's type */
extern Type00503fb0
    *D_57d5968; /* derived name: the type of tlg_game_object016a9b50.h's components */

/* derived name: the soldier set up from its component (2553 bytes, not written) */
void FUN_00430630(Component0043c0c0 *soldier);

/* derived name: the child added to the node under the world's write lock,
 * given back whole after it (leaf_002054d0.cpp's, with the registry's lock
 * given back here): the child is made before the lock is taken and its
 * name argument dies after the lock is given back (`call 0xcbc5a0`, then
 * `call 0xd8f040`; the empty name's release after the unlock at 0x46657c) */
static inline void addLocked(Object016b85e0 *node, Object016b9108 *child) /* derived name */
{
    D_5938c40->world->lockWrite();
    node->addChild(child);
    D_5938c40->world->unlockWrite();
}

/* the script C function "Soldier_Init" (FUN_002212a0 registers it): with
 * exactly one argument, a node, a new object of the type D_57d5968 points to
 * is made from the registry under the empty name and added to the node, and
 * the node's soldier component, when it has one, is set up (FUN_00430630).
 * Returns 0. */
int FUN_00466420(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Object016b85e0 *node =
            object && object->isKindOf(D_5939080) ? static_cast<Object016b85e0 *>(object) : 0;
        addLocked(node, FUN_00cbc5a0(D_5945a38, D_57d5968, Name(), 1));
        Component0043c0c0 *soldier = static_cast<Component0043c0c0 *>(node->component(D_57d4a68));
        if (soldier)
            FUN_00430630(soldier);
    }
    return 0;
}
