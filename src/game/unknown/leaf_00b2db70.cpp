/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived names: the second polygon joined into the first across their shared
 * edges edgeA and edgeB, both of at most six vertices, 0xffff marking an unused entry;
 * the result is built in a buffer of twelve filled with 0xffff and its
 * first six copied back. Called from FUN_00b27350 (the tile cache's polygon
 * mesh build, inlined there) after FUN_00b2d870 (the same unit's merge
 * value, whose six-vertex form places both in the tile cache's build). All
 * names derived. */
static const unsigned short kNullIndex = 0xffff; /* derived name */
static const int kMaxVertices = 6;               /* derived name */

static int countVertices(const unsigned short *polygon) /* derived name */
{
    for (int i = 0; i < kMaxVertices; ++i)
        if (polygon[i] == kNullIndex)
            return i;
    return kMaxVertices;
}

// NONMATCHING: 79/108, 400 bytes for 402: the second copy loop's exit only. Round 1717E, one compile
// and two diagnostics: with both loops in the one form below, the unit's linked IR with the second
// loop's exit changed from `icmp slt i32 %i.next, %countB - 1` to `icmp ne` gives every instruction
// of the base through the code generator alone (i from 1 in ebx, `lea eax, [rcx + rbx]`, the
// destination's own pointer, `cmp r10d, ebx; jne`, 0xb2dcb2..0xb2dcdb): the base's second loop had
// IndVars' exit rewrite and its first (`jl`, 0xb2dcaa) had not. The rewrite is refused here in both:
// the trip count holds an smax (ScalarEvolution's HowManyLessThans, the guard `countB u> 1` does not
// imply the signed `0 < countB - 1`; InstCombine makes the guard unsigned from the count's known sign
// bit), which SCEVExpander::isHighCostExpansionHelper calls expensive. A guard still signed when
// IndVars runs gives the rewrite (isImpliedCondOperandsViaRanges). Not found: what leaves the second
// count's guard signed (or its trip count free of the smax) and not the first's. The loop written
// from 1 (`for (int i = 1; i < countB; ++i) ... second[(edgeB + i) % countB]`, round 1468D) keeps
// `jl` as well (84/108, 403 bytes) and is not the base's IR.
// Second diagnostic compile (not kept): the second loop's test unsigned (`(unsigned)i < (unsigned)(countB - 1)`)
// gives the rewrite and the base's whole loop, 105/107 at 402 bytes, with the guard `cmp r10d, 1; je` where the
// base has `cmp r10d, 2; jb` (0xb2dcac): so the base's test is the signed one, rewritten under a guard that was
// still the signed `countB > 1` when IndVars ran, and only the second loop's.
void FUN_00b2db70(unsigned short *first, unsigned short *second, int edgeA,
                  int edgeB) /* derived name */
{
    unsigned short merged[kMaxVertices * 2];

    const int countA = countVertices(first);
    const int countB = countVertices(second);

    memset(merged, 0xff, sizeof(merged));
    int count = 0;
    for (int i = 0; i < countA - 1; ++i)
        merged[count++] = first[(edgeA + 1 + i) % countA];
    for (int i = 0; i < countB - 1; ++i)
        merged[count++] = second[(edgeB + 1 + i) % countB];

    memcpy(first, merged, sizeof(unsigned short) * kMaxVertices);
}
