/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_006151c0 is this file's static initializer. Among its
 * objects are 1 list of names built from strings, each destroyed by the array
 * destructor the compiler writes for it (0x616bd0, registered with
 * __cxa_atexit in that order). Only the lists are written. */

extern const char D_14ccccc[10];
extern const char D_15895a8[5];
extern const char D_15895ad[7];
extern const char D_15895b4[4];
extern const char D_15895b8[9];
extern const char D_15b8a5c[8];

// NONMATCHING: the file's initializer (FUN_006151c0): only the lists are
// written; its other objects are not.
static Name D_580e6d0[] = {Name(D_15895a8), Name(D_15895ad), Name(D_15895b4),
                           Name(D_15895b8), Name(D_14ccccc), Name(D_15b8a5c)};

/* derived names: the node a state machine drives: a scene node whose
 * object at +0x500 has a flag at +0xe4 */
struct Flags00612db0 { /* derived name */
    u8 unknown0[0xe4];
    int unknowne4; /* +0xe4: set to 1 when the node's name changes with its state */
};

struct Node00612db0 : Object016b85e0 { /* derived name */
    u8 unknown238[0x2c8];
    Flags00612db0 *flags500; /* +0x500 */
};

/* derived names: one state of the machine: slot 10 enters it, slot 11
 * leaves it, each with the node */
class State00612db0 /* derived name */
{
  public:
    virtual void slot0();                   /* derived name; not traced */
    virtual void slot1();                   /* derived name; not traced */
    virtual void slot2();                   /* derived name; not traced */
    virtual void slot3();                   /* derived name; not traced */
    virtual void slot4();                   /* derived name; not traced */
    virtual void slot5();                   /* derived name; not traced */
    virtual void slot6();                   /* derived name; not traced */
    virtual void slot7();                   /* derived name; not traced */
    virtual void slot8();                   /* derived name; not traced */
    virtual void slot9();                   /* derived name; not traced */
    virtual void enter(Node00612db0 *node); /* derived name: slot 10 */
    virtual void leave(Node00612db0 *node); /* derived name: slot 11 */
};

/* derived names: the machine (FUN_0060ada0's and FUN_0060dae0's object):
 * its node at +0x98, a second node at +0xa0, the state and the one before
 * it, the states from +0x1a0 */
struct Machine00612db0 { /* derived name */
    u8 unknown0[0x98];
    Node00612db0 *node;    /* +0x98 */
    Object016b85e0 *other; /* +0xa0 */
    u8 unknowna8[0xe4];
    unsigned current;  /* +0x18c */
    unsigned previous; /* +0x190 */
    u8 unknown194[0xc];
    State00612db0 *states[6]; /* +0x1a0 */
};

/* derived name: FUN_00612db0: the machine changed to a state: the state it
 * leaves is told, the world's focus set (to the second node in state 5,
 * else to the node, which then takes the state's name from this file's
 * list and has its flag set), the states moved on and the new one
 * entered */
void FUN_00612db0(Machine00612db0 *machine, unsigned state)
{
    if (State00612db0 *leaving = machine->states[machine->current])
        leaving->leave(machine->node);
    World05938c40 *world = D_5938c40->world;
    if (state == 5) {
        world->setFocus(machine->other);
    } else {
        world->setFocus(machine->node);
        machine->node->name210 = D_580e6d0[state];
        machine->node->flags500->unknowne4 = 1;
    }
    machine->previous = machine->current;
    machine->current = state;
    if (State00612db0 *entering = machine->states[state])
        entering->enter(machine->node);
}
