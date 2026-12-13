/* src/include/tlg_game_object016b1d98.h: the class whose vtable is at
 * 0x16b1d98 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1D98_H
#define TLG_GAME_OBJECT016B1D98_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b1d98 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b1d98
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a2f660
 * and its complete destructor FUN_00a2f810), derived from Object016b85e0
 * and the link Base016d2068 at +0x238 (FUN_00a51450 puts the object in its
 * list through it: `lea rax, [rdi+0x238]` at 0xa515b5,
 * `add rax, -0x238` at 0xa515cb): a counted reference
 * to a pool at +0x248, a mode at +0x258 and a counted reference at +0x270.
 * The destructor gives the pool up (PoolRef01343090::shutdown()); then the
 * references are released, last first, and the base's destructor 0xc55550
 * runs as a tail call. FUN_00a2fa40, slot 1, is the deleting one. The
 * destructor is the class's key function, so leaf_00a2f810.cpp emits the
 * vtable. The other members are not traced. */
class Object016b1d98 : public Object016b85e0, public Base016d2068 /* derived name */
{
  public:
    virtual ~Object016b1d98();
    /* slot 8, FUN_00a2fa60: in place of the base's empty body */
    virtual void slot8();

  private:
    PoolRef01343090<Pool016b1d98> pool; /* +0x248 */
    u8 unknown250[0x8];
    int mode258; /* +0x258: 1 for a node that keeps a named component (slot 8) */
    u8 unknown25c[0x14];
    Ref00503fb0<Object016b9108> held270; /* +0x270 */
};

#endif
