/* src/include/tlg_game_object016b8a48.h: the class whose vtable is at 0x016b8a48 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8A48_H
#define TLG_GAME_OBJECT016B8A48_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"

/* derived names: the class whose vtable is at 0x16b8a48
 * (config/vtables.derived.base.txt, stored by FUN_00c92730 FUN_00c92b30), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its constructor
 * FUN_00c92730 clears the five counted references and sets each to an
 * object the global record's member at +0x38 holds (the member read once);
 * its destructor FUN_00c92b30 releases them, last first. */
class Object016b8a48 : public Object016b9108 /* derived name */
{
  public:
    Object016b8a48(const Name &name);
    virtual ~Object016b8a48();

  private:
    u8 unknown24[0x4];
    /* +0x28: a counted reference set by the constructor by
     * compare-and-swap, released by the destructor (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held28;
    /* +0x30: a counted reference set by the constructor by
     * compare-and-swap, released by the destructor (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held30;
    /* +0x38: a counted reference set by the constructor by
     * compare-and-swap, released by the destructor (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held38;
    /* +0x40: a counted reference set by the constructor by
     * compare-and-swap, released by the destructor (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held40;
    /* +0x48: a counted reference set by the constructor by
     * compare-and-swap, released by the destructor (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held48;
};

#endif
