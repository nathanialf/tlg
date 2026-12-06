/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node001b5840.h"
#include "tlg_game_object01388080.h"
#include "tlg_hks.h"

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

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: the world's reader lock held for a scope (taken by the
 * constructor, given back by the destructor) */
struct WorldReadLock001b11d0 { /* derived name */

    WorldReadLock001b11d0()
    {
        D_5938c40->world->lockRead();
    }

    ~WorldReadLock001b11d0()
    {
        D_5938c40->world->unlockRead();
    }
};

/* derived names: a script C function: with two arguments or more, the node
 * of the tree under the first's (a node of the type D_5939080 points to)
 * that the name the second's string makes names, searched under the world's
 * reader lock, is pushed (FUN_00c89360) and 1 returned, else 0 */
// NONMATCHING: mini with func_00503fb0.cpp and leaf_001b5840.cpp 491 bytes against 510, 47/128
// (round 1117E): every call and the key's order the base's; left the way out of the lock's scope:
// the base keeps a 32-bit flag set to 1 on the push (`xor ebx, ebx` ... `mov ebx, 1; mov r14d,
// ebx`) and makes the result after the unlock (`mov r12d, 0; test r14d, r14d; je; mov r12d, 1`),
// the state in r14 and the guard's address made again; here the flag is a byte set for the
// fall-through (`mov r12b, 1`, cleared after the push), the guard kept in r13
int FUN_001b11d0(lua_State *state) /* derived name */
{
    if (argumentCount(state) >= 2) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        if (object && object->isKindOf(D_5939080)) {
            WorldReadLock001b11d0 lock;
            const Key001b5840 key(nameArgument(state, 2));
            if (Node001b5840 *found = FUN_001b5840(&key, static_cast<Node001b5840 *>(object))) {
                FUN_00c89360(state, found);
                return 1;
            }
        }
    }
    return 0;
}
