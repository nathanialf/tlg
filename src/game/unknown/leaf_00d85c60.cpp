/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_5948b00; /* derived name */

/* derived names: what the walk looks for and what it found: the last
 * object whose name holds the text of the name at +0x10 */
struct Search00d85c60 { /* derived name */
    u8 unknown0[0x8];
    Object016b9108 *found; /* +0x8 */
    Name name;             /* +0x10 */
};

/* derived names: every object, of the type the pointer at 0x5948b00
 * holds, of a node and of the nodes under it whose name holds the wanted
 * text is noted in the search, the last one staying. Called from
 * FUN_00d826c0 and by itself. */
void FUN_00d85c60(Object016b85e0 *node, Search00d85c60 *search) /* derived name */
{
    int index = 0;
    while (Object016b9108 *object = FUN_00c57870(node, D_5948b00, &index)) {
        if (strstr(object->name.string(), search->name.string()))
            search->found = object;
    }
    for (index = 0; unsigned(index) < node->children.size(); ++index)
        FUN_00d85c60(node->childAt(index), search);
}
