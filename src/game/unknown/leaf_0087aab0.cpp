/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016af280.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a menu item as an entry holds it: counted, its name at
 * +0x28 and its position at +0x38 */
struct Vec2 { /* derived name: an entry's position */
    float x, y;
};

struct Item0087aab0 : Object016b9108 /* derived name */
{
    u8 unknown24[0x4];
    Name name28; /* +0x28 */
    u8 unknown2c[0xc];
    Vec2 position38; /* +0x38 */
    int align40;     /* +0x40: how the entry's text is aligned (FUN_0087a660) */
};

/* derived names: the menu's items, a scene node's component array as
 * seen from here (+0x58, its count at +0x60), read at a signed index */
struct Items0087aab0 /* derived name */
{
    u8 unknown0[0x58];
    Item0087aab0 **items; /* +0x58 */
    unsigned count;       /* +0x60 */

    Item0087aab0 *at(int index) const /* derived name */
    {
        return items[index];
    }
};

/* derived names: the game record at 0x57c9390, its member at +0xd0 and
 * that one's menu items at +0x238 */
struct Member057c9390_d0 /* derived name */
{
    u8 unknown0[0x238];
    Items0087aab0 *items238; /* +0x238 */
};

struct Record0087aab0 /* derived name */
{
    u8 unknown0[0xd0];
    Member057c9390_d0 *unknownd0; /* +0xd0 */
};

extern Record0087aab0 *D_57c9390;

/* derived name: a menu entry as func_0088b4e0.cpp's, its item held by a
 * counted reference at +0x8 */
struct Entry008ab9e0 /* derived name */
{
    u8 unknown0[0x8];
    Ref00503fb0<Item0087aab0> item; /* +0x8 */
    /* +0x10 to +0x20: the entry's scene nodes: the one placed, the one
     * holding the layout component, the panel of its text (func_0088b4e0.cpp's
     * panel); +0x28, the offset added to the position the entry is given */
    Object016b85e0 *root10;
    Object016b85e0 *layout18;
    Object016b85e0 *panel20;
    Vec2 offset28;
};

/* derived names: the type of the layout component, Object016af280 (its
 * creator leaves it for Object016b9108's constructor, leaf_00879700.cpp),
 * and the type of the panel's child that holds the text's bounds */
extern const Type00503fb0 *D_581e430;
extern const Type00503fb0 *D_59453d0;

/* derived names: the panel's child as this unit reads it: the text's left
 * and right bounds at +0x150 and +0x160 (func_0088b4e0.cpp's Record008acb00) */
struct Bounds0087a660 { /* derived name */
    u8 unknown0[0x150];
    float left; /* +0x150 */
    u8 unknown154[0xc];
    float right; /* +0x160 */
};

/* derived name: the bounds of the panel's text, null for none */
static inline Bounds0087a660 *textBounds(Object016b85e0 *panel)
{
    return reinterpret_cast<Bounds0087a660 *>(FUN_00c57870(panel, D_59453d0, 0));
}

/* derived name: the width of the panel's text, 0 for none */
static inline float textWidth(Object016b85e0 *panel)
{
    if (Bounds0087a660 *bounds = textBounds(panel))
        return bounds->right - bounds->left;
    return 0.0f;
}

/* derived name: the width of the text of a panel, 0 without one */
static inline float panelWidth(Object016b85e0 *panel)
{
    return panel ? textWidth(panel) : 0.0f;
}

/* derived name: a point of the menu in the panel's screen space: x from
 * -0.96, y down from 0.54, a thousandth of a unit each */
static inline Float4A screenPoint(float x, float y, float z)
{
    return Float4A(x * 0.001f - 0.96f, 0.54f - y * 0.001f, z, 1.0f);
}

/* derived name: the entry placed at a position: with a node to place, the
 * three nodes reset to the origin, the node placed at the position (with
 * the entry's offset, a thousandth of a unit) plus the layout component's
 * offset and the layout node moved by half the text's width as the
 * component aligns it (2 left, 1 right); without one, the text's panel
 * placed in screen space as the item aligns it (2, 1 and 0; any other
 * alignment at the origin), its depth kept */
// NONMATCHING: 1110 bytes for 1103, 186/225 in a module with func_00503fb0.cpp (single unit the type
// walk of component() is a call): the base keeps the w store and the flag's `or` of the last two
// placements in one tail (0x87aa94: `mov dword [rax+0xfc], 1.0; or byte [rax+0x20], 1`, the layout
// node's 0 at +0xf4 and +0xf8 stored apart); here the layout node's +0xf8 and +0xfc are merged into
// one quadword store and each placement keeps its own tail; and the zero point's two registers are
// made in the other order (round 1297D, 4 compiles)
void FUN_0087a660(Entry008ab9e0 *entry, const Vec2 *position)
{
    if (entry->root10) {
        entry->root10->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        entry->layout18->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        entry->panel20->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        Object016af280 *layout =
            reinterpret_cast<Object016af280 *>(entry->layout18->component(D_581e430));
        entry->root10->setPosition(
            Float4A((position->x + entry->offset28.x) * 0.001f + layout->offset40.x,
                    (position->y + entry->offset28.y) * 0.001f + layout->offset40.y,
                    layout->offset40.z, 1.0f));
        float shift = 0.0f;
        if (layout->align50 == 1)
            shift = panelWidth(entry->panel20) * 0.5f;
        else if (layout->align50 == 2)
            shift = panelWidth(entry->panel20) * -0.5f;
        entry->layout18->setPosition(Float4A(shift, 0.0f, 0.0f, 1.0f));
        return;
    }
    if (!entry->panel20)
        return;
    const float z = entry->panel20->position.z;
    Float4A point(0.0f, 0.0f, z, 1.0f);
    const int align = entry->item.get()->align40;
    if (align == 0)
        point = screenPoint(position->x + entry->offset28.x, position->y + entry->offset28.y, z);
    else if (align == 1)
        point = screenPoint(position->x + entry->offset28.x + textWidth(entry->panel20) * 500.0f,
                            position->y + entry->offset28.y, z);
    else if (align == 2)
        point = screenPoint(position->x + entry->offset28.x - textWidth(entry->panel20) * 500.0f,
                            position->y + entry->offset28.y, z);
    entry->panel20->setPosition(point);
}

/* derived name: the entry's item looked up again by its name among the
 * menu's items (none when no item has it), then the entry placed at the
 * item's position */
void FUN_0087aab0(Entry008ab9e0 *entry) /* derived name */
{
    if (entry->item.get()->name28.index != 0) {
        Items0087aab0 *items = D_57c9390->unknownd0->items238;
        const Name name = entry->item.get()->name28;
        Item0087aab0 *found = 0;
        for (unsigned i = 0; i < items->count; ++i) {
            if (items->at(i)->name28 == name) {
                found = items->at(i);
                break;
            }
        }
        entry->item = Ref00503fb0<Item0087aab0>(found);
    }
    Vec2 position = entry->item.get()->position38;
    FUN_0087a660(entry, &position);
}
