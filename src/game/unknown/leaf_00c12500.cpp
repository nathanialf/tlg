/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a table of keys, each with the end of its block in one
 * buffer: the count (+0x8), the keys (+0x10), each key's end offset (+0x18,
 * the block of key i starts where key i-1's ends, key 0's at the start) and
 * the buffer (+0x28) */
struct Table00c12500 { /* derived name */
    u8 unknown0[0x8];
    unsigned count; /* +0x8 */
    u8 unknownc[0x4];
    void **keys; /* +0x10 */
    int *ends;   /* +0x18 */
    u8 unknown20[0x8];
    char *buffer; /* +0x28 */

    /* the offset of key i's block: 0 for the first and past the end */
    int offsetOf(unsigned index) const
    {
        if (index != 0 && index < count)
            return ends[index - 1];
        return 0;
    }
};

/* derived names: a node of the list of blocks being worked: two pairs of
 * ints (+0x0/+0x8 and +0x10/+0x18, the first of each pair reset from the
 * second), a count of users (+0x11b8, taken down while it is not negative)
 * and the next node (+0x11c0) */
struct Node00c12500 { /* derived name */
    int unknown0;     /* +0x0 */
    u8 unknown4[0x4];
    int unknown8; /* +0x8 */
    u8 unknownc[0x4];
    int unknown10; /* +0x10 */
    u8 unknown14[0x4];
    int unknown18; /* +0x18 */
    u8 unknown1c[0x119c];
    int users; /* +0x11b8 */
    u8 unknown11bc[0x4];
    Node00c12500 *next; /* +0x11c0 */

    /* one user given back: the count read until it is not negative, then
     * stored less one */
    void release()
    {
        int count;
        do {
            count = users;
        } while (count < 0);
        users = count - 1;
    }
};

/* derived name: a block of the buffer: its node after a 0x18-byte header */
struct Block00c12500 { /* derived name */
    u8 unknown0[0x18];
    Node00c12500 node; /* +0x18 */
};

/* derived names: the owner: the last key found (+0x38), the table (+0x40)
 * and the first node of the list (+0x108) */
struct Owner00c12500 { /* derived name */
    u8 unknown0[0x38];
    unsigned cursor; /* +0x38 */
    u8 unknown3c[0x4];
    Table00c12500 *table; /* +0x40 */
    u8 unknown48[0xc0];
    Node00c12500 *head; /* +0x108 */

    /* whether a key is in the table: searched from the last one found and
     * then from the start, its index kept for the next search */
    bool find(void *key, unsigned *index)
    {
        for (unsigned i = cursor; i < table->count; ++i) {
            if (table->keys[i] == key) {
                cursor = i;
                *index = i;
                return true;
            }
        }
        for (unsigned i = 0; i < cursor; ++i) {
            if (table->keys[i] == key) {
                cursor = i;
                *index = i;
                return true;
            }
        }
        return false;
    }

    /* a key's block, or null */
    Block00c12500 *blockOf(void *key)
    {
        unsigned index;
        if (!find(key, &index))
            return 0;
        int offset = table->offsetOf(index);
        return reinterpret_cast<Block00c12500 *>(table->buffer + offset);
    }
};

/* derived name: a key's block taken off the head of the list: the next node
 * made the head with the block's second ints, the block's pairs reset and its
 * users given back until the count is negative */
// NONMATCHING: 3 compiles, 338/329 bytes: the bounds test `cmp count, index; jbe` (base `cmp index, count; jae`) and the users' spin: the base keeps `test ecx; js self` as one conditional self-loop, the build unswitches it into a `jmp self` block after the return (the inner loop formed at the unit stage; the base's looks formed at the link)
int FUN_00c12500(Owner00c12500 *owner, void *key)
{
    Block00c12500 *block = owner->blockOf(key);
    unsigned index;
    owner->find(key, &index);
    Node00c12500 *node = owner->head;
    if (block && node == &block->node) {
        owner->head = block->node.next;
        block->node.next = 0;
        Node00c12500 *first = owner->head;
        if (first) {
            first->unknown18 = block->node.unknown18;
            first->unknown8 = block->node.unknown8;
        }
        block->node.unknown10 = block->node.unknown18;
        node->unknown0 = block->node.unknown8;
        while (block->node.users >= 0)
            node->release();
    }
    return 0;
}
