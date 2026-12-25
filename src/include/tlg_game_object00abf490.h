/* src/include/tlg_game_object00abf490.h: the object FUN_00abf490
 * constructs, held at +0x370 of Object016a9a38 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00ABF490_H
#define TLG_GAME_OBJECT00ABF490_H

#include "tlg_types.h"

/* derived names: the object FUN_00abf490 constructs (its owner at +0x0, then
 * one object of each of the state classes whose vtables it stores, 0x16b3740
 * at +0x8, 0x16b3790 at +0x18 and the rest), held at +0x370 of the object
 * FUN_0042e5e0 tears down, which runs this destructor and frees the block
 * (`call 0xabf750; mov rdi, rbx; call operator delete`). The destructor
 * clears the owner and deletes the fourteen states from +0x8 to +0x70 in
 * their order, each through its deleting destructor (slot 1). */
class Object00abf490;

/* derived names: a soldier AI mode: eight slots, the first two the
 * destructor's (empty: the shared 0x1af750 and 0x21a00 in thirteen of the
 * fourteen vtables); slot 2 the mode to go to or null, slot 3 the mode's
 * name ("AIMODE_SOL_Init", leaf_00ac7410.cpp), slot 4 empty in all but one
 * (0xacab50), slot 5 entered with the mode before, slot 6 run, slot 7 left */
class State00abf750 /* derived name */
{
  public:
    State00abf750(Object00abf490 *holder, int kind) : holder(holder), kind(kind), unknown14(0.0f) {}

    virtual ~State00abf750() {}

    virtual State00abf750 *slot2() = 0;      /* derived name */
    virtual const char *slot3() const = 0;   /* derived name */
    virtual void slot4();                    /* derived name; FUN_001af750, the empty body */
    virtual void slot5(State00abf750 *) = 0; /* derived name */
    virtual void slot6() = 0;                /* derived name */
    virtual void slot7(State00abf750 *) = 0; /* derived name */

    Object00abf490 *holder; /* +0x8 */
    int kind;               /* +0x10: 0 to 13, the mode's place in the holder */
    float unknown14;        /* +0x14: compared with a float in 0xac65b9 */
};

class Object016a9a38;

/* 0x88 bytes (`mov edi, 0x88` before operator new in FUN_0042dd90, the
 * constructor of the object that holds it, which then sets +0x80 to 1) */
class Object00abf490 /* derived name */
{
  public:
    /* 0xabf490 (leaf_00abf750.cpp): the fields cleared, the fourteen
     * states made, each at its kind's place */
    Object00abf490(Object016a9a38 *owner);
    ~Object00abf490();

    /* the state the owner is in now, chosen from the owner's fields and the
     * game's (leaf_00abf750.cpp); the states' slot 2 ask it */
    State00abf750 *FUN_00abf840();

    /* +0x0: the second argument of FUN_00abf490; not traced. volatile: every read is made,
     * the modes ask for it again with nothing between that writes (0xac3542 and 0xac3553,
     * 0xac2562 and 0xac2577, 0xac73d7 and 0xac73e8, 0xac8243 and 0xac8268) */
    void *volatile owner;
    State00abf750 *unknown8;  /* +0x8 */
    State00abf750 *unknown10; /* +0x10 */
    State00abf750 *unknown18; /* +0x18 */
    State00abf750 *unknown20; /* +0x20 */
    State00abf750 *unknown28; /* +0x28 */
    State00abf750 *unknown30; /* +0x30 */
    State00abf750 *unknown38; /* +0x38 */
    State00abf750 *unknown40; /* +0x40 */
    State00abf750 *unknown48; /* +0x48 */
    State00abf750 *unknown50; /* +0x50 */
    State00abf750 *unknown58; /* +0x58 */
    State00abf750 *unknown60; /* +0x60 */
    State00abf750 *unknown68; /* +0x68 */
    State00abf750 *unknown70; /* +0x70 */
    State00abf750 *unknown78; /* +0x78: a fifteenth, cleared and never made */
    u8 flag80;                /* +0x80: set to 1 by FUN_0042dd90 once the object is built */
    /* +0x81: set by FUN_00abf840 when it takes the state at +0x10 for the
     * owner's state at +0x390, cleared when it leaves it */
    u8 unknown81;
    int unknown84; /* +0x84: -1 once the states are made */
};

static_assert(sizeof(Object00abf490) == 0x88, "Object00abf490");

#endif
