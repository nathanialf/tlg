/* src/include/tlg_game_object016b6788.h: the class whose vtable is at
 * 0x16b6788 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B6788_H
#define TLG_GAME_OBJECT016B6788_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b6788 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b6788
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b4cc10
 * and its complete destructor FUN_00b4cd70), derived from Object016b85e0:
 * a counted reference to a pool at +0x238 and two Names at +0x240 and
 * +0x244. The destructor gives the pool up (PoolRef01343090::shutdown());
 * then the Names and the reference are released, last first, and the base's destructor
 * 0xc55550 runs as a tail call. FUN_00b4cfa0, slot 1, is the deleting one.
 * Slot 10 (FUN_00b4cfc0) is the class's own, the last of the vtable. The
 * destructor is the class's key function, so leaf_00b4cd70.cpp emits the vtable.
 * The other members are not traced.
 * Registered as "SoundSourceElement" (regs.txt: 0x260 bytes, parent
 * "Entity", FUN_00a31aa0 0xa3b9f9); its creator FUN_00b4cc10 inlines the
 * constructor after the base's 0xc55320. */
class Object016b6788 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then the
     * reference and the two Names empty (one sixteen-byte store) */
    Object016b6788(const Name &name) : Object016b85e0(name) {}

    virtual ~Object016b6788();
    virtual void FUN_00b4cfc0(); /* slot 10 */

  private:
    PoolRef01343090<Pool016b6788> pool; /* +0x238 */
    Name refEntityName;                 /* +0x240: "refEntityName": the node followed */
    Name volumeName;                    /* +0x244: "volumeName" */
    u8 unknown248[0x8];
    Float4A velocity; /* +0x250: "velocity": the followed node's component's +0x130 */
};

extern Type00503fb0 *D_5833e40; /* derived name: the type of Object016b6788 */

#endif
