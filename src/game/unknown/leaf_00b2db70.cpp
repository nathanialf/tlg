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

// NONMATCHING: the second copy loop's induction (84/108, 403 against 402 bytes, round 1468D: the loop
// written from 1 to countB as the base counts it): the base keeps i in ebx from 1 (`mov ebx, 1; lea eax,
// [rcx + rbx]`, the exit `cmp r10d, ebx; jne`) with its own destination pointer (`add r8, 2`); the build
// still rebases it to 0 with edgeB + 1 hoisted (`inc ecx`), the destination indexed by the widened count
// and the exit `jl` on i + 1 (LoopStrengthReduce's formula; four registers in the base, five here).
// Everything before it is equal.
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
    for (int i = 1; i < countB; ++i)
        merged[count++] = second[(edgeB + i) % countB];

    memcpy(first, merged, sizeof(unsigned short) * kMaxVertices);
}
