/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_clamp.h"
#include "tlg_game_difference.h"
#include "tlg_game_object0083d5c0.h"

/* derived names: a node the collector finds (the class D_593a6c0 points to), as far as FUN_0083d5d0
 * reads it: the strength it is given; its assetName (+0x210) is the key of its range */
class Node0083d5d0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x14];
    float strength24c; /* +0x24c */
};

/* derived names: what the strengths follow: a place in the table of 16 by 16 and its first lane's speed */
struct Source0083d5d0 { /* derived name */
    u8 unknown0[0x108];
    float x108; /* +0x108 */
    float y10c; /* +0x10c */
    u8 unknown110[0x28];
    float speed138; /* +0x138 */
};

struct Range0083d5d0 { /* derived name */
    float low;
    float high;
};

/* derived names: the collector with the fields FUN_0083d5d0 reads */
struct Collector0083d5d0 : Object0083d5c0 {
    Source0083d5d0 *source68;            /* +0x68 */
    Array05943280<Name> keys;            /* +0x70 */
    Array05943280<Range0083d5d0> ranges; /* +0x88: the range of each key */
};

extern const float D_14f0210[16][16]; /* derived name: the table of strengths */

/* derived name: where a value stands in a range, 0 to 1 (0x83d889 to 0x83d8cb; again for 0 at
 * 0x83d912 and for 1 at 0x83d98b) */
static inline float ratioIn(float value, float low, float high)
{
    float ratio = 0.0f;
    if (difference(high, low) < 1e-10f)
        ratio = 0.0f;
    else if (low > value)
        ratio = 0.0f;
    else if (high < value)
        ratio = 1.0f;
    else {
        ratio = (value - low) / (high - low);
        ratio = clampTo(ratio, 0.0f, 1.0f);
    }
    return ratio;
}

/* derived name: the strength of every node found, by the kind at +0x48: 1, one value of the table for
 * all, between its four neighbours; 2, none; 3, each by where the source stands in the range of the
 * node's key, a jump of over 0.5 taken by the source's speed to the near end instead.
 * NONMATCHING: 1064 bytes for 1064, 225 of 225 instructions aligned in the mini (round 2840S). Left, three bytes:
 * the base holds the list of nodes in rcx and the index in rdx (0x83d82b, 0x83d82f, 0x83d836), here the
 * other way. */
void FUN_0083d5d0(Collector0083d5d0 *self)
{
    switch (self->kind48) {
    case 1:
        if (const Source0083d5d0 *source = self->source68) {
            const float y = source->y10c * 16.0f;
            const int row = int(floorf(y) + 0.5f);
            const int nextRow = row < 15 ? row + 1 : 0;
            const float x = source->x108 * 16.0f;
            const int column = int(floorf(x) + 0.5f);
            const int nextColumn = column < 15 ? column + 1 : 0;
            const float down = y - floorf(y);
            const float along = x - floorf(x);
            const float near = D_14f0210[row][column] +
                               (D_14f0210[row][nextColumn] - D_14f0210[row][column]) * along;
            const float far = D_14f0210[nextRow][column] +
                              (D_14f0210[nextRow][nextColumn] - D_14f0210[nextRow][column]) * along;
            const float strength = (near + (far - near) * down) * self->weight4c;
            for (unsigned i = 0; i < self->nodes.size(); ++i)
                static_cast<Node0083d5d0 *>(self->nodes.at(i).get())->strength24c = strength;
        }
        break;
    case 2:
        for (unsigned i = 0; i < self->nodes.size(); ++i)
            static_cast<Node0083d5d0 *>(self->nodes.at(i).get())->strength24c = 0.0f;
        break;
    case 3:
        if (const Source0083d5d0 *source = self->source68) {
            const float x = source->x108;
            for (unsigned i = 0; i < self->nodes.size(); ++i) {
                Node0083d5d0 *node = static_cast<Node0083d5d0 *>(self->nodes.at(i).get());
                int index = -1;
                for (unsigned k = 0; k < self->keys.size(); ++k)
                    if (self->keys.at(k) == node->name210) {
                        index = k;
                        break;
                    }
                if (index == -1)
                    continue;
                const float before = node->strength24c;
                const float low = self->ranges.at(index).low;
                const float high = self->ranges.at(index).high;
                float ratio = ratioIn(x, low, high);
                float strength = self->weight4c * ratio;
                if (difference(before, strength) > 0.5f) {
                    const float speed = self->source68->speed138;
                    if (before < strength && speed < 0.0f)
                        ratio = ratioIn(0.0f, low, high);
                    else if (before > strength && speed > 0.0f)
                        ratio = ratioIn(1.0f, low, high);
                    strength = self->weight4c * ratio;
                }
                node->strength24c = strength;
            }
        }
        break;
    }
}
