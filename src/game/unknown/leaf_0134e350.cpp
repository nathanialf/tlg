/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: a 32-byte record of a list FUN_003806f0 fills (its array
 * at +0x160 of the caller's object): the node it was given, a second
 * pointer (null from that caller), then a word, a count and a flag
 * cleared. Not traced further. */
struct Record0134e350 {
    Record0134e350(void *node, void *parent)
        : node(node), parent(parent), unknown10(0), unknown18(0), flag1c(false)
    {
    }

    void *node;
    void *parent;
    u64 unknown10;
    u32 unknown18;
    bool flag1c;
};

/* derived name: a record appended for a node while the list holds fewer
 * than 512, the new record returned; null when the list is full. */
Record0134e350 *FUN_0134e350(Array05943280<Record0134e350> *list, void *node,
                             void *parent) /* derived name */
{
    if (list->size() >= 512)
        return 0;
    list->push(Record0134e350(node, parent));
    return &list->at(list->size() - 1);
}
