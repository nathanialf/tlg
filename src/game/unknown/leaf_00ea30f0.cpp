/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_hit00ea2e80.h"
#include "tlg_game_result00eac420.h"

struct Object00ea30f0 { /* derived name */
    Point00ea30f0 unknown0;
    Point00ea30f0 unknown10;
    float unknown20; /* the hit's fraction */
    int unknown24;
    Key00ea30f0 key;                             /* +0x28 */
    AtomicRef0045c470<Counted00c14bc0> resource; /* +0x38 */
};

void FUN_00eac420(Result00eac420 *result, Key00ea30f0 *key, const hknpBody *body,
                  int unknown); /* derived name */

/* derived name: the object set from a closest hit (its collector, as
 * FUN_00e9b430 and FUN_00e9e360 build it on the stack: hasHit at +0x80 tested
 * before the call, 0xe9b99d) and the body the hit names: the resource of the
 * body's user data held, the hit's normal, its fraction, the resource's key,
 * the hit's position, then FUN_00eac420's word at +0x24; nothing for a body
 * without user data */
// NONMATCHING: single-unit 12/132, 541 bytes against 535 (the same over the Havok types, round 1818D): every instruction is the base's but the registers
// across the release: the base forms the entry's address (`add r8, rax`) before the exchange loop and keeps the
// description in r15, the build keeps the entry's offset in r14 and adds it after the release, the description
// spilled (round 1144B)
void FUN_00ea30f0(Object00ea30f0 *self, const hknpBody *bodies,
                  const hknpClosestHitCollector *collector)
{
    const hknpCollisionResult &hit = collector->hit;
    const hknpBody *body = &bodies[int(hit.hitBodyInfo.bodyId.value)];
    if (Holder00ea30f0 *holder = reinterpret_cast<Holder00ea30f0 *>(body->userData)) {
        Resource00ea30f0 *resource = holder->resource;
        self->resource.set(resource);
        self->unknown10.set(hit.normal.quad);
        self->unknown20 = hit.fraction;
        self->key = resource->key();
        self->unknown0.set(hit.position.quad);
        Result00eac420 result;
        FUN_00eac420(&result, &self->key, body, hit.hitBodyInfo.shapeKey);
        self->unknown24 = result.unknown10;
    }
}

/* derived name: FUN_00ea30f0's twin for the larger object: the resource of
 * the hit body's user data held, the hit's normal and fraction, the
 * resource's key, then FUN_00eac420's word, its +0x8 and, when the word is
 * not negative, its three points */
// NONMATCHING: 628 bytes for 621, single-unit (round 1485E, 4 compiles; the same over the
// Havok types, round 1818D): FUN_00ea30f0's residual: the base forms
// the entry's address (`add r8, rax`) before the exchange loop and keeps the description in r15; the build keeps
// the entry's offset in r14, adds it after the release (MachineSink to the block after it) and spills the
// description. The key's two words read before the format (written first in key()) are the base's.
void FUN_00ea2e80(Object00ea2e80 *self, const hknpBody *bodies,
                  const hknpClosestHitCollector *collector)
{
    const hknpCollisionResult &hit = collector->hit;
    if (Holder00ea30f0 *holder = reinterpret_cast<Holder00ea30f0 *>(
            bodies[int(hit.hitBodyInfo.bodyId.value)].userData)) {
        const hknpBody *body = &bodies[int(hit.hitBodyInfo.bodyId.value)];
        Resource00ea30f0 *resource = holder->resource;
        self->resource.set(resource);
        self->normal.set(hit.normal.quad);
        self->fraction = hit.fraction;
        self->key = resource->key();
        Result00eac420 result;
        FUN_00eac420(&result, &self->key, body, hit.hitBodyInfo.shapeKey);
        self->unknown14 = result.unknown10;
        self->unknown60 = result.head.unknown8;
        if (result.unknown10 >= 0) {
            self->unknown20.set(result.unknown20);
            self->unknown30.set(result.unknown30);
            self->unknown40.set(result.unknown40);
        }
    }
}
