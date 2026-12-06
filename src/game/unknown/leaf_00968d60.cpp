/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"

/* derived names: the interface the function below calls through (its slot
 * 0, an int answered), a second base of the two classes after it */
class Interface00968d60 /* derived name */
{
  public:
    virtual int update(); /* derived name */
};

/* derived names: an element of an entry's array: the interface at +0x10,
 * after a first base with a vtable of its own (the interface would be at
 * +0x0 otherwise); that base's slots are not traced */
class ItemBase00968d60 /* derived name */
{
  public:
    virtual ~ItemBase00968d60();

    u8 unknown8[0x8];
};

class Item00968d60 : public ItemBase00968d60, public Interface00968d60 /* derived name */
{
};

/* derived names: the object an entry holds at +0x40: the interface at
 * +0x140 */
class OwnerBase00968d60 /* derived name */
{
  public:
    virtual ~OwnerBase00968d60();

    u8 unknown8[0x138];
};

class Owner00968d60 : public OwnerBase00968d60, public Interface00968d60 /* derived name */
{
};

/* derived names: the object an entry holds at +0x98: its slot 1 answers
 * the int the entry keeps at +0x18 */
class Source00968d60 /* derived name */
{
  public:
    virtual void slot0();
    virtual int value(); /* derived name */
};

/* derived names: one of the object's entries, 0x100 bytes (FUN_00967fc0
 * allocates them: `shl r13d, 8`, and FUN_0092cec0 builds each) */
struct Entry00968d60 { /* derived name */
    u8 unknown0[0x18];
    int unknown18; /* +0x18 */
    u8 unknown1c[0x24];
    Owner00968d60 *owner;                /* +0x40 */
    Array05943280<Item00968d60 *> items; /* +0x48 */
    u8 unknown60[0x38];
    Source00968d60 *source; /* +0x98 */
    u8 unknowna0[0x60];
};

/* derived names: the entries live in one block of the heaps (+0x40),
 * with the size of an entry at +0x48 and their count at +0x4c beside it;
 * +0x50 is the same block as the entries (FUN_00967fc0) */
struct Object00968d60 { /* derived name */
    u8 unknown0[0x40];
    void *block;            /* +0x40 */
    unsigned entrySize;     /* +0x48 */
    unsigned blockCount;    /* +0x4c */
    Entry00968d60 *entries; /* +0x50 */
    unsigned count;         /* +0x58 */
};

/* derived names: the object FUN_00967fc0 builds the entries for, which
 * keeps their count at +0x288; nothing else is traced */
struct Owner00967fc0 { /* derived name */
    u8 unknown0[0x288];
    unsigned entryCount; /* +0x288 */
};

/* derived name: builds an entry in place for the owner, given its index
 * and the count (the constructor of the class whose vtable is at
 * 0x16b0ea0, leaf_0092d1a0.cpp; its parameters past the third not traced) */
void FUN_0092cec0(Entry00968d60 *entry, Owner00967fc0 *owner, unsigned index, unsigned count);

/* derived name: count entries made anew: the old block given back, a block
 * of count entries of 0x100 bytes at 64-byte alignment taken from the
 * calling thread's heap, each entry built for the owner in turn, and the
 * owner told the count when there is one */
void FUN_00967fc0(Object00968d60 *self, Owner00967fc0 *owner, unsigned count) /* derived name */
{
    self->count = count;
    if (self->block) {
        releaseBlock(self->block);
        self->block = 0;
        self->blockCount = 0;
    }
    self->entrySize = 0x100;
    unsigned n = self->count;
    void *block = allocateBlock(n << 8, 0x40);
    self->block = block;
    self->blockCount = n;
    self->entries = static_cast<Entry00968d60 *>(block);
    for (unsigned i = 0; i < self->count; ++i)
        FUN_0092cec0(&self->entries[i], owner, i, self->count);
    if (owner)
        owner->entryCount = self->count;
}

/* derived names: every entry that has items is updated: its first item,
 * the entry's int taken from its source when that one answers non-zero,
 * the other items, then the entry's owner; the answers are or'ed together
 * and returned. No caller found. */
// NONMATCHING: 80/82 at the base's size: the loop's two zeros are written
// result first (`xor edx, edx; xor r15d, r15d`), the base's counter first
// (0x968d82). The counter declared before the result gives the base's order
// (the header's phis: count, i, result) but the coalescer then commutes the
// last `or` and joins the result with the returned value (`or edx, eax`,
// r12 and r15 exchanged, 62/82). Three compiles and this form again.
int FUN_00968d60(Object00968d60 *self) /* derived name */
{
    int result = 0;
    for (unsigned i = 0; i < self->count; ++i) {
        Entry00968d60 &entry = self->entries[i];
        int changed = 0;
        if (entry.items.size() != 0) {
            changed = entry.items.at(0)->update();
            if (changed)
                entry.unknown18 = entry.source->value();
            for (unsigned j = 1, count = entry.items.size(); j < count; ++j)
                changed |= entry.items.at(j)->update();
            changed |= entry.owner->update();
        }
        result |= changed;
    }
    return result;
}
