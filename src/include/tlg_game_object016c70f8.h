/* src/include/tlg_game_object016c70f8.h: the command of kind 13 whose
 * vtable is at 0x16c70f8 (game region; docs/TARGETS.md), moved from
 * leaf_00afd820.cpp: FUN_00afd820 makes it and EmitterInstance (FUN_00e87bb0)
 * holds one. Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C70F8_H
#define TLG_GAME_OBJECT016C70F8_H

#include "tlg_game_object01388080.h"
#include "tlg_game_object016cb7d0.h"
#include "tlg_game_part0134af20.h"

/* derived names: the class whose vtable is at 0x16c70f8
 * (config/vtables.derived.base.txt; its vptr 0x16c7108 stored at 0xafda3e
 * and 0xafdc41), a command of kind 13 of the queue, 0x30 bytes (the array
 * new's multiply by 0x30 at 0xafd9bb and its 8-byte cookie, the queue's
 * step of 0x30 at 0xafdd10): a run of members at +0x10 and their count at
 * +0x18, then 8 at +0x20 and the pair Object016cb7d0 also starts from at
 * +0x24 (the flag at 0x5946608 picks 0xc7001b or 0x5b, `cmovne` at
 * 0xafda23) and +0x28. Its destructors are the root's (slots 0 and 1 hold
 * 0x1af750 and 0x21a00, as 0x16c7068's do). The queue's push copies it
 * whole: the root's vtable and header, then this vtable and the 0x1c bytes
 * from +0x10 (0xafdd28 to 0xafdd4f). */
class Object016c70f8 : public Object016c7068 /* derived name */
{
  public:
    Object016c70f8()
        : Object016c7068(13, sizeof(Object016c70f8)), entries(0), count(0), unknown1c(0),
          unknown20(8), unknown24(D_5946608 ? 0xc7001b : 0x5b), unknown28(0)
    {
    }

    Member013455b0 *entries; /* +0x10: the first member of the run */
    int count;               /* +0x18: the members in the run */
    int unknown1c;           /* +0x1c */
    int unknown20;           /* +0x20 */
    int unknown24;           /* +0x24: the run's record's int at +0x4 */
    int unknown28;           /* +0x28: the run's record's int at +0x0 */
};

#endif
