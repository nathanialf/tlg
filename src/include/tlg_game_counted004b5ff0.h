/* src/include/tlg_game_counted004b5ff0.h: the class of the objects the
 * append FUN_004b5ff0 takes references to, and the holder of the array
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_COUNTED004B5FF0_H
#define TLG_GAME_COUNTED004B5FF0_H

#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"

/* derived names: the object FUN_004b5760 makes an object for, one of the
 * root class's whose first own virtual (slot 5) answers whether it takes
 * one; FUN_004b5960 reads the name of the object at +0x28, the second name
 * of the component at +0x30 (or the empty name of 0x57d7890) and the flag
 * at +0x3c */
struct Source004b5760 : Object016b9108 { /* derived name */
    virtual bool slot5();                /* derived name; not traced */

    u8 unknown24[0x4];
    Object016b9108 *object28;   /* +0x28 */
    GameObjectExt *component30; /* +0x30 */
    u8 unknown38[0x4];
    bool flag3c; /* +0x3c */
};

/* derived name: the type of the object FUN_004b5760 makes
 * (`mov rsi, [0x57d7ea8]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_57d7ea8;

/* derived names: a place in two dimensions, copied whole */
struct Point004b5960 { /* derived name */
    float x;           /* +0x0 */
    float y;           /* +0x4 */
};

inline Point004b5960 operator+(Point004b5960 a, Point004b5960 b)
{
    const Point004b5960 sum = {a.x + b.x, a.y + b.y};
    return sum;
}

/* derived names: one of the root class's, made by FUN_004b5760 as an
 * object of the type at 0x57d7ea8 under the empty name (mode 1); it holds
 * the source at +0x50 and the source's answer at +0x87. Not traced
 * further. The array of references to it has its append as a function of
 * its own in the executable, FUN_004b5ff0 (leaf_004b5ff0.cpp), called from
 * 2 sites in FUN_004b5760. */
struct Counted004b5ff0 : Object016b9108 { /* derived name */
    u8 unknown24[0x2c];
    AtomicRef0045c470<Source004b5760> source50; /* +0x50 */
    /* +0x58: flags, as FUN_004b5960 reads them (`test byte [r12+0x58], 1`,
     * `test byte [r12+0x59], 1`, `shr r10b, 7`: one dword load for each
     * word, so not one run of bit-fields with +0x5c) */
    unsigned flags58;
    /* +0x5c: flags (`test r14b, 3`, `shr r14b, 1`, `test r14b, 8`) */
    unsigned flags5c;
    u8 unknown60[0x4];
    float value64; /* +0x64 */
    u8 unknown68[0x1f];
    bool taken87;          /* +0x87: the source's slot 5 */
    Point004b5960 place88; /* +0x88 */
};

typedef Array05943280<Ref00503fb0<Counted004b5ff0>> Array004b5ff0; /* derived name */

/* derived names: the object that holds the array at +0x28 and one of its
 * objects at +0x50 (FUN_004b5960 moves that one's place by 1000 on both
 * axes); the rest of it is not traced */
struct Holder004b5760 { /* derived name */
    u8 unknown0[0x28];
    Array004b5ff0 objects28; /* +0x28 */
    u8 unknown40[0x10];
    Ref00503fb0<Counted004b5ff0> current50; /* +0x50 */
};

/* derived names: what FUN_004b5960 makes of one of the holder's objects
 * (24 bytes: the two names, five flags, the place), read back by the
 * script function FUN_0046e0f0 */
struct Entry0046e0f0 {     /* derived name */
    Name name0;            /* +0x0: the name of the source's object at +0x28 */
    Name name4;            /* +0x4: the second name of the source's component */
    bool made8;            /* +0x8: always set */
    bool flag9;            /* +0x9 */
    bool flaga;            /* +0xa */
    bool flagb;            /* +0xb */
    bool flagc;            /* +0xc */
    Point004b5960 place10; /* +0x10: the object's place */
};

/* the holder's objects whose source answers its slot 5 and that are shown,
 * as entries (leaf_004b5960.cpp) */
void FUN_004b5960(Holder004b5760 *holder, Array05943280<Entry0046e0f0> *entries); /* derived name */

#endif
