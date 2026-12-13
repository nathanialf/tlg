/* src/include/tlg_game_object016aaff8.h: the class whose vtable is at
 * 0x16aaff8 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016AAFF8_H
#define TLG_GAME_OBJECT016AAFF8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016aaff8 : public Object016a76f8
{
};

/* derived names: the class whose vtable is at 0x16aaff8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_0050bda0,
 * which calls Object016b85e0's): a scene node with a reference to a pool at
 * +0x240 and a Name at +0x24c. Its complete destructor 0x510360 is the key
 * function. The rest is not traced.
 * Registered as "AiSpActDebugPlayButton" (regs.txt: 0x260 bytes, parent
 * "Entity", FUN_0050cb90 0x50ff88); its creator FUN_0050bda0 inlines the
 * constructor after the base's 0xc55320. */
class Object016aaff8 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the fields zero,
     * bit 0 of +0x16 set, then its pool made (FUN_002054d0 with 0) and bit 1
     * of the pool's flags cleared (0x50bf01) */
    Object016aaff8(const Name &name)
        : Object016b85e0(name), dirType(0), flags(0), dispErrorElapsedTime(0.0f)
    {
        flags16 |= 1;
        pool.make(this, 0);
        pool.get()->flags &= ~2;
    }

    virtual ~Object016aaff8();

  private:
    int dirType; /* +0x238: "dirType" */
    u8 unknown23c[0x4];
    PoolRef01343090<Pool016aaff8> pool; /* +0x240 */
    unsigned flags;                     /* +0x248: "flags" */
    Name playErrorActName;              /* +0x24c: "playErrorActName" */
    float dispErrorElapsedTime;         /* +0x250: "dispErrorElapsedTime" */
    u8 unknown254[0xc];
};

extern Type00503fb0 *D_57da760; /* derived name: the type of Object016aaff8 */

#endif
