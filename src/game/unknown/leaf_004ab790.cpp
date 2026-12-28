/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_findnode.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_target004ad600.h"

/* derived names: the node of a name under the target's own. The map at
 * +0x108 keeps the object's name found the last time: while that object can
 * still be used, is a node, has bit 0 of its +0x24 set and carries the name
 * asked for, it is the answer. Else the tree is searched under the world's
 * reader lock and what is found put in the map. Called by the handlers of the
 * markers (FUN_004ad190 and four more) and by FUN_004aba80 (0x4abbf9). */
Object016b85e0 *FUN_004ab790(Object016a9fe8 *target, const Name &name) /* derived name */
{
    NameTable<Entry016a9fe8_108, 16> &table = target->table108;
    const unsigned hash = name.index;
    if (const Entry016a9fe8_108 *kept = table.findByHash(hash)) {
        Object016b9108 *object = usableNamed(kept->value);
        if (object && object->isKindOf(D_5939080)) {
            Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
            if ((node->unknown24 & 1) && node->name210.index == hash)
                return node;
        }
    }
    Object016b85e0 *found = findNode(name, target->node);
    if (!found)
        return 0;
    if (Entry016a9fe8_108 *kept = table.findByHash(hash)) {
        kept->value = found->name;
    } else if (Entry016a9fe8_108 *entry = table.take()) {
        entry->hash = hash;
        entry->name = name;
        new (&entry->value) Name(found->name);
        entry->next = table.buckets[hash % 16];
        table.buckets[hash % 16] = entry;
        ++table.count;
    }
    return found;
}
