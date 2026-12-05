/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_hks_string.h"

/* derived names: an entry of the two tables of numbers by name at +0x29a0
 * and +0x2ac0 of the object FUN_008eba90 reads (0x18 bytes) */
struct Entry008edad0 {   /* derived name */
    unsigned hash;       /* +0x0 */
    Name name;           /* +0x4 */
    float value;         /* +0x8 */
    Entry008edad0 *next; /* +0x10 */
};

typedef NameTable<Entry008edad0, 32> Table008edad0; /* derived name */

/* derived names: pushes a table of the numbers by their names: made with
 * room for the count, then for each entry its name's string (nil for none)
 * set to its value; one name is kept across the walk, the next entry found
 * before the entry is read */
// NONMATCHING: 449 bytes as the base; the first search of the buckets: the base walks them with a
// pointer (`mov rax, rbx` after FUN_00d91880, `mov r14, [rax]; add rax, 8`) and leaves the search
// to a test of the entry (its 0 set before the call), the build indexes the table (`mov r13,
// [r14+rax*8]`) and keeps it in r14; the second search and the body are the base's shape. Round 574E:
// the search as `if (entry) break` gives the same first search; a search inside next() made one
// search for both (385 bytes)
void FUN_008edad0(lua_State *state, const Table008edad0 *table) /* derived name */
{
    FUN_00d91880(state, 0, table->size());
    Name name;
    Table008edad0::Iterator it(*table);
    while (const Entry008edad0 *entry = it.next()) {
        const float value = entry->value;
        name = entry->name;
        pushString(state, name.string());
        pushNumber(state, value);
        setTable(state);
    }
}

/* derived names: the object FUN_008eba90 reads: its two tables of numbers by
 * name at +0x29a0 and +0x2ac0 (0x120 bytes apart) */
struct Named008eba90 : Object016b9108 { /* derived name */
    u8 unknown24[0x29a0 - 0x24];
    Table008edad0 table29a0; /* +0x29a0 */
    u8 unknown29a0[0x2ac0 - 0x29a0 - sizeof(Table008edad0)];
    Table008edad0 table2ac0; /* +0x2ac0 */
};

/* an entry of 8 bytes, the name first: the initializer stores the name only,
 * the destructor (0x8eda10) releases the name only (the second word not
 * traced), as func_00421aa0.cpp's Entry00421aa0 */
struct Entry008eba90 { /* derived name */

    template <size_t N> Entry008eba90(const char (&string)[N]) : name(string) {}

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

extern const char D_15aba40[18];
extern const char D_15a2b57[18];
extern const char D_159d2a6[17];
extern const Type00503fb0 *D_5814678;

/* derived names: pushes the two tables of the object one of three names
 * names (of the type the pointer at 0x5814678 holds, usable by this
 * thread), two empty tables when there is none; 0 for another index. The
 * names are a guarded static list, destroyed at exit by the array
 * destructor the compiler writes for it (0x8eda10) */
// NONMATCHING: 161 of 164 instructions, the base's size, in the whole module: the base sends each
// case's first type compare (`cmp rax, rbx; je`) straight to the tables' calls (0x8ebcf4), past the
// found object's null test that the walk's hits go through (0x8ebcef); the build sends all to the
// test. Round 682B: each case returning through a shared helper (the test in each) moved the
// registers (r15 for r12) and is no closer.
int FUN_008eba90(lua_State *state, int which) /* derived name */
{
    static Entry008eba90 D_581f778[] = {Entry008eba90(D_15aba40), Entry008eba90(D_15a2b57),
                                        Entry008eba90(D_159d2a6)};
    Named008eba90 *object;
    switch (which) {
    case 0:
        object = findNamed<Named008eba90>(D_581f778[0].name, D_5814678);
        break;
    case 1:
        object = findNamed<Named008eba90>(D_581f778[1].name, D_5814678);
        break;
    case 2:
        object = findNamed<Named008eba90>(D_581f778[2].name, D_5814678);
        break;
    default:
        return 0;
    }
    if (object) {
        FUN_008edad0(state, &object->table29a0);
        FUN_008edad0(state, &object->table2ac0);
    } else {
        FUN_00d91880(state, 0, 0);
        FUN_00d91880(state, 0, 0);
    }
    return 2;
}
