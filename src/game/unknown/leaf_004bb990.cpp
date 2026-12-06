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

/* derived names: what FUN_00464e90 adds to (0x4655a9): a table of 16
 * buckets at +0x0 from each name to its element, the elements at +0xa0 */
class Markers004bb990 /* derived name */
{
  public:
    void FUN_004bb990(const Name &name, const Name &name8, const Float4A &vector10,
                      const Float4A &vector20);

  private:
    NameTable<MarkerEntry004bb990, 16> table; /* +0x0 */
    Array05943280<Marker004bb990> markers;    /* +0xa0 */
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
