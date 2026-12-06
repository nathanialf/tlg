/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_type.h"

/* derived name: the type a node's parent must be of, or derive from, to
 * count as its parent in the list (`mov rdx, [0x5948eb8]` at 0xd49ca8) */
extern Type00503fb0 *D_5948eb8;

/* derived names: a node of the list below: its type at +0x18 (the parent's
 * walked), its parent at +0x38, its name at +0x210, and the four indices at
 * +0x278 this function fills: the node's own place in the list, its
 * parent's, its first child's and its next sibling's, -1 for none (all four
 * set to -1 in one quadword store first) */
struct Node00d49bb0 { /* derived name */

    /* as tlg_game_object016b9108.h's isKindOf: the wanted type read before
     * the node's (0xd49ca8, then 0xd49caf) */
    bool isKindOf(const Type00503fb0 *wanted) const /* derived name */
    {
        return ::isKindOf(type, wanted);
    }

    u8 unknown0[0x18];
    const Type00503fb0 *type; /* +0x18 */
    u8 unknown20[0x18];
    Node00d49bb0 *parent; /* +0x38 */
    u8 unknown40[0x1d0];
    Name name; /* +0x210 */
    u8 unknown214[0x64];
    short index;   /* +0x278 */
    short up;      /* +0x27a: the parent's index */
    short child;   /* +0x27c: the first child's index */
    short sibling; /* +0x27e: the next sibling's index */
};

/* derived names: an entry of the table below (leaf_00d49260.cpp's
 * Entry016ba630): a name's hash, the name and the node's index */
struct Entry00d49bb0 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name;         /* +0x4 */
    u16 value;         /* +0x8 */
    u8 unknownA[0x6];
    Entry00d49bb0 *next; /* +0x10 */
};

/* derived names: the list of the class whose vtable is at 0x16ba630
 * (leaf_00d49260.cpp): its nodes at +0x238 and the table of their indices
 * by name at +0x260, which is searched when it holds entries (`cmp dword
 * [rsi+0x478], 0`, the table's count); else the nodes are walked */
struct List00d49bb0 { /* derived name */
    u8 unknown0[0x238];
    Array05943280<Node00d49bb0 *> nodes; /* +0x238 */
    u8 unknown250[0x10];
    NameTable<Entry00d49bb0, 64> table; /* +0x260 */

    /* the index of the node of a name, -1 for none: the nodes walked
     * with an unsigned counter through at(int) (`movsxd rbx, eax` in the
     * loop at 0xd49c80) */
    short indexOf(const Name &name) const /* derived name */
    {
        if (table.size()) {
            const Entry00d49bb0 *entry = table.find(name.index);
            return entry ? entry->value : -1;
        }
        for (unsigned i = 0; i < nodes.size(); ++i)
            if (nodes.at(i)->name == name)
                return i;
        return -1;
    }
};

struct Object00d49bb0; /* derived name */

/* derived names: slot 13 of the vtable at 0x16ba630, its object not read:
 * the list's hierarchy of indices rebuilt. Each node's indices are cleared,
 * then its own index and, when its parent is of the type at 0x5948eb8, its
 * parent's index are looked up; last each node with a parent is linked in
 * as the parent's first child or after the parent's last child. */
// NONMATCHING: 132/137 in a mini with func_00503fb0.cpp (the type walk
// inlined), same size: the walk's type in rcx where the base has rdi
// (0xd49caf to 0xd49cc3), registers only. Single-unit the walk is a call.
void FUN_00d49bb0(Object00d49bb0 *, List00d49bb0 *list) /* derived name */
{
    const int count = list->nodes.size();
    for (int i = 0; i < count; ++i) {
        Node00d49bb0 *node = list->nodes[i];
        node->index = -1;
        node->up = -1;
        node->child = -1;
        node->sibling = -1;
    }
    for (int i = 0; i < count; ++i) {
        Node00d49bb0 *node = list->nodes[i];
        Node00d49bb0 *parent = node->parent;
        node->index = list->indexOf(node->name);
        node->up = parent->isKindOf(D_5948eb8) ? list->indexOf(parent->name) : -1;
    }
    for (short i = 0; i < count; ++i) {
        short up = list->nodes.at(i)->up;
        if (up < 0)
            continue;
        Node00d49bb0 *last = list->nodes.at(up);
        short next = last->child;
        if (next < 0) {
            last->child = i;
            continue;
        }
        do {
            last = list->nodes.at(next);
            next = last->sibling;
        } while (next >= 0);
        last->sibling = i;
    }
}
