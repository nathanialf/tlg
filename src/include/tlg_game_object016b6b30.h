/* src/include/tlg_game_object016b6b30.h: the spells' class, whose vtable is
 * at 0x16b6b30 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6B30_H
#define TLG_GAME_OBJECT016B6B30_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the spells' class, whose vtable is at 0x16b6b30
 * (config/vtables.derived.base.txt: the constructor 0xa5d530 builds the
 * member in place at +0x98 of Object016b2298 and its destructor 0xb60680
 * stores it), with no base. Its fields are typed from the destructor and
 * from that constructor's stores: the arrays (the allocator's index at +0x10
 * and the zero at +0x14 stored by the constructor) hold elements with no
 * destructor, their blocks only given back; their element types are not
 * traced. The fields from +0x8 to +0x80 and from +0x340 have no destructor
 * and are not traced. */
class Object016b6b30 /* derived name */
{
  public:
    virtual ~Object016b6b30(); /* 0xb60680, its row named after it (D15) */

    /* called first by the destructor and by Object016b2298's: it stops the
     * spells; not traced */
    void FUN_00b611a0(); /* derived name */

    /* 0xb61f90: the guide's entry of the name at +0x48e00 counted down and
     * hidden, "SpellSystem" faded out, the name let go (leaf_00b61f90.cpp) */
    void finishGuide(); /* derived name */

    /* 0xb62150: the guide's entry the held object at +0x48e10 names (its
     * name at +0x94) shown when it has a count, the name kept at +0x48e00
     * and "SpellSystem" taken out of the guide's fade (leaf_00b62150.cpp) */
    void startGuide(); /* derived name */

  private:
    u8 unknown8[0x78];
    Array01343a80<u32> values80;         /* +0x80 */
    Array01343a80<u32> values98;         /* +0x98 */
    Array01343a80<u32> valuesb0;         /* +0xb0 */
    Array01343a80<u32> valuesc8;         /* +0xc8 */
    Array01343a80<u32> valuese0;         /* +0xe0 */
    Array01343a80<u32> valuesf8;         /* +0xf8 */
    Array01343a80<u32> values110;        /* +0x110 */
    Array01343a80<u32> values128;        /* +0x128 */
    Array01343a80<u32> values140;        /* +0x140 */
    Array01343a80<u32> values158;        /* +0x158 */
    Array01343a80<u32> values170;        /* +0x170 */
    Array01343a80<u32> values188;        /* +0x188 */
    Array01343a80<u32> values1a0;        /* +0x1a0 */
    Ref00503fb0<Object016b9108> held1b8; /* +0x1b8 */
    Array01343a80<u32> values1c0;        /* +0x1c0 */
    Array01343a80<u32> values1d8;        /* +0x1d8 */
    Array01343a80<u32> values1f0;        /* +0x1f0 */
    Array01343a80<u32> values208;        /* +0x208 */
    Array01343a80<u32> values220;        /* +0x220 */
    Array01343a80<u32> values238;        /* +0x238 */
    Array01343a80<u32> values250;        /* +0x250 */
    Array01343a80<u32> values268;        /* +0x268 */
    Array01343a80<u32> values280;        /* +0x280 */
    Array01343a80<u32> values298;        /* +0x298 */
    Array01343a80<u32> values2b0;        /* +0x2b0 */
    Array01343a80<u32> values2c8;        /* +0x2c8 */
    Array01343a80<u32> values2e0;        /* +0x2e0 */
    Array01343a80<u32> values2f8;        /* +0x2f8 */
    Array01343a80<u32> values310;        /* +0x310 */
    Array01343a80<u32> values328;        /* +0x328 */
    u8 unknown340[0x48aa0];
    Ref00503fb0<Object016b9108> held48de0; /* +0x48de0 */
    Ref00503fb0<Object016b9108> held48de8; /* +0x48de8 */
    Ref00503fb0<Object016b9108> held48df0; /* +0x48df0 */
    u8 unknown48df8[0x8];
    Name name48e00; /* +0x48e00 */
    u8 unknown48e04[0x4];
    Name name48e08; /* +0x48e08 */
    u8 unknown48e0c[0x4];
    Ref00503fb0<Object016b9108> held48e10; /* +0x48e10 */
    Ref00503fb0<Object016b9108> held48e18; /* +0x48e18 */
};

#endif
