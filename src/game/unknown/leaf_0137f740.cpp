/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names throughout: an object with an array of counted references
 * that another thread may replace (+0x30) and a value at +0x48, set from a
 * source holding the same at +0x58 and +0x48. The classes of the referenced
 * objects are not traced. */
class Item0137f740 : public Counted00c14bc0
{
};

typedef AtomicRef0045c470<Item0137f740> ItemRef0137f740;

struct Source0137f740 {
    u8 unknown0[0x48];
    u32 value48; /* +0x48 */
    u8 unknown4c[0xc];
    Array05943280<ItemRef0137f740> items; /* +0x58 */
};

struct Object0137f740 {
    u8 unknown0[0x30];
    Array05943280<ItemRef0137f740> items; /* +0x30 */
    u32 value48;                          /* +0x48 */
};

/* the source's references and value copied; nothing for no source. The size
 * is given by setSize(): inferred from the growth, which has no test of the
 * block's tag (0x137f850) where resize()'s has one (ownerOfBlock(),
 * tlg_game_block.h) */
void FUN_0137f740(Object0137f740 *object, const Source0137f740 *source)
{
    if (!source)
        return;
    object->items.setSize(source->items.size());
    for (u32 i = 0; i < object->items.size(); ++i)
        object->items.at(i) = source->items.at(i);
    object->value48 = source->value48;
}
