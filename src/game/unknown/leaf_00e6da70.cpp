/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"

/* derived names: a reader of a frame's argument for FUN_00c8c290 and
 * FUN_00c91140 (as leaf_0034e3d0.cpp's): the argument's index from the top
 * is its number less one less the count of arguments */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int argument)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            argument - 1 -
            (int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);              /* derived name */

/* derived names: an entry of the object's table of indexes by name */
struct IndexEntry00e6da70 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    short index;            /* +0x8 */
    u8 unknowna[0x6];
    IndexEntry00e6da70 *next; /* +0x10 */
};

/* derived names: an element of the object's array: its name at +0x210 */
struct Element00e6da70 { /* derived name */
    u8 unknown0[0x210];
    Name name; /* +0x210 */
};

/* derived names: an object of the type D_5948ec8 points to: an array of
 * named elements at +0x238 and, at +0x260, a table of their indexes by
 * name (searched when it holds any) */
struct Object00e6da70 : Object016b9108 /* derived name */
{
    u8 unknown24[0x214];
    Array05943280<Element00e6da70 *> elements; /* +0x238 */
    u8 unknown250[0x10];
    NameTable<IndexEntry00e6da70, 64> indexes; /* +0x260 */

    /* derived name: the index of the element the name names, -1 for none */
    short indexOf(const Name &name) const
    {
        if (indexes.size()) {
            if (IndexEntry00e6da70 *entry = indexes.find(name.index))
                return entry->index;
            return -1;
        }
        for (unsigned i = 0; i < elements.size(); i++)
            if (elements.at(i)->name == name)
                return i;
        return -1;
    }
};

extern Type00503fb0 *D_5948ec8; /* derived name */

/* derived names: a script C function: with two arguments or more, the
 * object its first argument names (of the type D_5948ec8 points to) and a
 * name its second argument holds; pushes the index of the object's element
 * of that name (-1 for none) and returns 1, else returns 0 */
// NONMATCHING (in a mini with func_00503fb0.cpp and leaf_00c91140.cpp): 110/120, 467 bytes as the base (round 608D): left the name's release, its `mov; shl` of the index
// lifted above the push's stores (the post-RA scheduler's class)
int FUN_00e6da70(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 reader(state, 1);
    FUN_00c8c290(&reader, &read);
    if (!read || !read->isKindOf(D_5948ec8))
        return 0;
    Object00e6da70 *object = static_cast<Object00e6da70 *>(read);
    Name name;
    ArgumentReader00c8c290 nameReader(state, 2);
    FUN_00c91140(&nameReader, &name);
    if (!name.index)
        return 0;
    pushInteger(state, object->indexOf(name));
    return 1;
}
