/* src/include/tlg_game_object016b9e38.h: the class whose vtable is at
 * 0x16b9e38 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9E38_H
#define TLG_GAME_OBJECT016B9E38_H

#include "tlg_game_object00cbdb30.h"

/* derived names: the class whose vtable is at 0x16b9e38
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d00a40),
 * registered as "Portal" (type record 0x5946de0, 0x2b0 bytes, parent
 * "OccluderVolume": regs.txt), so derived from Object00cbdb30 with no member
 * of its own. Slot 0 is its complete destructor FUN_00d00cb0, its body empty
 * (the base's destructor a tail call), slot 1 (0xd00cc0) the deleting one;
 * the destructor is the class's key function (leaf_00d00cb0.cpp). */
class Object016b9e38 : public Object00cbdb30 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d00a40 (leaf_00d00a40.cpp): the base's
     * constructor in line, then the vptr and 0.01 at +0x2a8 (0xd00c60 to
     * 0xd00c74) */
    Object016b9e38(const Name &name) : Object00cbdb30(name)
    {
        unknown2a8 = 0.01f;
    }

    virtual ~Object016b9e38();
};

#endif
