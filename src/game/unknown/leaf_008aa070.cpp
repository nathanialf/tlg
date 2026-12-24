/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object01372e50.h"

extern const Type00503fb0 *D_59453d0; /* derived name: the type of Object016d16a0, "Mesh" */

void FUN_0087acf0(Vec2 *position, const Object016cc378 *entry); /* derived name */
void FUN_0087a660(Object016cc378 *entry, const Vec2 *position); /* derived name */

/* derived names: the menu FUN_00886dc0 builds, as this function reads it:
 * its entries at +0xf8, 48 bytes each, searched by their items' names */
struct Menu008aa070 { /* derived name */
    u8 unknown0[0xf8];
    Object016cc378 *entries; /* +0xf8 */
    unsigned entryCount;     /* +0x100 */

    int indexOf(unsigned id) const /* derived name */
    {
        for (unsigned i = 0; i < entryCount; i++)
            if (entries[i].item.get()->keyName.index == id)
                return i;
        return -1;
    }

    Object016cc378 *entry(int i) /* derived name */
    {
        return i < 0 ? 0 : &entries[i];
    }
};

/* derived names: the creating function's closure (FUN_00886dc0 calls this
 * at 0x8883b9 and 0x88a312): the menu and a flag, each captured by
 * reference (0x8aa0a1, 0x8aa1ce) */
struct Place008aa070 { /* derived name */
    Menu008aa070 **menu;
    bool *raised; /* +0x8 */
};

/* two entries placed at the position of the selected one, three lower when
 * the flag is set, then either side of it by half the width of its text and
 * twelve (as func_0088b4e0.cpp's FUN_008acb00 places its own) */
void FUN_008aa070(Place008aa070 *closure, unsigned selectedId, unsigned firstId, /* derived name */
                  unsigned secondId)
{
    Menu008aa070 *menu = *closure->menu;
    Object016cc378 *selected = menu->entry(menu->indexOf(selectedId));
    Object016cc378 *first = menu->entry(menu->indexOf(firstId));
    Object016cc378 *second = menu->entry(menu->indexOf(secondId));
    Vec2 position;
    FUN_0087acf0(&position, selected);
    float gap = 12.0f;
    if (selected->panel.get()) {
        if (const Object016b85e0 *mesh = FUN_00c57870(selected->panel.get(), D_59453d0, 0))
            gap = (mesh->localMax.x - mesh->localMin.x) * 500.0f + 12.0f;
    }
    if (*closure->raised)
        position.y += 3.0f;
    FUN_0087a660(first, &position);
    FUN_0087a660(second, &position);
    Vec2 left = {position.x + gap, position.y};
    FUN_0087a660(first, &left);
    Vec2 right = {position.x - gap, position.y};
    FUN_0087a660(second, &right);
}
