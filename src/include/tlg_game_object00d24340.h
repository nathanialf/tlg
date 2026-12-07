/* src/include/tlg_game_object00d24340.h: the object FUN_00bc4970 is handed
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00D24340_H
#define TLG_GAME_OBJECT00D24340_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016baa48.h"

struct Object00b8a230; /* tlg_game_object00b89eb0.h */
class Object00d24340;  /* derived name */

class Target00d24340 /* derived name */
{
  public:
    virtual void slot0();                      /* derived name; not traced */
    virtual void slot1();                      /* derived name; not traced */
    virtual void slot2();                      /* derived name; not traced */
    virtual void slot3();                      /* derived name; not traced */
    virtual void slot4();                      /* derived name; not traced */
    virtual void slot5();                      /* derived name; not traced */
    virtual void slot6(Object00d24340 *owner); /* derived name */
};

/* derived names: the object at +0x98, its slot 5 handed a counted
 * reference to the owner by value (0xbc2e5a) */
class Listener00bc2d20 /* derived name */
{
  public:
    virtual void slot0();                                  /* derived name; not traced */
    virtual void slot1();                                  /* derived name; not traced */
    virtual void slot2();                                  /* derived name; not traced */
    virtual void slot3();                                  /* derived name; not traced */
    virtual void slot4();                                  /* derived name; not traced */
    virtual void slot5(Ref00503fb0<Object00d24340> owner); /* derived name */
};

struct Part00d24340 { /* derived name */
    u8 unknown0[0x1e4];
    int unknown1e4; /* +0x1e4 */
};

struct Element00d24340 { /* derived name */
    u8 unknown0[0x28];
    Part00d24340 *unknown28; /* +0x28 */
};

/* derived names: the object handed to FUN_00bc4970 by FUN_00d24340 (slot 7
 * of the vtable at 0x16b83f0 and five more) and by FUN_00bc2d20 (slot 8 of
 * Object016b7148): a counted object (FUN_00bc2d20 holds a reference to it,
 * the count at +0x8), flags at +0x38 (bit 6 leaves the buffer alone), an
 * array at +0x68, two sets at +0x80 and +0x88 (the second used when there),
 * the listener at +0x98, the target at +0xa0 and a buffer object at +0xa8.
 * Its class is not traced. */
class Object00d24340 : public Object016b9108 /* derived name */
{
  public:
    /* the set in use: the one at +0x88 when there, else +0x80 (0xbc2d41:
     * the address picked, `lea` or `sub -0x80`, then read through) */
    Object00b8a230 *const &set() const /* derived name */
    {
        return set88 ? set88 : set80;
    }

    /* the buffer at +0xa8 by a counted reference (0xbc2dab: raised and
     * dropped around the read, before FUN_00d665c0 is handed it) */
    Ref00503fb0<Object016baa48> buffer() const /* derived name */
    {
        return Ref00503fb0<Object016baa48>(unknowna8);
    }

    u8 unknown24[0x14];
    unsigned flags38; /* +0x38: bit 6 leaves the buffer alone (0xbc2da0) */
    u8 unknown3c[0x2c];
    Array05943280<Element00d24340 *> unknown68; /* +0x68 */
    Object00b8a230 *set80;                      /* +0x80 */
    Object00b8a230 *set88;                      /* +0x88: used when there */
    u8 unknown90[0x8];
    Listener00bc2d20 *unknown98; /* +0x98 */
    Target00d24340 *unknowna0;   /* +0xa0 */
    Object016baa48 *unknowna8;   /* +0xa8 */
};

void FUN_00bc4970(Object00d24340 *object, int value); /* derived name; not traced */

#endif
