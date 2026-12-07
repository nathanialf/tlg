/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: FUN_00ad4ed0 is this file's static initializer: the table
 * of 21 names with a number each at 0x582ccf0, ended by the empty name with
 * -1, destroyed by the array destructor the compiler writes for it
 * (0xad5300). FUN_00ad4b60 makes a table of its names (FUN_0047e690); what
 * the numbers mean is not traced. */

extern const char D_15a8a49[7];
extern const char D_15a8a50[14];
extern const char D_15a8a5e[14];
extern const char D_15a8a6c[13];
extern const char D_15a8a79[15];
extern const char D_15a8a88[15];
extern const char D_15a8a97[29];
extern const char D_15a8ab4[30];
extern const char D_15a8ad2[12];
extern const char D_15a8ade[27];
extern const char D_15a8af9[20];
extern const char D_15a8b0d[13];
extern const char D_15a8b1a[26];
extern const char D_15a8b34[20];
extern const char D_15a8b48[14];
extern const char D_15a8b56[27];
extern const char D_15a8b71[21];
extern const char D_15a8b86[22];
extern const char D_15a8b9c[22];
extern const char D_15a8bb2[22];
extern const char D_15a8bc8[23];

struct Entry00ad4ed0 { /* derived name */
    Name name;         /* +0x0 */
    int value;         /* +0x4 */
};

static Entry00ad4ed0 D_582ccf0[] = {
    {Name(D_15a8a49, false), 0}, {Name(D_15a8a50, false), 0},
    {Name(D_15a8a5e, false), 0}, {Name(D_15a8a6c, false), 1},
    {Name(D_15a8a79, false), 1}, {Name(D_15a8a88, false), 1},
    {Name(D_15a8a97, false), 1}, {Name(D_15a8ab4, false), 1},
    {Name(D_15a8ad2, false), 2}, {Name(D_15a8ade, false), 2},
    {Name(D_15a8af9, false), 2}, {Name(D_15a8b0d, false), 4},
    {Name(D_15a8b1a, false), 4}, {Name(D_15a8b34, false), 4},
    {Name(D_15a8b48, false), 5}, {Name(D_15a8b56, false), 5},
    {Name(D_15a8b71, false), 5}, {Name(D_15a8b86, false), 6},
    {Name(D_15a8b9c, false), 6}, {Name(D_15a8bb2, false), 7},
    {Name(D_15a8bc8, false), 7}, {Name(), -1},
};

/* derived names: an entry of the table FUN_00ad4b60 makes, 0x18 bytes
 * (FUN_00ad4df0 destroys the table, leaf_00ad4df0.cpp): the name's hash at
 * +0x0, the name at +0x4, its number at +0x8, the next entry at +0x10 */
struct TableEntry00ad4b60 {   /* derived name */
    u32 hash;                 /* +0x0 */
    Name name;                /* +0x4 */
    int value;                /* +0x8 */
    TableEntry00ad4b60 *next; /* +0x10 */
};

/* FUN_00ad4b60: a new table of 16 buckets holding each name of the array
 * above with its number by the name's index, a name already there left as it
 * is (looked for by the hash alone, then entered by a second walk) */
// NONMATCHING: 619 bytes for 650 single-unit (round 1347C, 3 compiles): equal through the table's
// construction, the i64 read of the first entry and the indexed walk; left: the base takes the bucket's
// slot once (`lea rsi, [r15+rcx*8]` at 0xad4c22 and 0xad4c50) and keeps it with the new entry's
// `&next` (r9) across the block's allocation, where NameTable::setByHash indexes the bucket again (and
// the register assignment that follows). Next: the table's own insert (Table00ad4df0, leaf_00ad4df0.cpp,
// is this table) holding `Entry **slot = &buckets[hash % 16]` from the walk to the link
NameTable<TableEntry00ad4b60, 16> *FUN_00ad4b60() /* derived name */
{
    NameTable<TableEntry00ad4b60, 16> *table = new NameTable<TableEntry00ad4b60, 16>;
    for (int i = 0; D_582ccf0[i].name.index; ++i) {
        const unsigned hash = D_582ccf0[i].name.index;
        const int value = D_582ccf0[i].value;
        if (!table->findByHash(hash))
            table->setByHash(D_582ccf0[i].name, hash, value);
    }
    return table;
}
