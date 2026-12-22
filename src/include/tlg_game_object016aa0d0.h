/* src/include/tlg_game_object016aa0d0.h: the class whose vtable is at 0x16aa0d0 and
 * whose complete destructor is 0x4af8a0, a base of other game classes (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA0D0_H
#define TLG_GAME_OBJECT016AA0D0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_game_source004afdb0.h"

/* derived names: the class whose vtable is at 0x16aa0d0
 * (config/vtables.derived.base.txt, stored by FUN_004af700 FUN_004af8a0 FUN_004b16e0 FUN_004b7d80), derived from
 * Object016b9108: its slots 2 to 4 are the base's, slots 5 to 11 its own (declared; their bodies
 * are not written here).
 * Its own fields are traced only where its destructor FUN_004af8a0 tears them
 * down (the counted references at +0x30, +0x28); the rest are not traced. */
class Object016aa0d0 : public Object016b9108 /* derived name */
{
  public:
    /* defined in func_004b0100.cpp, whose VECTOR_Z it copies to +0x50; in
     * line in the creators (FUN_004af700, FUN_004b60b0, FUN_004b0570) and in
     * the constructors of Object016aa1b0 and Object016aa320, which are other
     * files' and read the same copy at 0x57d7870 */
    Object016aa0d0(const Name &name);

    virtual ~Object016aa0d0();
    /* slot 5, FUN_004afa60: whether the object held at +0x28 has bit 0 of
     * its flags without bit 7 (and, with bit 6, a non-zero int at +0x48)
     * and the source held at +0x30 has bit 0 of its byte at +0x5c clear and
     * a non-zero int at +0x30 */
    virtual bool slot5() const; /* derived name */
    virtual void slot6();       /* derived name; FUN_000042d0, not traced */
    /* slot 7, FUN_004b00f0: a count of points, none here (4 in
     * Object016aa1b0, 1 in Object016aa320) */
    virtual int slot7() const; /* derived name */
    /* slot 8, FUN_004b00a0: the point of an index, here the position at
     * +0x40 moved by 0.2 of the y axis (its w kept), whatever
     * the index; returned through the hidden pointer (Float4) */
    virtual Float4 slot8(int index) const; /* derived name */

    /* FUN_004afab0 (leaf_004afab0.cpp): the node held at +0x28; the source
     * at +0x30 is its first component of the type D_581b510 points to whose
     * name is D_57d788c, and +0x38 the table's value for its kind (-1
     * without one) */
    void setNode(Object016b85e0 *node); /* derived name */
    virtual void slot9();               /* derived name; FUN_004aff80, not traced */
    virtual void slot10();              /* derived name; FUN_004affa0, empty */
    /* slot 11, FUN_004affb0 (leaf_004affb0.cpp): the position and the
     * direction brought up to date; slot 9 hands it the addresses of
     * unknown40 and direction (FUN_004aff80) */
    virtual void slot11(Float4A *position, Float4A *facing); /* derived names */

  protected:
    u8 unknown24[0x4];
    /* +0x28: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b85e0> held28;
    /* +0x30: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Source004afdb0> held30;
    int unknown38;     /* +0x38: -1 from the constructor; not traced */
    bool unknown3c;    /* +0x3c: false from the constructor; not traced */
    Float4A unknown40; /* +0x40: zero from the constructor; the position slot 8 moves */
    Float4A direction; /* derived name; +0x50: the z axis from the constructor, slot 11's heading */
};

#endif
