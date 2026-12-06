/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script argument reader of leaf_00aac720.cpp */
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

extern Type00503fb0 *D_5946a58; /* derived name: the class asked for */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived names: a script C function: the argument object, when it is of
 * the class at 0x5946a58, has the command of kind 12 queued with its name,
 * under the queue's lock (the name taken first, then the queue read: `lock
 * inc` at 0xa13e18 before `mov rax, [0x5938c40]`); nothing is returned */
// NONMATCHING: instruction order (leaf_007aa0a0.cpp's class), 103/105 in a probe module with func_00503fb0.cpp, both 440 bytes: the name's index (`mov esi, r15d`) is taken before the base's vptr store (`mov [rdx+rax], rdi`), after it in the base (0xa13e8d)
int FUN_00a13d70(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5946a58)) {
        Name name;
        name = object->name;
        CommandQueue05938c40 *queue = D_5938c40->queue;
        queue->lock.lock();
        queue->push<Object016ce130>(name);
        queue->lock.unlock();
    }
    return 0;
}
