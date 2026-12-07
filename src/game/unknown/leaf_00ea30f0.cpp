/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: what a resource's kind (+0x80) is read from */
struct Format00ea30f0 { /* derived name */
    u8 unknown0[0x80];
    int kind; /* +0x80 */
};

/* derived names: the key FUN_00eac420 is given: two words of the resource,
 * its flags from the resource's kind (FUN_00eac420 writes +0x8), and -1 */
struct Key00ea30f0 { /* derived name */
    u32 unknown0;
    u32 unknown4;
    u32 flags; /* +0x8 */
    s32 unknown0c;
};

/* derived names: a counted resource, its two words at +0x5c and its format
 * at +0x68 */
class Resource00ea30f0 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknown0c[0x5c - 0xc];
    u32 unknown5c; /* +0x5c */
    u32 unknown60; /* +0x60 */
    u8 unknown64[0x4];
    Format00ea30f0 *format; /* +0x68 */

    /* derived name: the key of the resource, its flags from its format's
     * kind (0x40, 0x800, 0x200 and 0x1000 for 5 to 8, 0xc0 for 500) */
    Key00ea30f0 key() const
    {
        Key00ea30f0 key = {unknown5c, unknown60, 0, -1};
        if (format) {
            switch (format->kind) {
            case 5:
                key.flags = 0x40;
                break;
            case 6:
                key.flags = 0x800;
                break;
            case 7:
                key.flags = 0x200;
                break;
            case 8:
                key.flags = 0x1000;
                break;
            case 500:
                key.flags = 0xc0;
                break;
            }
        }
        return key;
    }
};

/* derived names: what an entry holds its resource in (+0x20) */
struct Holder00ea30f0 { /* derived name */
    u8 unknown0[0x20];
    Resource00ea30f0 *resource; /* +0x20 */
};

/* derived names: an entry of 0x90 bytes, its holder at +0x88 */
struct Entry00ea30f0 { /* derived name */
    u8 unknown0[0x88];
    Holder00ea30f0 *holder; /* +0x88 */
};

/* derived names: the description read: two positions (+0x20, +0x30), a
 * word at +0x40, the entry's index (+0x60) and FUN_00eac420's last argument
 * (+0x68) */
struct Description00ea30f0 { /* derived name */
    u8 unknown0[0x20];
    Vec4 unknown20;
    Vec4 unknown30;
    int unknown40;
    u8 unknown44[0x1c];
    int entry; /* +0x60 */
    u8 unknown64[0x4];
    int unknown68;
};

/* derived names: what FUN_00eac420 writes, its two words at +0x8 and
 * +0x10 and three points from +0x20 (the base's 0xea2e80 copies them) */
struct Result00eac420 { /* derived name */
    u64 unknown0;
    u64 unknown8;
    int unknown10;
    u8 unknown14[0xc];
    Vec4 unknown20;
    Vec4 unknown30;
    Vec4 unknown40;
};

/* derived names: a point: x, y, z and a w of one */
struct Point00ea30f0 { /* derived name */
    float x, y, z, w;

    void set(Vec4 v)
    {
        x = component<0>(v);
        y = component<1>(v);
        z = component<2>(v);
        w = 1.0f;
    }
};

struct Object00ea30f0 { /* derived name */
    Point00ea30f0 unknown0;
    Point00ea30f0 unknown10;
    int unknown20;
    int unknown24;
    Key00ea30f0 key;                             /* +0x28 */
    AtomicRef0045c470<Counted00c14bc0> resource; /* +0x38 */
};

void FUN_00eac420(Result00eac420 *result, Key00ea30f0 *key, Entry00ea30f0 *entry,
                  int unknown); /* derived name */

/* derived name: the object set from the description and the entry it
 * names: the entry's resource held, the second point, the word, the
 * resource's key, the first point, then FUN_00eac420's word at +0x24;
 * nothing for an entry without a holder (callers FUN_00e9b430 and
 * FUN_00e9e360) */
// NONMATCHING: single-unit 12/132, 541 bytes against 535: every instruction is the base's but the registers
// across the release: the base forms the entry's address (`add r8, rax`) before the exchange loop and keeps the
// description in r15, the build keeps the entry's offset in r14 and adds it after the release, the description
// spilled (round 1144B)
void FUN_00ea30f0(Object00ea30f0 *self, Entry00ea30f0 *entries,
                  const Description00ea30f0 *description)
{
    Entry00ea30f0 *entry = &entries[description->entry];
    if (Holder00ea30f0 *holder = entry->holder) {
        Resource00ea30f0 *resource = holder->resource;
        self->resource.set(resource);
        self->unknown10.set(description->unknown30);
        self->unknown20 = description->unknown40;
        self->key = resource->key();
        self->unknown0.set(description->unknown20);
        Result00eac420 result;
        FUN_00eac420(&result, &self->key, entry, description->unknown68);
        self->unknown24 = result.unknown10;
    }
}

/* derived names: the object FUN_00ea2e80 sets: a point, two words, three
 * points of FUN_00eac420's, its word at +0x8, the resource's key and the
 * resource held */
struct Object00ea2e80 { /* derived name */
    Point00ea30f0 unknown0;
    int unknown10;
    int unknown14;
    u8 unknown18[0x8];
    Point00ea30f0 unknown20;
    Point00ea30f0 unknown30;
    Point00ea30f0 unknown40;
    u8 unknown50[0x10];
    u64 unknown60;
    Key00ea30f0 key;                             /* +0x68 */
    AtomicRef0045c470<Counted00c14bc0> resource; /* +0x78 */
};

/* derived name: FUN_00ea30f0's twin for the larger object: the entry's
 * resource held, the description's point and word, the resource's key, then
 * FUN_00eac420's word, its +0x8 and, when the word is not negative, its
 * three points */
// NONMATCHING: 628 bytes for 621, single-unit (round 1485E, 4 compiles): FUN_00ea30f0's residual: the base forms
// the entry's address (`add r8, rax`) before the exchange loop and keeps the description in r15; the build keeps
// the entry's offset in r14, adds it after the release (MachineSink to the block after it) and spills the
// description. The key's two words read before the format (written first in key()) are the base's.
void FUN_00ea2e80(Object00ea2e80 *self, Entry00ea30f0 *entries,
                  const Description00ea30f0 *description)
{
    if (Holder00ea30f0 *holder = entries[description->entry].holder) {
        Entry00ea30f0 *entry = &entries[description->entry];
        Resource00ea30f0 *resource = holder->resource;
        self->resource.set(resource);
        self->unknown0.set(description->unknown30);
        self->unknown10 = description->unknown40;
        self->key = resource->key();
        Result00eac420 result;
        FUN_00eac420(&result, &self->key, entry, description->unknown68);
        self->unknown14 = result.unknown10;
        self->unknown60 = result.unknown8;
        if (result.unknown10 >= 0) {
            self->unknown20.set(result.unknown20);
            self->unknown30.set(result.unknown30);
            self->unknown40.set(result.unknown40);
        }
    }
}
