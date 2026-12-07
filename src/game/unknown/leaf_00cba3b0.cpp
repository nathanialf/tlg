/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_type.h"

/* derived names: an entry of a type's table of properties as this function
 * reads it (PropertyNode00cb7e20's layout): the property at +0x8, its
 * ordinal among its type's own properties at +0x14 (inside the property's
 * unknown8, not split there: FUN_00e672a0 and FUN_00beba70 read and clear
 * it whole), its name at +0x1c and the next entry of its chain at +0x30 */
struct PropertyEntry00cba3b0 {   /* derived name */
    unsigned key;                /* +0x0 */
    u8 unknown4[0x10];           /* +0x4: the property's first 0xc bytes */
    int ordinal;                 /* +0x14 */
    u8 unknown18[0x4];           /* +0x18 */
    Name name;                   /* +0x1c */
    u8 unknown20[0x10];          /* +0x20 */
    PropertyEntry00cba3b0 *next; /* +0x30 */
};

/* derived names: a type as its table of properties shows it (Type00503fb0's
 * layout, whose header is included too widely to grow): its parent, the
 * chains at +0x38 and their count at +0x40, and at +0x58 the count of its own
 * properties, which number the entries' ordinals */
struct TypeProperties00cba3b0 {     /* derived name */
    TypeProperties00cba3b0 *parent; /* +0x0 */
    u8 unknown8[0x30];              /* +0x8 */
    PropertyEntry00cba3b0 **chains; /* +0x38 */
    unsigned chainCount;            /* +0x40 */
    u8 unknown44[0x14];             /* +0x44 */
    unsigned propertyCount;         /* +0x58 */
};

/* derived names: the properties of a type and of its parents, appended to
 * the array, the parents' first. Each type's own properties take the slots
 * from the end of its child's on, at their ordinals; a property whose name a
 * type nearer the first already has leaves its slot empty. The end of each
 * type's slots is kept in turn; the array is emptied with room for one
 * property of each name, then each type's slots are appended from the last
 * type to the first, the empty ones passed over. Called by FUN_001b0d10
 * ("GetPropNameList"). */
// NONMATCHING: a mini with func_00503fb0.cpp, leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (three
// compiles): 2041 bytes against 2101. The calls and their order are the base's (the three arrays'
// owners and lock words first, then the blocks of 8 ends and 256 names, as reserve() asks for
// them); the first divergence is the walk's registers: the base keeps the type in rbx and the
// output array in r8 (`movq -0x78(%rbp), %r8` at 0xcba4ad), the build spills the type to -0x68
// and compares the slots' capacity the other way (`cmp edx, [rbp-0xa4]; jae` against `cmp edi,
// [rbp-0xa4]; jbe`). The type's count at +0x58 and the entries' ordinals at +0x14 are read
// through the views above (Type00503fb0 and Property00e78f90 hold neither field).
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties)
{
    Array01343a80<int> ends;
    Array01343a80<Name> names;
    Array01343a80<const Property00e78f90 *> slots;
    ends.reserve(8);
    names.reserve(256);
    int first = 0;
    for (const TypeProperties00cba3b0 *t = reinterpret_cast<const TypeProperties00cba3b0 *>(type);
         t; t = t->parent) {
        if (t->propertyCount == 0)
            continue;
        const int last = first + t->propertyCount;
        slots.reserve(last);
        unsigned chain = 0;
        const PropertyEntry00cba3b0 *entry = 0;
        while (!entry && chain < t->chainCount)
            entry = t->chains[chain++];
        while (entry) {
            const PropertyEntry00cba3b0 *current = entry;
            entry = current->next;
            while (!entry && chain < t->chainCount)
                entry = t->chains[chain++];
            if (names.indexOf(current->name) >= 0) {
                slots[first + current->ordinal] = 0;
            } else {
                names.push(current->name);
                slots[first + current->ordinal] =
                    &reinterpret_cast<const PropertyNode00cb7e20 *>(current)->property;
            }
        }
        ends.push(last);
        first = last;
    }
    properties->clear(names.size());
    for (int i = ends.size() - 1; i >= 0; --i) {
        const int start = i ? ends[i - 1] : 0;
        for (int slot = start; slot < ends[i]; ++slot)
            if (slots[slot])
                properties->push(slots[slot]);
    }
}
