/* src/include/tlg_game_object016a80b0.h: the class whose vtable is at 0x16a80b0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A80B0_H
#define TLG_GAME_OBJECT016A80B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the class of the objects the array at +0x258 of
 * Object016a80b0 holds, over the root (not traced). The array at +0x240
 * holds plain references to the root: the destructor tears it down through
 * the shared 0x134f620 (tlg_game_object0134f620.h), where the one at +0x258,
 * an instantiation of its own, is inlined */
class Item016a80b0_258 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a80b0
 * (config/vtables.derived.base.txt, stored by FUN_002bfd90 FUN_002bff40), 0x270 bytes
 * (`mov edi, 0x270` before operator new in its creator FUN_002bfc20),
 * derived from Object016b85e0 (the constructor calls 0xc55320 first). The
 * type registration (before the creator's address is stored) names three
 * references, at +0x238 "Ai2VolumeSensors", +0x240 "Ai2VolumeObject" and
 * +0x258 "Ai2PathSpaceCheckParam"; the last two are arrays (each with its
 * owner index). The constructor FUN_002bfd90 is in leaf_002bfd90.cpp; the
 * complete destructor FUN_002bff40 (leaf_002bff40.cpp, the class's key
 * function, so that file emits the vtable) empties the reference and the
 * two arrays, then the members' destructors run last first and the base's
 * as a tail call; FUN_002c0400, slot 1, is the deleting one. */
class Object016a80b0 : public Object016b85e0 /* derived name */
{
  public:
    Object016a80b0(const Name &name); /* 0x2bfd90, its row named after it (D15) */
    virtual ~Object016a80b0();

  private:
    /* +0x238: set by compare-and-swap to the object the constructor makes */
    AtomicRef0045c470<Object016b9108> held238;
    Array01343a80<Ref00503fb0<Object016b9108>> array240;   /* +0x240 */
    Array01343a80<Ref00503fb0<Item016a80b0_258>> array258; /* +0x258 */
};

#endif
