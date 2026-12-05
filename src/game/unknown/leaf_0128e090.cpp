/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: an entry of the source's array (+0x250), 0x40 bytes, two
 * vectors at +0x10 and +0x20 */
struct Element0128e090 { /* derived name */
    u8 unknown0[0x10];
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    u8 unknown30[0x10];
};

struct Holder0128e090 { /* derived name */
    u8 unknown0[0x250];
    Element0128e090 *elements; /* +0x250 */
};

struct Source0128e090 { /* derived name */
    u8 unknown0[0x40];
    Holder0128e090 *holder; /* +0x40 */
};

/* derived names: an entry of a channel's array, two vectors */
struct Pair0128e090 {  /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
};

/* derived names: a channel, 0x18 bytes, its array first */
struct Channel0128e090 { /* derived name */
    Pair0128e090 *data;  /* +0x0 */
    u8 unknown8[0x10];
};

struct Object0128e090 { /* derived name */

    /* a channel and its source index by a signed index (`movsxd` under the
     * unsigned counter) */
    Channel0128e090 &channelAt(int i) const /* derived name */
    {
        return channels[i];
    }

    int sourceIndexAt(int i) const /* derived name */
    {
        return indices[i];
    }

    u8 unknown0[0x8];
    Source0128e090 *source; /* +0x8 */
    int *indices;           /* +0x10: an index into the source's array per channel */
    u8 unknown18[0x10];
    Channel0128e090 *channels; /* +0x28 */
    u8 unknown30[0x68];
    unsigned channelCount; /* +0x98 */
    u8 unknown9c[0x8];
    int index; /* +0xa4: the entry of every channel's array written */
    u8 unknowna8[0x8c];
    float length; /* +0x134 */
};

static inline float length3(const Float4A &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived names: each channel's entry at the object's index set from the
 * source's entry the channel's index names (the vectors at +0x20 and +0x10
 * into +0x10 and +0); then the length is the sum of the lengths of the
 * first vectors of channels 1 and 2 at that index. Three other units hold a copy of these bytes
 * (0xfda8d0, 0x101e120, 0x1047010). The source's entry is reached as `elements + k`, which reads the entries' pointer
 * before the index is extended (a subscript emits its index first). */
void FUN_0128e090(Object0128e090 *self) /* derived name */
{
    const int index = self->index;
    for (unsigned i = 0; i < self->channelCount; ++i) {
        Source0128e090 *source = self->source;
        Pair0128e090 &entry = self->channelAt(i).data[index];
        const int k = self->sourceIndexAt(i);
        entry.unknown10 = (source->holder->elements + k)->unknown20;
        entry.unknown0 = (source->holder->elements + k)->unknown10;
    }
    Channel0128e090 *channels = self->channels;
    const int at = self->index;
    self->length = length3(channels[1].data[at].unknown0);
    self->length += length3(channels[2].data[at].unknown0);
}
