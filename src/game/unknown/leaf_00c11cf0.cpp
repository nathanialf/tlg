/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_device_thunk.h"
#include "tlg_game_propertytable0139e980.h"

/* derived names: two property keys (named slots read by FUN_00c11cf0) */
extern u32 D_594996c;
extern u32 D_5949970;

/* derived name: whether the node is in the list, and its index */
static inline bool findNode(const NodeList583950 *list, const Node583950 *node, unsigned *index)
{
    for (unsigned i = 0; i < list->count; ++i) {
        if (list->items[i] == node) {
            *index = i;
            return true;
        }
    }
    return false;
}

/* derived name: the two words a node's list holds for it written into the
 * owner's property table (+0x100), at the slots named D_594996c and D_5949970 */
// NONMATCHING: 98 instructions against 100, 295 bytes against 327 in a mini with leaf_0139eae0.cpp (round
// 2172B). The search is an inline function (its loop is rotated before it is taken in line, so the index's
// test against the count in valueAt stays, 0x11d56), and with FUN_0139e980 in the module the table's count
// alone is read again after a store. Left: the search's counter is the index less one in the base
// (`mov ecx, -1; lea eax, [rcx + 1]`, LoopStrengthReduce's choice); the table's keys are loaded before the wanted key,
// its data before the stored word (references for both in the cursor's members changed nothing).
void FUN_00c11cf0(FrameOwnerBase583950 *self, Node583950 *node,
                  NodeList583950 *list) /* derived name */
{
    unsigned index;
    if (!findNode(list, node, &index))
        return;
    const u32 *values = reinterpret_cast<const u32 *>(list->valueAt(index));
    if (!values)
        return;
    PropertyCursor0139e980 cursor;
    FUN_0139e980(&cursor, static_cast<PropertyTable0139e980 *>(self->unknown100));
    if (cursor.find(D_594996c))
        cursor.set(values[0]);
    if (cursor.find(D_5949970))
        cursor.set(values[1]);
}
