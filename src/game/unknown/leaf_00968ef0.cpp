/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00968ef0.h"

struct Object00968ef0 { /* derived name */
    u8 unknown0[0x28];
    Node00968ef0 *node; /* +0x28 */
    u8 unknown30[0x20];
    Entry00968ef0 *entries; /* +0x50 */
    u32 count;              /* +0x58 */
    int unknown5c;          /* +0x5c: while it is set slot 19 leaves the entries alone */
};

void FUN_00968ef0(Object00968ef0 *self) /* derived name */
{
    for (u32 i = 0; i < self->count; ++i) {
        Entry00968ef0 &entry = self->entries[i];
        const unsigned n = entry.items.size();
        for (unsigned j = 0; j < n; ++j)
            entry.items.at(j)->slot1();
        entry.target->slot11();
    }
}

void FUN_00968f90(Object00968ef0 *self, int value) /* derived name */
{
    for (u32 i = 0; i < self->count; ++i) {
        Entry00968ef0 &entry = self->entries[i];
        const unsigned n = entry.items.size();
        for (unsigned j = 0; j < n; ++j)
            entry.items.at(j)->slot2(value);
    }
}

extern const Type00503fb0 *D_58208d8; /* derived name: the node's type */

/* derived names: slot 19 (its pointer at 0x16b12b0): when the node at +0x28
 * is of the type D_58208d8 points to, its int at +0x4c8 is cleared and,
 * unless +0x5c is set, each entry whose flag bit 0 is set is handed to
 * FUN_0092d7e0 with the node and the value; returns 1 */
int FUN_009686b0(Object00968ef0 *self, float value) /* derived name */
{
    Node00968ef0 *node = self->node;
    if (node && node->isKindOf(D_58208d8)) {
        node->unknown4c8 = 0;
        if (!self->unknown5c)
            for (u32 i = 0; i < self->count; ++i)
                if (self->entries[i].flagse4 & 1)
                    FUN_0092d7e0(&self->entries[i], node, value);
    }
    return 1;
}

int FUN_0092d4f0(Entry00968ef0 *entry, Node00968ef0 *node,
                 u32 remaining); /* derived name: not traced */

/* derived names: slot 10 (its pointer at 0x16b1268): with no entries 0;
 * else each entry in turn is handed to FUN_0092d4f0 with the node at +0x28
 * (null unless it is of the type D_58208d8 points to) and the number of
 * entries from it on, 0 at the first that answers 0; after the last +0x5c
 * is cleared and 1 returned */
// The walk's end flagged and null selected on it (`mov sil, 1` in the loop, `xor` on each match, `cmovne`
// to null) is selnull-01's (tools/patches/llvm-3.7.1-selnull-01-bool-phi-select-null-first.patch, D98).
int FUN_00968120(Object00968ef0 *self) /* derived name */
{
    if (!self->count)
        return 0;
    Node00968ef0 *target = self->node;
    if (target && !target->isKindOf(D_58208d8))
        target = 0;
    for (u32 i = 0; i < self->count; ++i)
        if (!FUN_0092d4f0(&self->entries[i], target, self->count - i))
            return 0;
    self->unknown5c = 0;
    return 1;
}
