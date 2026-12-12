/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived name: the rotation multiplied on the right by another, in place
 * (the Hamilton product), not inlined at its callers (0x615c73, 0xf3f236
 * and on); each lane's terms in FUN_013439c0's order (the second's w, x,
 * y, then z) */
/* The rotation is the math library's aligned four floats (Float4A, as FUN_013439c0's and
 * FUN_0134b990's): read lane by lane, written back whole (`vmovaps [rdi]` at 0x616f21); FUN_013d95f0
 * hands it the same slot it hands FUN_0134b990 (round 1804F, model.tsv) */
NOINLINE void FUN_00616e70(Float4A *q, const Float4A *r) /* derived name */
{
    const float x = q->x * r->w + q->w * r->x - q->z * r->y + q->y * r->z;
    const float y = q->y * r->w + q->z * r->x + q->w * r->y - q->x * r->z;
    const float z = q->z * r->w - q->y * r->x + q->x * r->y + q->w * r->z;
    const float w = q->w * r->w - q->x * r->x - q->y * r->y - q->z * r->z;
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}
