/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the product of two rotations (x, y, z, then w), first then
 * second, written to its first argument (1,442 calls). The four lanes are
 * built in one Float4 before the store, each read once; under fast-math
 * Reassociate orders each lane's sum by the rank of its first read
 * (first.x, second.w, first.w, second.x, first.z, second.y, first.y,
 * second.z: the order lane x reads them), so the four terms that take the
 * second's z come last and the vectorizer packs them into one vector
 * product, an add and a subtract blended. Its arguments are the lanes of
 * four floats (round 1926C, from the base's bytes): its own store is
 * unaligned (`vmovups [rdi]`, 0x1343a71), while its callers pass both
 * 16-byte aligned vectors (FUN_007786b0 passes +0xb90 of its +0x68 object,
 * which it stores with `vmovaps` at 0x7786e5, as the second at 0x778821) and
 * four-byte aligned ones (FUN_01114f30 passes a record's rotation at
 * 0x112265c, the record read by `vmovups` at 0x11226ef): neither a Float4
 * nor a Float4A: the four floats of either, taken untyped, as its callers
 * pass both (a `float *` through `&v.x` changes their code: FUN_00764ff0's
 * two `lea` swap, round 1926C). */
/* Round 1926C: one signature through the tree. Before it (FINISHING rule 6): with one signature
 * the link inlines it into 13 rowed callers where the base calls it, and 2 drafts (round 513D:
 * cause not found; not its address range, its callers' count, its cost or its unit: a single
 * block, cost 135 to 175 under the link's threshold of 393 with its bonuses, and with it outside
 * the module every row holds). Measured round 1632D: the definition's type is Float4 (its store
 * `vmovups [rdi]` at 0x1343a71; the callers' operands are aligned frame slots either way: Float4A
 * copies by `vmovaps` at 0xc098aa, 4-byte lane stores at 0xd108de and 0xfd92f1). One signature
 * through the module (the definition probed as Float4A, taken back) inlines it into 21 matched
 * rows (FUN_004e6d40, FUN_00764ff0, FUN_00773d80, FUN_00777b10, FUN_00778c40, FUN_0077bac0,
 * FUN_0077c5a0, FUN_00790150, FUN_007950a0, FUN_00799350, FUN_0079c560, FUN_0079d4a0, FUN_007a0710,
 * FUN_007a96f0, FUN_00c09610, FUN_013eb0a0, FUN_013eb510, FUN_013eb6f0, FUN_01480ed0, FUN_01481320,
 * FUN_01481470), each a `call 0x13439c0` in the base: a function the base keeps out of line (class
 * K). The two callers declaring it Float4 (FUN_00d10760, FUN_00fd91a0) inline it in the module
 * today (879 and 1666 bytes; 686 and 1534 out of line; the base 700 and 695). */
NOINLINE void FUN_013439c0(void *product, const void *first, const void *second) /* derived name */
{
    const float *a = static_cast<const float *>(first);
    const float *b = static_cast<const float *>(second);
    const float x = a[0] * b[3] + a[3] * b[0] - a[2] * b[1] + a[1] * b[2];
    const float y = a[1] * b[3] + a[2] * b[0] + a[3] * b[1] - a[0] * b[2];
    const float z = a[2] * b[3] - a[1] * b[0] + a[0] * b[1] + a[3] * b[2];
    const float w = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    float *out = static_cast<float *>(product);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
