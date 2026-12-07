/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* derived names: a record of 0x6e0 bytes of the array at +0x320 of the
 * object FUN_00d34e50 fills (`imul r12, rax, 0x6e0`, the count at
 * +0x1bb20 raised), reset before it is filled: a pointer, a transform
 * (four rows), a counted reference at +0x140, fourteen arrays from +0x198
 * and the blocks at +0x340 and +0x5d0. The fields' meaning is not traced. */
struct Record00d31540 { /* derived name */
    void reset();       /* derived name */

    void *unknown0; /* +0x0 */
    u8 unknown8[0x8];
    Vec4 transform[4]; /* +0x10 */
    u8 unknown50[0xe8];
    void *unknown138;                    /* +0x138 */
    Ref00503fb0<Object016b9108> held140; /* +0x140 */
    u8 unknown148[0x48];
    int unknown190; /* +0x190 */
    u8 unknown194[0x4];
    Array05943280<u32> lists[14]; /* +0x198 */
    void *unknown2e8[5];          /* +0x2e8 */
    int unknown310;               /* +0x310 */
    int unknown314;               /* +0x314 */
    int unknown318;               /* +0x318 */
    int unknown31c;               /* +0x31c */
    int unknown320;               /* +0x320 */
    u8 unknown324[0x4];
    void *unknown328[2]; /* +0x328 */
    u8 unknown338[0x8];
    u8 block340[0x278]; /* +0x340 */
    int unknown5b8;     /* +0x5b8 */
    int unknown5bc;     /* +0x5bc */
    s8 unknown5c0;      /* +0x5c0 */
    u8 unknown5c1[0x3];
    int unknown5c4;     /* +0x5c4 */
    int unknown5c8;     /* +0x5c8 */
    int unknown5cc;     /* +0x5cc */
    u8 block5d0[0x100]; /* +0x5d0 */
    int unknown6d0;     /* +0x6d0 */
};

/* derived names: every field back to its empty value, the transform the
 * identity */
// NONMATCHING: 1 compile, 609 bytes against 679. The order is the base's to the reference's release
// and the arrays. Left: the identity's rows are 16-byte constants in the base (`vmovaps xmm0, [rip]`,
// here `vmovss` of the one lane); the ints at +0x5c4 to +0x5cc stay stores of their own in the base
// where they join the memset at +0x5d0 here, and +0x2e8 to +0x31c is stored field by field in the base
// (two 16-byte zeros, four -1 ints, a zero quadword) where it merges here: the record's layout there is
// not the one modelled.
void Record00d31540::reset()
{
    unknown0 = 0;
    unknown328[0] = 0;
    unknown328[1] = 0;
    unknown190 = 0;
    memset(block340, 0, sizeof(block340));
    transform[0] = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
    transform[1] = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    transform[2] = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    transform[3] = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    unknown138 = 0;
    held140.clear();
    for (int i = 0; i < 14; ++i)
        lists[i].removeAll();
    for (int i = 0; i < 5; ++i)
        unknown2e8[i] = 0;
    unknown310 = -1;
    unknown314 = -1;
    unknown318 = -1;
    unknown31c = -1;
    unknown320 = 0;
    unknown5b8 = 0;
    unknown5bc = -1;
    unknown5c0 = -1;
    unknown5c4 = 0;
    unknown5c8 = 0;
    unknown5cc = 0;
    memset(block5d0, 0, sizeof(block5d0));
    unknown6d0 = 0;
}
