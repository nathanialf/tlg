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
class State00abf750 /* derived name */
{
  public:
    virtual ~State00abf750();
};

class Object016a9a38;

/* 0x88 bytes (`mov edi, 0x88` before operator new in FUN_0042dd90, the
 * constructor of the object that holds it, which then sets +0x80 to 1) */
class Object00abf490 /* derived name */
{
  public:
    Object00abf490(Object016a9a38 *owner); /* FUN_00abf490 */
    ~Object00abf490();

    /* the state the owner is in now, chosen from the owner's fields and the
     * game's (leaf_00abf750.cpp); the states' slot 2 ask it */
    State00abf750 *FUN_00abf840();

    void *owner;              /* +0x0: the second argument of FUN_00abf490; not traced */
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
    u8 unknown78[0x8];
    u8 flag80; /* +0x80: set to 1 by FUN_0042dd90 once the object is built */
    /* +0x81: set by FUN_00abf840 when it takes the state at +0x10 for the
     * owner's state at +0x390, cleared when it leaves it */
    u8 unknown81;
};

#endif
