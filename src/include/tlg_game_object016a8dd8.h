/* src/include/tlg_game_object016a8dd8.h: the class whose vtable is at 0x16a8dd8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8DD8_H
#define TLG_GAME_OBJECT016A8DD8_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record0134e060.h"

/* derived name: the class of the objects the array at +0x38 of
 * Object016a8dd8 holds, over the root (not traced). The array at +0x50
 * holds plain references to the root: the destructor tears it down through
 * the shared 0x134f620, where the one at +0x38, an instantiation of its
 * own, is inlined (as Object016a80b0's at +0x258) */
class Item016a8dd8_38 : public Object016b9108 /* derived name */
{
};

/* derived names: the block the pointer at +0x158 owns: a block of bytes
 * given back with delete[] (`call 0x14b03a8` when not null), then the
 * holder deleted */
struct Buffer016a8dd8 { /* derived name */

    ~Buffer016a8dd8()
    {
        delete[] data;
    }

    u8 *data; /* +0x0 */
};

/* derived names: the holder the pointer at +0x160 owns: an array of values
 * with no destructor (its block released), then the holder deleted */
struct Values016a8dd8 {        /* derived name */
    Array05943280<u32> values; /* +0x0: elements not traced */
};

/* derived names: the class whose vtable is at 0x16a8dd8
 * (config/vtables.derived.base.txt, stored by FUN_0037e6a0 FUN_0037e960), 0x210 bytes
 * (`mov edi, 0x210` before operator new in its creator FUN_0037d990),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0037e6a0 is not written. Its complete destructor FUN_0037e960
 * deletes the two holders, then the members' destructors run last first
 * (the record's at +0x170 a call, FUN_0134e060); FUN_0037ef70, slot 1, is
 * the deleting one. The destructor is the class's key function, so its file
 * (leaf_0037e960.cpp) emits the vtable. */
class Object016a8dd8 : public Object016b9108 /* derived name */
{
  public:
    Object016a8dd8(const Name &name); /* FUN_0037e6a0 */
    virtual ~Object016a8dd8();

  private:
    u8 unknown24[0x14];
    Array05943280<Ref00503fb0<Item016a8dd8_38>> items38;  /* +0x38 */
    Array05943280<Ref00503fb0<Object016b9108>> objects50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> reference68;        /* +0x68 */
    AtomicRef0045c470<Object016b9108> reference70;        /* +0x70 */
    AtomicRef0045c470<Object016b9108> reference78;        /* +0x78 */
    AtomicRef0045c470<Object016b9108> reference80;        /* +0x80 */
    AtomicRef0045c470<Object016b9108> reference88;        /* +0x88 */
    AtomicRef0045c470<Object016b9108> reference90;        /* +0x90 */
    AtomicRef0045c470<Object016b9108> reference98;        /* +0x98 */
    Name namea0;                                          /* +0xa0 */
    Array05943280<u32> valuesa8;                          /* +0xa8: elements not traced */
    u8 unknownc0[0x98];
    Buffer016a8dd8 *buffer158; /* +0x158 */
    Values016a8dd8 *values160; /* +0x160 */
    u8 unknown168[0x8];
    Record0134e060 record170; /* +0x170 */
    u8 unknown208[0x8];
};

#endif
