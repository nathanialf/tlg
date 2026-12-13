/* src/include/tlg_game_object016b24a0.h: the class whose vtable is at
 * 0x16b24a0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B24A0_H
#define TLG_GAME_OBJECT016B24A0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b24a0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b24a0
 * (config/vtables.derived.base.txt), derived from Object016b85e0: a counted
 * reference to a pool at +0x248. Its complete destructor FUN_00a83a60 gives
 * the pool up (PoolRef01343090::shutdown()), then the reference is released
 * and the base's destructor 0xc55550 runs as a tail call; FUN_00a83c10, slot
 * 1, is the deleting one. The destructor is the class's key function, so
 * leaf_00a83a60.cpp emits the vtable. The other members are not traced.
 * Registered as "Ai2AssistTargetLocator" (regs.txt: 0x250 bytes, parent
 * "Entity", FUN_002370b0 0x25183b); its creator FUN_00a838f0 inlines the
 * constructor after the base's 0xc55320. */
class Object016b24a0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then the four
     * fields zero (one sixteen-byte store) and the reference empty */
    Object016b24a0(const Name &name)
        : Object016b85e0(name), direction(0), action(0), part(0), trsType(0)
    {
    }

    virtual ~Object016b24a0();

  private:
    int direction;                      /* +0x238: "direction" */
    int action;                         /* +0x23c: "action" */
    int part;                           /* +0x240: "part" */
    int trsType;                        /* +0x244: "trsType" */
    PoolRef01343090<Pool016b24a0> pool; /* +0x248 */
};

extern Type00503fb0 *D_5828e10; /* derived name: the type of Object016b24a0 */

#endif
