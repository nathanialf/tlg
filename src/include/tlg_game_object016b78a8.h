/* src/include/tlg_game_object016b78a8.h: the class whose vtable is at
 * 0x16b78a8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B78A8_H
#define TLG_GAME_OBJECT016B78A8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b78a8
 * (config/vtables.derived.base.txt; stored by FUN_00ae88e0 and
 * FUN_00bdbf80), AnimationBlend2 by its registration (0x58b6280, 0x58
 * bytes, parent BhvNode, FUN_00bdc120 0xbdcbee): the two registered BhvNode
 * references at +0x28 and +0x30, which its destructor (0xbdcda0, its row
 * named for it, D15) empties by compare-and-swap, the first first, and the
 * registered ratios at +0x38, whose elements have no destructor (only the
 * block released); the members are then destroyed last to first before the
 * base's destructor. */
class Object016b78a8 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00bdbf80: the kind zero, the references
     * and the array empty (one ymm store over +0x28 to +0x48, the owner
     * index at +0x48, the lock at +0x4c), then the body's kind 0x26 and
     * debugOutputPose zero (0xbdc0dc, 0xbdc0e4) */
    Object016b78a8(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x26;
        debugOutputPose = 0;
    }

    virtual ~Object016b78a8();

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28: registered BhvNode */
    AtomicRef0045c470<Object016b9108> held30; /* +0x30: registered BhvNode */
    Array01343a80<float> ratios;              /* +0x38: registered */
    int debugOutputPose;                      /* +0x50: registered */
};

/* derived names: the class whose vtable is at 0x16ce9b8
 * (config/vtables.derived.base.txt, stored only by its creator
 * FUN_00ae88e0), CustomAnimationPartialBlend2 by its registration
 * (0x582e8f0, 0x58 bytes, parent AnimationBlend2, FUN_005ccd60 0x5cdd75):
 * no fields of its own. */
class Object016ce9b8 : public Object016b78a8 /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae88e0: the base's stores, then the
     * vptr and the kind 0x45 (0xae8a4b, 0xae8a4e) */
    Object016ce9b8(const Name &name) : Object016b78a8(name)
    {
        kind = 0x45;
    }

    virtual ~Object016ce9b8();
};

extern Type00503fb0 *D_58b6280;
extern Type00503fb0 *D_582e8f0;

#endif
