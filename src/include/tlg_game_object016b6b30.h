/* src/include/tlg_game_object016b6b30.h: the spells' class, whose vtable is
 * at 0x16b6b30 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6B30_H
#define TLG_GAME_OBJECT016B6B30_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node0139c910.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a piece, the owner of a node at +0x128 (FUN_00a5ede0
 * restarts it with FUN_00b66bf0): 0x5b8 bytes, the stride of the 200 the
 * spells keep from +0x5d8 (FUN_00b619d0) */
struct Piece00b66bf0 { /* derived name */
    int state;         /* +0x0 */
    u8 unknown4[0x8];
    float unknownc;         /* +0xc */
    Point0139c660 position; /* +0x10 */
    u8 unknown18[0x110];
    Node0139c910 node; /* +0x128 */
    u8 unknown5a0[0x18];
};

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

    /* 0xb619d0: every piece of the lists parted (FUN_00b65b10) and the
     * lists emptied, the other lists emptied, the 200 pieces put back in
     * the free list and the fields from +0x8 given their first values
     * (leaf_00b65b10.cpp) */
    void reset(); /* derived name */

  private:
    /* +0x8 to +0x74: the first values reset() gives them */
    bool unknown8; /* +0x8 */
    u8 unknown9;
    bool unknowna; /* +0xa */
    u8 unknownb;
    int unknownc; /* +0xc */
    u8 unknown10[0x8];
    int unknown18; /* +0x18: -1 */
    u8 unknown1c[0x1c];
    /* +0x38 to +0x70: FUN_00b62340 reads the floats with vmovss, and writes
     * at +0x4c the count at +0x44 over the one at +0x48 (0xb62420) */
    float unknown38; /* +0x38 */
    float unknown3c; /* +0x3c */
    float unknown40; /* +0x40 */
    int unknown44;   /* +0x44 */
    int unknown48;   /* +0x48: 200, the pieces' count */
    float unknown4c; /* +0x4c */
    u8 unknown50[0x1c];
    float unknown6c; /* +0x6c */
    float unknown70; /* +0x70 */
    u8 unknown74[0xc];
    Array01343a80<Piece00b66bf0 *> freePieces80; /* +0x80: the pieces not in a list */
    /* +0x98: twelve lists of pieces (reset() walks them in one loop,
     * 0xb61a10 to 0xb61ae2) */
    Array01343a80<Piece00b66bf0 *> pieces98[12];
    Ref00503fb0<Object016b9108> held1b8; /* +0x1b8 */
    /* +0x1c0: sixteen arrays reset() empties one after the other */
    Array01343a80<u32> values1c0[16];
    u8 unknown340[0x298];
    Piece00b66bf0 pieces[200]; /* +0x5d8 */
    u8 unknown47d98[0x1048];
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
