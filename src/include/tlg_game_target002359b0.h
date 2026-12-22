/* src/include/tlg_game_target002359b0.h: the counted object FUN_002359b0
 * sets (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TARGET002359B0_H
#define TLG_GAME_TARGET002359B0_H

#include "tlg_types.h"
#include "tlg_game_float2.h"
#include "tlg_game_object016b9108.h"

/* derived names: two words copied together (`mov rcx, [r15]; mov [rax+0x24],
 * rcx` at 0x235a56) */
struct Pair002359b0 { /* derived name */
    int first;
    int second;
};

/* derived name: the object at +0x90 of the control: a "CondorTailLight" (the
 * registration at 0x25e93d: 0x40 bytes under the root class; the field names
 * in quotes are its). The shift time is one record of kind 5, two floats
 * (the constant at 0x1527220), and is stored whole: the light is read once
 * for both (0x235a5d) */
class Record002359b0 : public Object016b9108 /* derived name */
{
  public:
    Pair002359b0 color;       /* +0x24: "color" */
    int materialParam;        /* +0x2c: "materialParam"; not read here, its type not traced */
    Float2 colorShiftTime;    /* +0x30: "colorShiftTime" */
    Float2 materialShiftTime; /* +0x38: "materialShiftTime" */
};

/* derived names: the object Object016aad98 holds at +0x128 and the condor
 * (Object016a8430) at +0x760; counted (the condor holds it by a counted
 * reference). A game object: Object016aad98's constructor makes it by its
 * type (FUN_00cbc5a0) as its "CondorTailLightControl" (the type
 * registration's name of +0x128). FUN_002359b0 sets its record at +0x90 and its state at +0x24
 * to 2. Its class is not traced further. */
class Target002359b0 : public Object016b9108 /* derived name */
{
  public:
    int state; /* +0x24 */
    u8 unknown28[0x68];
    Record002359b0 *record; /* +0x90 */
};

#endif
