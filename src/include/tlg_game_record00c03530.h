/* src/include/tlg_game_record00c03530.h: the 'XFOC' walker FUN_00c024a0 and
 * FUN_00c03090 build on their stacks, its constructor out of line in its own
 * unit (leaf_00c03530.cpp) (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_RECORD00C03530_H
#define TLG_GAME_RECORD00C03530_H

#include "tlg_device_thunk.h"
#include "tlg_game_array01343a80.h"

/* derived names: the 'XFOC' owner FUN_00c03530 builds in place: an owner
 * (tlg_device_thunk.h) with no list, the source at +0x18, the handlers at
 * +0x48 and the device at +0xf0 from its arguments, then a list of 64
 * pointers made room for (+0xf8): the nodes its handlers have handed on
 * (FUN_00c65330 and its two siblings read it as NodesOwner583950's).
 * FUN_00c024a0 and FUN_00c03090 build one on their stacks. */
struct Record00c03530 : DeviceOwner583950 /* derived name */
{
    Record00c03530(void *source, Device583950 *target, Handler583950 *callbacks);

    Array01343a80<void *> list; /* +0xf8 */
};

#endif
