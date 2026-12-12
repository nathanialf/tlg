/* src/include/tlg_game_object016aecc8.h: the class whose vtable is at 0x16aecc8
 * (game region; docs/TARGETS.md). Every name here is derived but the field
 * names the type registers. */
#ifndef TLG_GAME_OBJECT016AECC8_H
#define TLG_GAME_OBJECT016AECC8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0082f900.h"

/* derived names: the class whose vtable is at 0x16aecc8
 * (config/vtables.derived.base.txt, stored by FUN_0083cf60 FUN_01370850), 0xa0 bytes
 * (`mov edi, 0xa0` before operator new in its creator FUN_0083ce00),
 * derived from Object0082f900 (tlg_game_object0082f900.h: the constructor
 * holds that class's in line, the fields +0x28 to +0x40 and the mark at
 * +0x16, as FUN_0082f780 does). Its fields are traced where the constructor
 * (leaf_0083cf60.cpp) sets them and the destructor 0x1370850 (leaf_01370840.cpp)
 * tears them down: an array of counted references at +0x50, a counted
 * reference another thread may replace at +0x68, an array of names at
 * +0x70 and an array of 4-byte values at +0x88. Its type registers as
 * "MaterialLightExt" (FUN_001bd010 0x1c99c2: the parent TimerExt, the size
 * 0xa0): the names of +0x48, +0x4c, +0x68, +0x70 and +0x88 are the
 * registration's (facts); +0x4c registers as a float. */
class Object016aecc8 : public Object0082f900 /* derived name */
{
  public:
    Object016aecc8(const Name &name); /* 0x83cf60, its row named after it (D15) */
    virtual ~Object016aecc8();

  private:
    int actionType;                                          /* +0x48 */
    float intensityMax;                                      /* +0x4c */
    Array01343a80<Ref00503fb0<Object016b9108>> references50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> MaterialDefinition;    /* +0x68 */
    Array01343a80<Name> elevator_assets;                     /* +0x70 */
    Array01343a80<int> elevator_points;                      /* +0x88 */
};

#endif
