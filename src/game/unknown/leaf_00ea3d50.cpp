/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_hit00ea2e80.h"
#include "tlg_game_result00eac420.h"

void FUN_00eac420(Result00eac420 *result, Key00ea30f0 *key, const hknpBody *body,
                  int unknown); /* derived name */

/* derived name: every hit of a query added to the locked array as
 * FUN_00ea2e80 sets one (callers FUN_00e9cd60, FUN_00e9e360 and
 * FUN_00ea3310, each with the world and the all-hits collector's hits): the
 * array reserved for the count at each hit, then, for a body with user
 * data, the entry made, appended under the array's lock and let go */
// NONMATCHING: single-unit 2011 bytes for 2027 (round 1846B, 3 compiles): every block, call, store and the
// entry's copy are the base's in its order (the copy lane by lane for the points, 8 bytes at +0x10, 24 at
// +0x60: Point00ea30f0's copy); left the registers: the base keeps the array in r12 until the resource
// takes it and reloads it after FUN_00eac420 (0xea418c), the count in r15 and the lock's address in r14
// (both reloaded at 0xea4060), the hit's offset in rsi spilled around each call, and makes the lock's 1 in
// ecx at each try (0xea421c, 0xea4232); the build keeps the count in r12, the hit's offset in r15 and
// hoists the 1 into r14d (frame 0x178 for 0x188). The release's thread test is __tls_get_addr single-unit.
void FUN_00ea3d50(Array01343a80<Object00ea2e80> *out, const hknpWorld *world,
                  const hknpCollisionResult *hits, int count)
{
    for (int i = 0; i < count; ++i) {
        const hknpCollisionResult &hit = hits[i];
        const hknpBody *body = &world->bodyManager.bodies.data[int(hit.hitBodyInfo.bodyId.value)];
        Holder00ea30f0 *holder = reinterpret_cast<Holder00ea30f0 *>(body->userData);
        out->reserve(count);
        if (holder) {
            Resource00ea30f0 *resource = holder->resource;
            Object00ea2e80 entry;
            entry.clear();
            entry.resource.set(resource);
            entry.normal.set(hit.normal.quad);
            entry.fraction = hit.fraction;
            entry.key = resource->key();
            Result00eac420 result;
            FUN_00eac420(&result, &entry.key, body, hit.hitBodyInfo.shapeKey);
            entry.unknown14 = result.unknown10;
            entry.unknown60 = result.head.unknown8;
            if (result.unknown10 >= 0) {
                entry.unknown20.set(result.unknown20);
                entry.unknown30.set(result.unknown30);
                entry.unknown40.set(result.unknown40);
            }
            out->lock.lock();
            out->pushOwned(entry);
            out->lock.unlock();
        }
    }
}
