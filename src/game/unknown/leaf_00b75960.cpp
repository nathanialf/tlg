/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_hks.h"

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00ad11a0.cpp has them */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

/* derived names: what FUN_00c89e80 hands the function it is given: the
 * state it runs on and an int FUN_00c89e80 sets to 1 before the call
 * (0xc8a52b); the callers' own arguments follow (here, and FUN_00a85560's) */
struct ScriptCall00c89e80 { /* derived name */
    lua_State *state;       /* +0x0 */
    int unknown8;           /* +0x8 */
};

/* derived name: the script function a name stands for, looked up on the
 * state, and the given function run with the call's record */
void FUN_00c89e80(lua_State *state, const Name *name, int (*function)(ScriptCall00c89e80 *),
                  ScriptCall00c89e80 *call);

int FUN_00b75ac0(ScriptCall00c89e80 *call); /* derived name */

/* derived name: Lua's lua_settop, as leaf_00ad11a0.cpp has it: nil pushed
 * up to the frame's base plus the index, which becomes the top; a negative
 * index counts from the top */
static inline void setTopAt(lua_State *state, int index)
{
    HksObject *top = state->top;
    if (index >= 0) {
        HksObject *newTop = state->base + index;
        for (; top < newTop; ++top)
            top->type = 0;
        state->top = newTop;
    } else {
        state->top = top + (index + 1);
    }
}

struct Sender00b75960; /* derived name: the second argument, handed on untouched */

/* derived names: the third argument, as far as its names from +0x44, and
 * the fourth, as far as the index at +0x24 of the name it picks */
struct Owner00b75960 { /* derived name */
    u8 unknown0[0x44];
    Name names[1]; /* +0x44; its extent not traced */
};

struct Event00b75960 { /* derived name */
    u8 unknown0[0x24];
    int index; /* +0x24 */
};

struct Call00b75960 : ScriptCall00c89e80 { /* derived name */
    Sender00b75960 *sender;                /* +0x10 */
    Owner00b75960 *owner;                  /* +0x18 */
    Event00b75960 *event;                  /* +0x20 */
};

/* derived names: when the owner's name for the event is not the empty one,
 * the script function of that name is run through FUN_00b75ac0 with the
 * three arguments, under the script functions' lock, and the stack's top put
 * back to where it was. The first argument is not read. */
// NONMATCHING: 83/92 at 344/345 bytes, 1 compile: FUN_00b75ac0's address is a GOT load here and a direct lea in the base (its definition belongs in this file, 1054 bytes, not written); and the base stores the new top in each arm of the settop, the build once after both.
int FUN_00b75960(void *unknown, Sender00b75960 *sender, Owner00b75960 *owner,
                 Event00b75960 *event) /* derived name */
{
    if (owner->names[event->index].index != 0) {
        D_5938c40->functions->mutex.lock();
        Call00b75960 call;
        call.state = D_5938c40->functions->state();
        call.unknown8 = 0;
        call.sender = sender;
        call.owner = owner;
        call.event = event;
        const int top = argumentCount(call.state);
        FUN_00c89e80(call.state, &owner->names[event->index], FUN_00b75ac0, &call);
        setTopAt(call.state, top);
        D_5938c40->functions->mutex.unlock();
    }
    return 0;
}
