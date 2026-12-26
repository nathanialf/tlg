/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_base016b4560.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013544e0.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_part0134af20.h"

/* derived names: the element's holder emptied; for an element with entries,
 * the references within 12 of the point at +0x120 of the context's node
 * gathered into it, and when there are any, its segments made from the
 * entries (each a point and the way to a second point), then the holder
 * entered in the current view */
void Object013cd320::FUN_013cdc40(Element013cd320 *element)
{
    FUN_013544e0(element->ref18.get());
    if (element->unknown8 == 0)
        return;
    FUN_0075de10(&element->ref18.get()->objects, &context18->node->unknown120, 12.0f);
    Hits013685a0 *holder = element->ref18.get();
    if (holder->objects.size() == 0)
        return;
    const int count = element->unknown8;
    const Member013455b0 *entries = element->unknown0;
    holder->rays.resize(count);
    for (int i = 0; i < count; ++i) {
        const Member013455b0 &entry = entries[i];
        const Float4A &start = entry.rotation0;
        Segment013cdc40 segment;
        segment.start = start;
        segment.dx = entry.rotation10.x - start.x;
        segment.dy = entry.rotation10.y - start.y;
        segment.dz = entry.rotation10.z - start.z;
        segment.w = entry.rotation10.w;
        element->ref18.get()->rays.begin()[i] = segment;
    }
    FUN_00c20a30(&D_57c9390->currentView()->holder31e30, element->ref18.get());
}
