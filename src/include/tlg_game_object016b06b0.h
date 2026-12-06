/* src/include/tlg_game_object016b06b0.h: the class whose vtable is at
 * 0x16b06b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B06B0_H
#define TLG_GAME_OBJECT016B06B0_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b0888.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b06b0
 * (config/vtables.derived.base.txt, stored by FUN_008ef8a0 FUN_008efe80), derived from
 * Object016b9108: its slots 2 to 4 are the base's, slots 5 to 15 its own (declared; their bodies
 * are not written here).
 * Its own fields are traced only where its destructor FUN_008efe80 tears them
 * down (the counted references at +0xf8, +0xf0, +0x48, +0x40, the block at +0xd0); the rest are not traced. */
class Object016b06b0 : public Object016b9108 /* derived name */
{
  public:
    Object016b06b0(const Name &name); /* FUN_008ef8a0 */
    virtual ~Object016b06b0();
    virtual void slot5();        /* derived name; FUN_008f1140, not traced */
    virtual void *slot6() const; /* derived name; FUN_008f08d0 */
    virtual void slot7();        /* derived name; FUN_008f08f0, not traced */
    virtual void slot8();        /* derived name; FUN_01373fc0, not traced */
    virtual void slot9();        /* derived name; FUN_008f0900, not traced */
    virtual void slot10();       /* derived name; FUN_008f09c0, not traced */
    virtual void slot11();       /* derived name; FUN_008f09d0, not traced */
    virtual void slot12();       /* derived name; FUN_008f2a30, not traced */
    virtual void slot13();       /* derived name; FUN_008f28f0, not traced */
    virtual void slot14();       /* derived name; FUN_008f2900 */
    virtual void slot15();       /* derived name; FUN_01373fd0, not traced */

    /* derived names: both objects shown under this one's name (leaf_008f2a40.cpp) */
    friend void FUN_008f2a40(void *owner, Object016b06b0 *object);
    /* derived names: another's objects' flags passed on (leaf_008f2bc0.cpp) */
    friend void FUN_008f2bc0(void *owner, const Object016b06b0 *from, Object016b06b0 *to);

  private:
    u8 unknown24[0x1c];
    /* +0x40: a counted reference to the object FUN_008f2900 makes a job over
     * (tlg_game_object016b0888.h), released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object008f3ab0> held40;
    /* +0x48: a counted reference to an object of the same kind, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object008f3ab0> held48;
    u8 unknown50[0x74];
    float valuec4; /* +0xc4: the largest value of held40's grid (FUN_008f2900's job) */
    u8 unknownc8[0x8];
    /* +0xd0: an owned block, released by the destructor (`mov rax, [rbx+0xd0]; ... cmp ecx, 0xa`) */
    OwnedBlock05943280 blockd0;
    u8 unknownd8[0x18];
    /* +0xf0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> heldf0;
    /* +0xf8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> heldf8;
};

#endif
