/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

struct Box013825c0 { /* derived name */
    float min[4];    /* +0x0 */
    float max[4];    /* +0x10 */
};

struct Group013825c0 { /* derived name */
    u8 unknown0[0x5c];
    u32 mask5c; /* +0x5c */
};

struct Item013825c0 { /* derived name */
    u8 unknown0[0x48];
    u32 mask48; /* +0x48 */
    u8 unknown4c[0xc];
    Group013825c0 *group; /* +0x58 */
};

struct Scene013825c0 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Item013825c0> items; /* +0x8 */
    u8 unknown20[0x40];
    Array05943280<Box013825c0> boxes; /* +0x60 */
};

struct Hit013825c0 { /* derived name */

    Hit013825c0() : item(0), box(0) {}

    Item013825c0 *item;
    const Box013825c0 *box;
};

struct Hits013825c0 {                /* derived name */
    int count;                       /* +0x0 */
    Array05943280<Hit013825c0> hits; /* +0x8 */
};

void FUN_013825c0(Hits013825c0 *out, Scene013825c0 *scene, const Box013825c0 *query,
                  u32 mask) /* derived name */
{
    out->count = 0;
    const unsigned number = scene->items.size();
    if (number == 0)
        return;
    Item013825c0 *item = scene->items.begin();
    out->hits.resize(number);
    const Box013825c0 *box = scene->boxes.size() ? scene->boxes.begin() : 0;
    for (unsigned i = 0; i < number; ++i, ++box, ++item) {
        if (query->min[0] > box->max[0] || query->max[0] < box->min[0] ||
            query->min[1] > box->max[1] || query->max[1] < box->min[1] ||
            query->min[2] > box->max[2] || query->max[2] < box->min[2])
            continue;
        if (!(item->mask48 & mask) || !(item->group->mask5c & mask))
            continue;
        out->hits.begin()[out->count].item = item;
        out->hits.begin()[out->count].box = box;
        ++out->count;
    }
}
