/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a menu entry as func_0088b4e0.cpp's (0x30 bytes), seen
 * from here: its item's kind at +0x40, two scene nodes at +0x10 and +0x18,
 * its panel (a scene node) at +0x20 and the entry's offset from the panel
 * at +0x28 */
struct Item0087acf0 { /* derived name */
    u8 unknown0[0x40];
    int kind; /* +0x40: 0, 1 or 2: where the entry sits against its panel's label */
};

struct Entry008ab9e0 { /* derived name */
    u8 unknown0[8];
    Item0087acf0 *item;     /* +0x8 */
    Object016b85e0 *first;  /* +0x10 */
    Object016b85e0 *second; /* +0x18 */
    Object016b85e0 *panel;  /* +0x20 */
    float offsetX;          /* +0x28 */
    float offsetY;          /* +0x2c */
};

struct Vec2 { /* derived name: an entry's position */
    float x, y;
};

/* the child FUN_00c57870 finds in the panel, as func_0088b4e0.cpp reads it:
 * its bounds at +0x150 and +0x160 */
struct Record008acb00 { /* derived name */
    u8 unknown0[0x150];
    float unknown150; /* +0x150 */
    u8 unknown154[0xc];
    float unknown160; /* +0x160 */
};

extern const Type00503fb0 *D_59453d0; /* derived name: the type looked up */

/* derived names: half the width of the panel's label (the child of the
 * type D_59453d0 holds), on the screen's scale; zero without one */
static inline float labelHalfWidth(Object016b85e0 *panel) /* derived name */
{
    if (Record008acb00 *record =
            reinterpret_cast<Record008acb00 *>(FUN_00c57870(panel, D_59453d0, 0)))
        return (record->unknown160 - record->unknown150) * 500.0f;
    return 0.0f;
}

/* derived names: an entry's position on the screen (x from -0.96, y down
 * from 0.54, a thousand to the unit): the sum of its two nodes' when it has
 * them, else its panel's less the entry's offset, moved by half the label's
 * width to the side its kind says (1 left, 2 right; the offset moved by
 * the width, both read before the subtraction: 0x87ade9); zero otherwise. The
 * kinds are tested 2, 1, 0: written 0, 1, 2 (cookbook 17900) */
void FUN_0087acf0(Vec2 *position, const Entry008ab9e0 *entry) /* derived name */
{
    position->x = 0.0f;
    position->y = 0.0f;
    if (const Object016b85e0 *first = entry->first) {
        const Object016b85e0 *second = entry->second;
        position->x = (first->position.x + 0.96f + second->position.x) * 1000.0f;
        position->y = (first->position.y - 0.54f + second->position.y) * -1000.0f;
    } else if (Object016b85e0 *panel = entry->panel) {
        const float x = panel->position.x;
        const float y = panel->position.y;
        switch (entry->item->kind) {
        case 0:
            position->x = (x + 0.96f) * 1000.0f - entry->offsetX;
            position->y = (y - 0.54f) * -1000.0f - entry->offsetY;
            break;
        case 1:
            position->x = (x + 0.96f) * 1000.0f - (entry->offsetX + labelHalfWidth(panel));
            position->y = (y - 0.54f) * -1000.0f - entry->offsetY;
            break;
        case 2:
            position->x = (x + 0.96f) * 1000.0f - (entry->offsetX - labelHalfWidth(panel));
            position->y = (y - 0.54f) * -1000.0f - entry->offsetY;
            break;
        }
    }
}
