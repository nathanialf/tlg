/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: what the ring of FUN_013f9ae0 holds for each entry: a
 * node with a float at +0x60 and a value with a float at +0x48 */
struct RingNode013f9ae0 { /* derived name */
    u8 unknown0[0x60];
    float unknown60; /* +0x60 */
};

struct RingValue013f9ae0 { /* derived name */
    u8 unknown0[0x48];
    float unknown48; /* +0x48 */
};

/* derived names: a ring of 16 entries, the layout of WalkRing583950
 * (tlg_device_thunk.h): the nodes, the values beside them, a float for each
 * at +0x180, the first and the last index taken and the last one walked */
struct Ring013f9ae0 {              /* derived name */
    RingNode013f9ae0 *nodes[16];   /* +0x0 */
    RingValue013f9ae0 *values[16]; /* +0x80 */
    u8 unknown100[0x80];
    float weights[16]; /* +0x180 */
    unsigned first;    /* +0x1c0 */
    unsigned last;     /* +0x1c4 */
    u8 unknown1c8[0x8];
    unsigned walked; /* +0x1d0 */
};

/* derived names: an entry of the list at +0x270: a ring first */
struct RingEntry013f9ae0 { /* derived name */
    Ring013f9ae0 *ring;    /* +0x0 */
    u8 unknown8[0x8];
};

struct RingList013f9ae0 { /* derived name */
    u8 unknown0[0x270];
    Array05943280<RingEntry013f9ae0> entries; /* +0x270 */
};

struct Owner013f9ae0 { /* derived name */
    u8 unknown0[0x20];
    RingList013f9ae0 *list; /* +0x20 */
};

/* derived names: from the last entry back, the first ring holding two or
 * more entries gives its last one: the value's float where it is not
 * negative (-1 for no value), else the node's, and the entry's float.
 * 0 and -1 when no ring has two. */
// NONMATCHING: 97/104, the base's 438 bytes (round 2170D, two compiles): the three loops walk from the first
// index to one past the last, the first two under the walked test. Left: the compare's operands (0x13f9b52,
// the walked index on the left: as written here, seen in the reading build only) and the third loop's
// registers, its pointer in rdi and its value in eax (0x13f9bdb to 0x13f9c01), here rax and ecx.
void FUN_013f9ae0(Owner013f9ae0 *self, float *level, float *weight) /* derived name */
{
    *level = 0.0f;
    *weight = -1.0f;
    RingList013f9ae0 *list = self->list;
    for (int i = list->entries.size() - 1; i >= 0; --i) {
        Ring013f9ae0 *ring = list->entries.at(i).ring;
        RingNode013f9ae0 *nodes[16];
        RingValue013f9ae0 *values[16];
        float weights[16];
        unsigned count = 0;
        const unsigned last = ring->last;
        if (ring->walked != last) {
            count = last + 1 - ring->first;
            unsigned taken = 0;
            for (unsigned k = ring->first; k < ring->last + 1; ++k)
                nodes[taken++] = ring->nodes[k & 15];
            taken = 0;
            for (unsigned k = ring->first; k < ring->last + 1; ++k)
                values[taken++] = ring->values[k & 15];
        }
        unsigned taken = 0;
        for (unsigned k = ring->first; k < ring->last + 1; ++k)
            weights[taken++] = ring->weights[k & 15];
        if (count < 2)
            continue;
        const unsigned at = count - 1;
        const float node = nodes[at]->unknown60;
        const float value = values[at] ? values[at]->unknown48 : -1.0f;
        *level = value >= 0.0f ? value : node;
        *weight = weights[at];
        return;
    }
}
