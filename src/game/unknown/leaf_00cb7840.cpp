/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_log.h"
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_type.h"

/* the entries still in the chains let their names go and go back to the free
 * ones, chain by chain (0xcb7940 to 0xcb79da), then the blocks and the
 * chains are freed */
template <class E> inline ObjectTable00cbb0e0<E>::~ObjectTable00cbb0e0()
{
    if (count != 0 && bucketCount != 0) {
        for (unsigned i = 0; i < bucketCount; ++i) {
            for (E *entry = buckets[i]; entry;) {
                E *next = entry->next;
                entry->~E();
                entry->next = freeEntries;
                freeEntries = entry;
                entry = next;
            }
            buckets[i] = 0;
        }
        count = 0;
    }
    while (EntryBlock00cbb0e0 *block = blocks) {
        blocks = block->older;
        free(block);
    }
    releaseBlock(buckets);
}

/* the same for the properties, whose nodes are one block (0xcb7a44 to
 * 0xcb7b94) */
inline PropertyTable00cbb0e0::~PropertyTable00cbb0e0()
{
    if (count != 0 && chainCount != 0) {
        for (unsigned i = 0; i < chainCount; ++i) {
            for (PropertyNode00cb7e20 *node = chains[i]; node;) {
                PropertyNode00cb7e20 *next = node->next;
                node->~PropertyNode00cb7e20();
                node->next = freeNodes;
                freeNodes = node;
                node = next;
            }
            chains[i] = 0;
        }
        count = 0;
    }
    free(nodes);
    releaseBlock(chains);
}

/* FUN_00cb7840: a type goes while objects of it still live: the first five
 * are told to the game's output, each with its count of references and its
 * address */
Type00503fb0::~Type00503fb0()
{
    if (objects.count != 0) {
        int told = 0;
        for (Iterator it(this); !it.done(); ++told) {
            const Object016b9108 *object = it.next();
            if (told > 4)
                break;
            FUN_00c831d0(0, "Object: \"%s\" %d %08x\n", object->name.string(),
                         object->references == int(0xdeadc0de) ? 0 : object->references, object);
        }
    }
}
