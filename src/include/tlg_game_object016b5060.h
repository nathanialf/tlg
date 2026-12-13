/* src/include/tlg_game_object016b5060.h: the class whose vtable is at 0x016b5060 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B5060_H
#define TLG_GAME_OBJECT016B5060_H

#include "tlg_game_object016aed28.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b5060 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b5060
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b1ebf0
 * and its complete destructor FUN_00b1ed60), derived from Object016aed28: a
 * counted reference to a pool at +0x580. Its complete destructor gives
 * the pool up (PoolRef01343090::shutdown()), then the reference is released
 * and the base's destructor 0x83df00 runs as a tail call; FUN_00b1ef10, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. The other members are not traced. */
class Object016b5060 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator FUN_00b1ebf0 after the base's 0x83dcb0: the
     * reference empty and the duration zero (0xb1ed0e, 0xb1ed19) */
    Object016b5060(const Name &name) : Object016aed28(name), duration(0.0f) {}

    virtual ~Object016b5060();

  private:
    PoolRef01343090<Pool016b5060> pool; /* +0x580 */
    float duration;                     /* +0x588: registered */
};

/* derived name: the type of Object016b5060, registered "JumpOutVolume"
 * (0x590 bytes, parent Volume, FUN_008c25c0 0x8c4fe9) */
extern Type00503fb0 *D_5832c68;

#endif
