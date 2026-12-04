/* src/include/tlg_game_object016aaee8.h: the class whose vtable is at 0x16aaee8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAEE8_H
#define TLG_GAME_OBJECT016AAEE8_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_entry00c8b0d0.h"
#include "tlg_game_object016aeab0.h"

/* derived names: the class whose vtable is at 0x16aaee8
 * (config/vtables.derived.base.txt, stored by FUN_0050c1b0 FUN_0050c410), 0x290 bytes
 * (`mov edi, 0x290` before operator new in its creator FUN_0050bae0),
 * derived from Object016aeab0: its complete destructor FUN_0050c410
 * tail-calls that class's (0x822440). Its constructor FUN_0050c1b0 is not
 * written. The destructor is the class's key function (leaf_0050c410.cpp),
 * so that unit emits the vtable. */
class Object016aaee8 : public Object016aeab0 /* derived name */
{
  public:
    Object016aaee8(const Name &name); /* FUN_0050c1b0 */
    virtual ~Object016aaee8();

  private:
    u8 unknown25c[0x4];
    Ref00503fb0<Object016b9108> held260; /* +0x260 */
    Ref00503fb0<Object016b9108> held268; /* +0x268 */
    u8 unknown270[0x8];
    /* +0x278: records made with new[] (the count in the 16-byte cookie
     * before them), freed by the destructor's body */
    Entry00c8b0d0 *entries;
    u8 unknown280[0x10];
};

#endif
