/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: an entry of the holder's array (+0x250), 0x40 bytes, two
 * vectors at +0x10 and +0x20 (FUN_00fda8d0's source has the same layout) */
struct Element01446da0 { /* derived name */
    u8 unknown0[0x10];
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    u8 unknown30[0x10];
};

struct Holder01446da0 { /* derived name */
    u8 unknown0[0x250];
    Element01446da0 *elements; /* +0x250 */
};

struct Source01446da0 { /* derived name */
    u8 unknown0[0x40];
    Holder01446da0 *holder; /* +0x40 */
};

/* derived names: the two vectors a channel's entry holds */
struct Pair01446da0 {  /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
};

/* derived names: a channel, 0x18 bytes, its entries first */
struct Channel01446da0 { /* derived name */
    Pair01446da0 *data;  /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: the object FUN_011681c0 updates: channels each fed from
 * the source's entry its index names, and four more channels with their
 * four indices */
struct Object01446da0 { /* derived name */

    /* a channel and its source index by a signed index (`cdqe` of the
     * unsigned counter) */
    Channel01446da0 &channelAt(int i) const /* derived name */
    {
        return channels[i];
    }

    int sourceIndexAt(int i) const /* derived name */
    {
        return indices[i];
    }

    u8 unknown0[0x8];
    Source01446da0 *source; /* +0x8 */
    int *indices;           /* +0x10: an index into the source's array per channel */
    u8 unknown18[0x10];
    Channel01446da0 *channels; /* +0x28 */
    u8 unknown30[0x68];
    unsigned channelCount; /* +0x98 */
    u8 unknown9c[0xc4];
    int extraIndices[4];            /* +0x160 */
    Channel01446da0 *extraChannels; /* +0x170 */
};

/* derived names: the first entry of each channel set from the source's
 * entry its index names (the vectors at +0x20 and +0x10 into +0x10 and +0),
 * then the four extra channels the same way */
void FUN_01446da0(Object01446da0 *self) /* derived name */
{
    for (unsigned i = 0; i < self->channelCount; ++i) {
        Source01446da0 *source = self->source;
        Pair01446da0 *entry = self->channelAt(i).data;
        const int k = self->sourceIndexAt(i);
        entry->unknown10 = (source->holder->elements + k)->unknown20;
        entry->unknown0 = (source->holder->elements + k)->unknown10;
    }
    for (int j = 0; j < 4; ++j) {
        Source01446da0 *source = self->source;
        Pair01446da0 *entry = self->extraChannels[j].data;
        const int k = self->extraIndices[j];
        entry->unknown10 = (source->holder->elements + k)->unknown20;
        entry->unknown0 = (source->holder->elements + k)->unknown10;
    }
}
