/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016af280.h"
#include "tlg_game_object016af2d8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object01372e50.h"

/* derived names: the game record at 0x57c9390 as this unit reads it: the
 * MenuManager (Object016af2d8) at +0xd0 */
struct Record0087aab0 /* derived name */
{
    u8 unknown0[0xd0];
    Object016af2d8 *menuManager; /* +0xd0 */
};

extern Record0087aab0 *D_57c9390;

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
void FUN_0087a660(Object016cc378 *entry, const Vec2 *position)
{
    if (entry->root.get()) {
        entry->root.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        entry->layout.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        entry->panel.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        Object016af280 *layout =
            reinterpret_cast<Object016af280 *>(entry->layout.get()->component(D_581e430));
        entry->root.get()->setPosition(
            Float4A((position->x + entry->offset.x) * 0.001f + layout->offset40.x,
                    (position->y + entry->offset.y) * 0.001f + layout->offset40.y,
                    layout->offset40.z, 1.0f));
        float shift = 0.0f;
        if (layout->align50 == 1)
            shift = panelWidth(entry->panel.get()) * 0.5f;
        else if (layout->align50 == 2)
            shift = panelWidth(entry->panel.get()) * -0.5f;
        entry->layout.get()->setPosition(Float4A(shift, 0.0f, 0.0f, 1.0f));
        return;
    }
    if (!entry->panel.get())
        return;
    const float z = entry->panel.get()->position.z;
    Float4A point(0.0f, 0.0f, z, 1.0f);
    const int align = entry->item.get()->aligment;
    if (align == 0)
        point = screenPoint(position->x + entry->offset.x, position->y + entry->offset.y, z);
    else if (align == 1)
        point = screenPoint(position->x + entry->offset.x + textWidth(entry->panel.get()) * 500.0f,
                            position->y + entry->offset.y, z);
    else if (align == 2)
        point = screenPoint(position->x + entry->offset.x - textWidth(entry->panel.get()) * 500.0f,
                            position->y + entry->offset.y, z);
    entry->panel.get()->setPosition(point);
}

/* derived name: the entry's item looked up again by its name among the
 * menu's items (none when no item has it), then the entry placed at the
 * item's position */
void FUN_0087aab0(Object016cc378 *entry) /* derived name */
{
    if (entry->item.get()->keyName.index != 0) {
        const Array01343a80<Ref00503fb0<Object016cc308>> &items =
            D_57c9390->menuManager->setting()->uiPartsInfoParams;
        const Name name = entry->item.get()->keyName;
        Object016cc308 *found = 0;
        for (unsigned i = 0; i < items.size(); ++i) {
            if (items.at(i).get()->keyName == name) {
                found = items.at(i).get();
                break;
            }
        }
        entry->item = Ref00503fb0<Object016cc308>(found);
    }
    Vec2 position = entry->item.get()->initPos;
    FUN_0087a660(entry, &position);
}
