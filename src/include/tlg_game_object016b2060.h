/* src/include/tlg_game_object016b2060.h: the class whose vtable is at
 * 0x16b2060 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2060_H
#define TLG_GAME_OBJECT016B2060_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b2060 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b2060
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a52b70
 * and its complete destructor FUN_00a52ce0), derived from Object016b85e0:
 * a counted reference to a pool at +0x250. Slots 2 to 7 are the base's;
 * this class's slots 8 and 9 (the empty body at 0x1af750 in the base) are
 * FUN_00a52f40 and FUN_00a53160, and it adds slots 10 and 11. The destructor gives the pool up
 * (PoolRef01343090::shutdown()) and calls slot 9 through the vtable; then
 * the reference is released and the base's destructor 0xc55550 runs as a
 * tail call. FUN_00a52ea0, slot 1, is the deleting one. The destructor is
 * the class's key function, so leaf_00a52ce0.cpp emits the vtable. The other
 * members are not traced.
 * Registered as "SoundLocator" (regs.txt: 0x260 bytes, parent "Entity",
 * FUN_00a31aa0 0xa340a5); its creator FUN_00a52b70 inlines the constructor
 * after the base's 0xc55320. */
class Object016b2060 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then +0x238 to
     * +0x248 zero (one sixteen-byte store), the byte at +0x248 zero and the
     * reference empty */
    Object016b2060(const Name &name)
        : Object016b85e0(name), unknown238(0), unknown23c(0), unknown240(0), unknown244(0),
          unknown248(0)
    {
    }

    virtual ~Object016b2060();
    virtual void slot8();  /* derived name; FUN_00a52f40, not traced */
    virtual void slot9();  /* derived name; FUN_00a53160, not traced */
    virtual void slot10(); /* derived name; FUN_00a52f30 (an empty body), not traced */
    virtual void slot11(); /* derived name; FUN_00a52ec0 */

  private:
    int unknown238; /* +0x238: 0 from the constructor; not traced */
    int unknown23c; /* +0x23c: 0 from the constructor; not traced */
    int unknown240; /* +0x240: 0 from the constructor; not traced */
    int unknown244; /* +0x244: 0 from the constructor; not traced */
    u8 unknown248;  /* +0x248: 0 from the constructor; not traced */
    u8 unknown249[0x7];
    PoolRef01343090<Pool016b2060> pool; /* +0x250 */
};

extern Type00503fb0 *D_5827d08; /* derived name: the type of Object016b2060 */

#endif
