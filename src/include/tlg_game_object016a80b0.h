/* src/include/tlg_game_object016a80b0.h: the class whose vtable is at 0x16a80b0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A80B0_H
#define TLG_GAME_OBJECT016A80B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the classes of the objects the two arrays of
 * Object016a80b0 hold, each over the root (not traced) */
class Item016a80b0_240 : public Object016b9108 /* derived name */
{
};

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
 * destructor FUN_002bff40 is not written. */
class Object016a80b0 : public Object016b85e0 /* derived name */
{
  public:
    Object016a80b0(const Name &name); /* 0x2bfd90, its row named after it (D15) */
    virtual ~Object016a80b0();

  private:
    /* +0x238: set by compare-and-swap to the object the constructor makes */
    AtomicRef0045c470<Object016b9108> held238;
    Array01343a80<Ref00503fb0<Item016a80b0_240>> array240; /* +0x240 */
    Array01343a80<Ref00503fb0<Item016a80b0_258>> array258; /* +0x258 */
};

#endif
