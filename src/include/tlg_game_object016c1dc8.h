/* src/include/tlg_game_object016c1dc8.h: the class whose vtable is at 0x016c1dc8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1DC8_H
#define TLG_GAME_OBJECT016C1DC8_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d3040.h"
#include "tlg_game_object01367090.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x016c1dc8
 * (config/vtables.derived.base.txt, stored by FUN_0120a920 and its destructor
 * FUN_0120af30), whose destructor releases an array of reference pairs at
 * +0x1a0, a counted reference at +0x1b8 and the Object013d3040 at +0x278
 * (that class's destructor in line); the other fields are not traced. The
 * destructor is the class's key function (leaf_0120af30.cpp), so that unit
 * emits the vtable and the destructors. */
class Object016c1dc8 /* derived name */
{
  public:
    virtual ~Object016c1dc8();

  private:
    u8 unknown8[0x198];
    Array05943280<Object01367090> pairs1a0; /* +0x1a0 */
    Ref00503fb0<Object016b9108> held1b8;    /* +0x1b8 */
    u8 unknown1c0[0xb8];
    Object013d3040 values278; /* +0x278 */
};

#endif
