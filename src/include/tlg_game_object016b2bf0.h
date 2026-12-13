/* src/include/tlg_game_object016b2bf0.h: the class whose vtable is at
 * 0x16b2bf0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2BF0_H
#define TLG_GAME_OBJECT016B2BF0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b2bf0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b2bf0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a99790
 * and its complete destructor FUN_00a99900), derived from Object016b85e0: a
 * counted reference to a pool at +0x240. Its complete destructor gives
 * the pool up (PoolRef01343090::shutdown()), then the reference is released
 * and the base's destructor 0xc55550 runs as a tail call; FUN_00a99ab0, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. The other members are not traced.
 * Registered as "Ai2InstructionChildEntity" (regs.txt: 0x250 bytes,
 * parent "Entity", FUN_002370b0 0x24e217); its creator FUN_00a99790 inlines
 * the constructor after the base's 0xc55320. */
class Object016b2bf0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then 2.0 at
     * +0x238, -1 at +0x23c and the reference empty */
    Object016b2bf0(const Name &name) : Object016b85e0(name), gazeTime(2.0f), gazeSequence(-1) {}

    virtual ~Object016b2bf0();

  private:
    float gazeTime;                     /* +0x238: "gazeTime" */
    int gazeSequence;                   /* +0x23c: "gazeSequence" */
    PoolRef01343090<Pool016b2bf0> pool; /* +0x240 */
};

extern Type00503fb0 *D_5829b30; /* derived name: the type of Object016b2bf0 */

#endif
