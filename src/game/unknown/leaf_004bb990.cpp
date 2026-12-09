/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_math.h"

/* derived names: a 64-byte element (its block aligned 16: `mov ecx, 0x10`
 * at the reallocation): its own index at +0x0, two names at +0x4 and +0x8,
 * two vectors at +0x10 and +0x20, a flag at +0x30 and a word at +0x34.
 * None is traced further than FUN_004bb990's stores. */
struct Marker004bb990 { /* derived name */
    int index;          /* +0x0 */
    Name name;          /* +0x4 */
    Name name8;         /* +0x8 */
    u8 unknownc[0x4];
    Float4A vector10; /* +0x10 */
    Float4A vector20; /* +0x20 */
    bool flag30;      /* +0x30 */
    int unknown34;    /* +0x34 */
};

/* derived names: the table's entry: a name with its hash (its index) and
 * the index of the name's element */
struct MarkerEntry004bb990 {   /* derived name */
    unsigned hash;             /* +0x0 */
    Name name;                 /* +0x4 */
    int value;                 /* +0x8 */
    MarkerEntry004bb990 *next; /* +0x10 */
};

/* derived names: an element of the array at +0xb8: its own index, a name
 * and one bit for each of the name's markers (the bit of a marker's index) */
struct MarkerSet004bbcf0 { /* derived name */
    int index;             /* +0x0 */
    Name name;             /* +0x4 */
    u64 bits;              /* +0x8 */
};

/* derived names: what FUN_00464e90 adds to (0x4655a9): a table of 16
 * buckets at +0x0 from each name to its element, the elements at +0xa0 */
class Markers004bb990 /* derived name */
{
  public:
    void FUN_004bb990(const Name &name, const Name &name8, const Float4A &vector10,
                      const Float4A &vector20);
    void FUN_004bbcf0(const Name &name, unsigned hash);

  private:
    NameTable<MarkerEntry004bb990, 16> table; /* +0x0 */
    Array05943280<Marker004bb990> markers;    /* +0xa0 */
    Array05943280<MarkerSet004bbcf0> sets;    /* +0xb8 */
};

/* derived name: an element appended (its index the count less one, read
 * again after the slot is made), then the name entered in the table with
 * that index */
// NONMATCHING: 825 bytes against 861: the array's append and the element match but for registers (the base keeps the
// first name's address in r10); the rest is NameTable::allocate's open residual (FUN_0057fa50): the base counts the
// block's chain in 64 bits with the last index a phi of 0 and n-1, and links the entry through a phi of its next address
void Markers004bb990::FUN_004bb990(const Name &name, const Name &name8, const Float4A &vector10,
                                   const Float4A &vector20)
{
    Marker004bb990 *marker = new (markers.append()) Marker004bb990;
    marker->index = markers.size() - 1;
    marker->name = name;
    marker->name8 = name8;
    marker->unknown34 = 0;
    marker->vector10 = vector10;
    marker->vector20 = vector20;
    marker->flag30 = false;
    table.add(name, name.index)->value = marker->index;
}

/* derived name: the marker of a hash added to a name's set: the bit of the
 * marker's index (none when the table has no entry of the hash) set in the
 * element of that name, or a new element appended with its index, the name
 * and the bit */
// NONMATCHING: 124/126 at 448 bytes of 448 single-unit (round 1684E, 4 compiles): one pair in the other
// order after the growth: the base has `shl rsi, 4` (the new slot's offset) before `mov rdi, rcx` (the
// copy the name's raise shifts), this build the copy first (0x4bbe66). Before the post-RA scheduler the
// order is the base's (pa.sh: the shift, the index's store, the widening, the copy, its shift); the
// scheduler lifts the copy, an input of the `lock inc`: the post-RA tie class of the proposed
// llvm-3.7.1-lockinc-01 patch (a compiler question, region-wide; not a source order).
void Markers004bb990::FUN_004bbcf0(const Name &name, unsigned hash)
{
    u64 bit = 0;
    if (const MarkerEntry004bb990 *entry = table.findByHash(hash)) {
        const Marker004bb990 *marker = markers.begin() + entry->value;
        if (marker)
            bit = u64(1) << marker->index;
    }
    const unsigned index = name.index;
    for (MarkerSet004bbcf0 *set = sets.begin(); set != sets.end(); ++set) {
        if (set->name.index == index) {
            set->bits |= bit;
            return;
        }
    }
    MarkerSet004bbcf0 set;
    set.name = name;
    set.index = sets.size();
    set.bits = bit;
    sets.pushOwned(set);
}
