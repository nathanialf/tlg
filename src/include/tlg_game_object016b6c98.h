/* src/include/tlg_game_object016b6c98.h: the class whose vtable is at
 * 0x16b6c98 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6C98_H
#define TLG_GAME_OBJECT016B6C98_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b6c20.h"

/* derived names: the class whose vtable is at 0x16b6c98
 * (config/vtables.derived.base.txt, stored by FUN_00b77360 FUN_00b781a0),
 * derived from Object016b6c20: its creator FUN_00b77360 inlines the base's
 * constructor, then stores this class's vptr and clears the int at +0x6c and
 * the reference at +0x70. 0x80 bytes (`mov edi, 0x80` before operator new).
 * Slots 9 to 11 (FUN_00b78920, FUN_00b78a00, FUN_00b78ae0) override the
 * base's; the others are the base's. The destructor FUN_00b781a0 is the key
 * function; FUN_00b78340, the deleting one, calls it. */
class Object016b6c98 : public Object016b6c20 /* derived name */
{
  public:
    Object016b6c98(const Name &name) : Object016b6c20(name), unknown6c(0) {}

    virtual ~Object016b6c98();
    /* slot 9, FUN_00b78920: with bit 0 of +0x68 and the int at +0x6c set,
     * FUN_00b78360, then the node's two walks under the world's read lock
     * (leaf_00b78920.cpp) */
    virtual void slot9(); /* derived name */
    /* slot 10, FUN_00b78a00: the node's two rows taken, and the held
     * component switched off for a replaced locRM_ node (leaf_00b78a00.cpp) */
    virtual void slot10(); /* derived name */
    /* slot 11, FUN_00b78ae0: returns 1 (`mov eax, 1`), as the base's slot
     * returns an int; not traced */
    virtual int slot11(); /* derived name */

  private:
    int unknown6c; /* +0x6c: zero from the constructor; not traced */
    /* +0x70: a counted reference, empty from the constructor, released by
     * the destructor first (the pointer cleared, `cmp dword [r14+8],
     * 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held70;
    u8 unknown78[0x8];
};

/* derived name: 0xb78360 (1,466 bytes, not written): slots 9 and 11 run it
 * on the object; FUN_00a092d0 has the object's node brought up to date when
 * the answer is not 0 (`call; test eax, eax; je`, 0xa0f6b0) */
int FUN_00b78360(Object016b6c98 *self);

#endif
