/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: FUN_00c1ac70 empties a table's objects: each object of the
 * list FUN_00cb8240 gives whose type is the one at 0x5937fe8 or derives from
 * it has its pointer at +0x28 taken out and handed to FUN_00c1a850; one of
 * the caches' items (the type at 0x5938160) is taken out of its cache, when
 * it has one (FUN_00c1be50). The pointed class is not traced. */
struct Member00c1a850; /* derived name */

struct Object00c1ac70 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Member00c1a850 *unknown28; /* +0x28 */
};

extern const Type00503fb0 *D_5937fe8;

void FUN_00c1a850(Member00c1a850 *member); /* derived name */

void FUN_00c1ac70(Type00503fb0 *self) /* derived name */
{
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(self, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016b9108 *object = objects.at(i);
        if (isKindOf(object->type, D_5937fe8)) {
            Object00c1ac70 *holder = static_cast<Object00c1ac70 *>(object);
            Member00c1a850 *member = holder->unknown28;
            holder->unknown28 = 0;
            FUN_00c1a850(member);
        } else if (isKindOf(object->type, D_5938160)) {
            Item0138e140 *item = static_cast<Item0138e140 *>(object);
            if (item->cache)
                item->cache->FUN_00c1be50(item);
        }
    }
}
