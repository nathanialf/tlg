/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_record01361d60.h"
#include "tlg_game_slot013672d0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_006dbd70 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca367[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5814dc0(D_15cb5dd, false);
Name D_5814dc4(D_15cb5e6, false);
Name D_5814cb0(D_15ca367, false);

/* derived names: the member at +0x1c0 of the object FUN_01367690 resets
 * (leaf_01367690.cpp, which only declares it): five vectors at +0x0, a
 * vector at +0x80, two Names, a counted reference at +0xa0 and plain
 * fields between. The vectors are this file's VECTOR_W, each copied whole
 * as plain floats and stored lane by lane (two 64-bit loads, then four
 * 32-bit stores, read again for each vector). The fields' meaning is not
 * traced. */
struct Member01367690 { /* derived name */
    Float4 unknown0;    /* +0x0 */
    Float4 unknown10;   /* +0x10 */
    Float4 unknown20;   /* +0x20 */
    Float4 unknown30;   /* +0x30 */
    Float4 unknown40;   /* +0x40 */
    void *unknown50;    /* +0x50 */
    int unknown58;      /* +0x58 */
    Name name5c;        /* +0x5c */
    /* +0x60 to +0x7c: one 32-byte store of a constant (0, then six
     * FLT_MAX, then 0) */
    float unknown60;
    float unknown64[6];
    float unknown7c;
    Float4 unknown80;                              /* +0x80 */
    Name name90;                                   /* +0x90 */
    float unknown94;                               /* +0x94 */
    void *unknown98;                               /* +0x98 */
    AtomicRef0045c470<Object016b9108> referencea0; /* +0xa0 */
    void *unknowna8;                               /* +0xa8 */
    void *unknownb0;                               /* +0xb0 */
    void *unknownb8;                               /* +0xb8 */
};

/* derived name: FUN_013618c0, the member reset in field order: the
 * vectors set to VECTOR_W, the Names released (each only when set:
 * `test rax, rax; je` over the release and the clear), the reference
 * emptied by compare-and-swap and dropped */
void FUN_013618c0(Member01367690 *member) /* derived name */
{
    member->unknown0 = VECTOR_W;
    member->unknown10 = VECTOR_W;
    member->unknown20 = VECTOR_W;
    member->unknown30 = VECTOR_W;
    member->unknown40 = VECTOR_W;
    member->unknown50 = 0;
    member->unknown58 = -1;
    member->name5c.release();
    member->unknown60 = 0.0f;
    for (int i = 0; i < 6; ++i)
        member->unknown64[i] = FLT_MAX;
    member->unknown7c = 0.0f;
    member->unknown80 = VECTOR_W;
    member->name90.release();
    member->unknown94 = FLT_MAX;
    member->unknown98 = 0;
    member->referencea0.clear();
    member->unknowna8 = 0;
    member->unknownb0 = 0;
    member->unknownb8 = 0;
}

/* derived name: FUN_01361760, the reset of one of Object013672d0's seven
 * records (tlg_game_slot013672d0.h), in field order: the vectors set to
 * VECTOR_W, the plain fields, the name released, then the floats */
// NONMATCHING: 282 bytes against 349 single-unit (round 1014S, one
// compile): the memsets at +0x8c and +0xa4 (20 bytes, +0xb4 taken in), the
// DAG's i64 pair at +0x9c and the v4f32 (1, 0, 0, 0) at +0x58 are the
// base's; SLP vectorises the literal FLT_MAX runs (+0x30..+0x3c one xmm,
// +0x6c..+0x88 one ymm) where the base keeps eleven dword stores: their
// values were not constants of one type at the unit stage (an external
// constant folded by the link, or {float, int, int} records at +0x6c), not
// measured.
void Slot013672d0::FUN_01361760()
{
    unknown0 = VECTOR_W;
    unknown10 = VECTOR_W;
    unknown20 = VECTOR_W;
    unknown30 = 0.0f;
    for (int i = 0; i < 4; ++i)
        unknown34[i] = FLT_MAX;
    unknown44 = 0.0f;
    unknown48 = -1;
    unknown50 = 0;
    unknown58 = Float4(1.0f, 0.0f, 0.0f, 0.0f);
    name68.release();
    unknown6c = FLT_MAX;
    unknown70 = 0.0f;
    unknown74 = 0.0f;
    unknown78 = FLT_MAX;
    unknown7c = 0.0f;
    unknown80 = 0.0f;
    unknown84 = FLT_MAX;
    unknown88 = FLT_MAX;
    for (int i = 0; i < 4; ++i)
        unknown8c[i] = 0.0f;
    unknown9c = FLT_MAX;
    unknowna0 = FLT_MAX;
    for (int i = 0; i < 4; ++i)
        unknowna4[i] = 0.0f;
    unknownb4 = 0;
}

/* derived name: the record emptied, its points this file's VECTOR_W and its
 * pairs set */
void Record01364660::reset()
{
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = 0;
    point20 = VECTOR_W;
    point30 = VECTOR_W;
    point40 = VECTOR_W;
    unknown50 = 0;
    held58.clear();
    name60.release();
    pair64 = Pair01364660(-1, -1);
    unknown90 = 0;
    unknown6c = -1;
    unknown70 = 0;
    point80 = VECTOR_W;
    pair94 = Pair01364660(0, -1);
    unknown9c = 0;
    unknowna0 = 0;
}

/* derived name: the record emptied, its points this file's VECTOR_W and its
 * distances the largest float */
// NONMATCHING: 240/250, size equal (round 2064C, moved here for VECTOR_W: no change): the base
// stores +0x68/+0x6c as one 8-byte constant (0x1361fa0) between the single dwords +0x64 and +0x70;
// this build stores four dwords. With every f32 constant turned to i32 by visitSTORE before the
// merge, +0x6c is never a sequence end (its user the store at +0x70). An i64 store of the pair at
// the IR would give the base (the walk from +0x70 stops at another width); a temporary assigned
// (`pair68 = Pair01361d60(...)`) is split by SROA and gave one 16-byte store from +0x64 (140/250).
// Lead: the form that keeps the pair one 8-byte value in the IR (stage-1 dump of this function).
void Record01361d60::reset()
{
    unknown0 = 0;
    held8.clear();
    held10.clear();
    held18.clear();
    point20 = VECTOR_W;
    pair30.set(FLT_MAX, 0.0f);
    point40 = VECTOR_W;
    for (int i = 0; i < 4; ++i)
        extent50[i] = FLT_MAX;
    distance60 = FLT_MAX;
    unknown64 = 0;
    pair68.set(0.0f, FLT_MAX);
    unknown70 = 0;
    point80 = VECTOR_W;
    point90 = VECTOR_W;
    pointa0 = VECTOR_W;
    pointb0 = VECTOR_W;
    pointc0 = VECTOR_W;
    distanced0 = FLT_MAX;
    for (int i = 0; i < 8; ++i)
        unknownd4[i] = 0.0f;
    unknown104 = 0;
    unknown10c = 0;
    name108.release();
    held110.clear();
    distance118 = FLT_MAX;
    indices11c = Indices01361d60(0, -1);
}
