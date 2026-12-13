/* src/include/tlg_game_object016b6020.h: the class whose vtable is at 0x016b6020 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016B6020_H
#define TLG_GAME_OBJECT016B6020_H

#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b9108.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b6020 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b6020
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b444d0 and its
 * complete destructor FUN_00b44650), derived from Object016b9108: a
 * counted reference at +0x28 and a counted reference to a pool at +0x38.
 * The destructor gives the pool up (PoolRef01343090::shutdown()); then the
 * references are released, last first, and the base's destructor is
 * inlined (its vptr store, then the two names). FUN_00b448e0, slot 1, is
 * the deleting one. The destructor is the class's key function, so that
 * file (leaf_00b44650.cpp) emits the vtable. PABoneChecker by its
 * registration (0x58336c0: 0x40 bytes, FUN_009c42e0 0x9eec16): the
 * registered Entity, flags and DebugGeometry. */
class Object016b6020 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b444d0: the vptr, the reference null,
     * the flags zero, the pool's reference null, then a pool made for no
     * parent (`call 0x2054d0` at 0xb4460a) */
    Object016b6020(const Name &name) : Object016b9108(name), flags(0)
    {
        pool.make(0, 0);
    }

    virtual ~Object016b6020();

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> held28; /* +0x28: registered Entity */
    u32 flags;                          /* +0x30: registered */
    u8 unknown34[0x4];
    PoolRef01343090<Pool016b6020> pool; /* +0x38: registered DebugGeometry */
};

extern Type00503fb0 *D_58336c0;

#endif
