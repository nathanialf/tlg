/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_named008eba90.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_hks_string.h"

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

/* kindOf's walk (tlg_game_object016b9108.h, func_00503fb0.cpp) with its body
 * in this unit: the object when its type is `type` or derives from it, else
 * null. FUN_008eba90 needs the walk in line before the unit's own passes run:
 * its three cases meet in one test of the found object, and the base sends
 * each case's own-type match past that test (`je 0x8ebcf4`) and each walk's
 * hit through it (`je 0x8ebcef`). That is the unit's jump threading over one
 * join holding the three returns; with the walk inlined by the link each
 * return has a join of its own and no edge is threaded (round 1657E). */
static inline Object016b9108 *kindOfInLine(Object016b9108 *object,
                                           const Type00503fb0 *type) /* derived name */
{
    const Type00503fb0 *t = object->type;
    if (t == type)
        return object;
    do {
        t = t->parent;
        if (t == type)
            return object;
    } while (t);
    return 0;
}

/* findNamed (tlg_game_node.h) of the type D_5814678 points to, over the walk
 * above */
static inline Named008eba90 *findTables(const Name &name) /* derived name */
{
    const Type00503fb0 *type = D_5814678;
    if (type) {
        Named008eba90 *object = static_cast<Named008eba90 *>(D_17ac870[name.index].record18);
        if (object && ((object->flags16 & 4) || D_16dc098))
            return static_cast<Named008eba90 *>(kindOfInLine(object, type));
    }
    return 0;
}

/* derived names: pushes the two tables of the object one of three names
 * names (of the type the pointer at 0x5814678 holds, usable by this
 * thread), two empty tables when there is none; 0 for another index. The
 * names are a guarded static list, destroyed at exit by the array
 * destructor the compiler writes for it (0x8eda10) */
int FUN_008eba90(lua_State *state, int which) /* derived name */
{
    static Entry008eba90 D_581f778[] = {Entry008eba90(D_15aba40), Entry008eba90(D_15a2b57),
                                        Entry008eba90(D_159d2a6)};
    Named008eba90 *object;
    switch (which) {
    case 0:
        object = findTables(D_581f778[0].name);
        break;
    case 1:
        object = findTables(D_581f778[1].name);
        break;
    case 2:
        object = findTables(D_581f778[2].name);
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
