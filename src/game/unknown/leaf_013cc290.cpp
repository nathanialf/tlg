/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: slot of the vtable whose pointer is at 0x16d74c8:
 * whether two bodies may collide. The bodies are taken in the order the
 * flag says; the first must belong to another owner than the second, and
 * its owner's material (+0x88, then +0x20) gives its group (+0x5c) and
 * mask (+0x60). The second's group is 8 and its mask the word at its +0x4
 * unless its owner's material gives them; by kind: 1 keeps those, 2 reads
 * the material where there is an owner, 4 and 5 only where there is one,
 * any other kind collides with nothing. A body whose word at +0x4 has
 * 0x5c0a0000 in its upper half (the record FUN_013cc160 fills) takes its
 * group and mask from the table of its first shape of type 6 (+0x30, +0x20,
 * +0x18 in turn), at the index its key at +0x28 makes. The two collide when
 * each one's group is in the other's mask. The classes are not traced. */
struct ShapeEntry013cc290 { /* derived name */
    u8 unknown0[0xc];
    unsigned group; /* +0xc */
    unsigned mask;  /* +0x10 */
};

struct ShapeTable013cc290 { /* derived name */
    u8 unknown0[0x20];
    ShapeEntry013cc290 *entries; /* +0x20 */
    u8 unknown28[0x4];
    unsigned count; /* +0x2c */

    /* the entry at a signed index, or null outside the table */
    const ShapeEntry013cc290 *entry(int index) const /* derived name */
    {
        return index >= 0 && unsigned(index) < count ? &entries[index] : 0;
    }
};

class Shape013cc290 /* derived name */
{
  public:
    virtual ~Shape013cc290();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual int type() const; /* derived name: slot 5 */

    u8 unknown8[0xa];
    u8 bits; /* +0x12: the bits of the key that are this shape's */
    u8 unknown13[0x5d];
    ShapeTable013cc290 *table; /* +0x70 */
};

struct Material013cc290 { /* derived name */
    u8 unknown0[0x5c];
    unsigned group; /* +0x5c */
    unsigned mask;  /* +0x60 */
};

struct Object013cc290 { /* derived name */
    u8 unknown0[0x20];
    Material013cc290 *material; /* +0x20 */
};

struct Owner013cc290 { /* derived name */
    u8 unknown0[0x88];
    Object013cc290 *object; /* +0x88 */
};

struct Body013cc290 { /* derived name */

    /* the entry of the table of the shape the key picks, where the body
     * is a keyed one (FUN_013cc160's tag) and has a shape of type 6; null
     * otherwise */
    inline const ShapeEntry013cc290 *filterEntry() const /* derived name */
    {
        if ((key4 & 0xffff0000) != 0x5c0a0000)
            return 0;
        const Shape013cc290 *shape = 0;
        if (shape30 && shape30->type() == 6)
            shape = shape30;
        if (!shape && shape20 && shape20->type() == 6)
            shape = shape20;
        if (!shape && shape18 && shape18->type() == 6)
            shape = shape18;
        if (!shape)
            return 0;
        const Shape013cc290 *outer = shape18;
        unsigned bits = key28;
        if (outer->type() == 7)
            bits <<= outer->bits;
        return shape->table->entry(bits >> (32 - shape->bits));
    }

    u8 unknown0[0x4];
    unsigned key4; /* +0x4 */
    u8 unknown8[0x8];
    Owner013cc290 *owner;   /* +0x10 */
    Shape013cc290 *shape18; /* +0x18 */
    Shape013cc290 *shape20; /* +0x20 */
    unsigned key28;         /* +0x28 */
    u8 unknown2c[0x4];
    Shape013cc290 *shape30; /* +0x30 */
};

// NONMATCHING: 64/214, 703 bytes against 673: the instructions are the base's but the second body is
// kept in r13, not r12 (its shape then spilled, `mov [rbp-0x38], rax`), and each return of false is its own
// `xor eax, eax; jmp` where the base shares one block before the epilogue (4 compiles, round 953S).
bool FUN_013cc290(void *, int kind, bool swap, const Body013cc290 *first,
                  const Body013cc290 *second) /* derived name */
{
    const Body013cc290 *a = swap ? second : first;
    const Body013cc290 *b = swap ? first : second;
    if (b->owner == a->owner)
        return false;
    Object013cc290 *object = a->owner->object;
    if (!object)
        return false;
    Material013cc290 *material = object->material;
    if (!material)
        return false;
    unsigned groupA = material->group;
    unsigned maskA = material->mask;
    if (const ShapeEntry013cc290 *entry = a->filterEntry()) {
        groupA = entry->group;
        maskA = entry->mask;
    }

    unsigned groupB = 8;
    unsigned maskB = b->key4;
    switch (kind) {
    case 4:
    case 5:
        if (!b->owner)
            break;
        /* fall through */
    case 2:
        if (b->owner) {
            Object013cc290 *other = b->owner->object;
            if (!other)
                return false;
            Material013cc290 *otherMaterial = other->material;
            if (!otherMaterial)
                return false;
            groupB = otherMaterial->group;
            maskB = otherMaterial->mask;
        }
        if (const ShapeEntry013cc290 *entry = b->filterEntry()) {
            groupB = entry->group;
            maskB = entry->mask;
        }
        break;
    case 1:
        break;
    default:
        return false;
    }
    return (maskB & groupA) != 0 && (groupB & maskA) != 0;
}
