/* src/include/tlg_game_object016b51f0.h: the class whose vtable is at 0x016b51f0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B51F0_H
#define TLG_GAME_OBJECT016B51F0_H

#include "tlg_game_object016aed28.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b51f0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b51f0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b1ef30
 * and its complete destructor FUN_00b1f0a0), derived from Object016aed28: a
 * counted reference to a pool at +0x580. Its complete destructor gives
 * the pool up (PoolRef01343090::shutdown()), then the reference is released
 * and the base's destructor 0x83df00 runs as a tail call; FUN_00b1f250, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. The other members are not traced. */
class Object016b51f0 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator FUN_00b1ef30 after the base's 0x83dcb0: the
     * reference empty and the flags 7 (0xb1f04e, 0xb1f059) */
    Object016b51f0(const Name &name) : Object016aed28(name), LostFlags(7) {}

    virtual ~Object016b51f0();

  private:
    PoolRef01343090<Pool016b51f0> pool; /* +0x580 */
    int LostFlags;                      /* +0x588: registered */
};

/* derived name: the type of Object016b51f0, registered "LostVolume"
 * (0x590 bytes, parent Volume, FUN_008c25c0 0x8c4561) */
extern Type00503fb0 *D_5832c80;

#endif
