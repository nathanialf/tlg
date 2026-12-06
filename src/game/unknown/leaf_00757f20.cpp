/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: an object of the type D_5945c88 points to (or of one
 * derived from it): a point per slot from +0x60, 16 bytes each, read
 * unaligned */
struct Points05945c88 : public Object016b9108 { /* derived name */
    u8 unknown24[0x3c];
    Float4 points[1]; /* +0x60 */
};

/* derived names: a component of the type D_5945c18 points to (or of one
 * derived from it): an object holding a point per slot at +0x60 and a
 * component per slot at +0x78, whose node gives the slot's place */
struct Component05945c18 { /* derived name */
    u8 unknown0[0x60];
    Object016b9108 *points; /* +0x60 */
    u8 unknown68[0x10];
    Component00503fb0 *slots[1]; /* +0x78 */
};

extern Type00503fb0 *D_5945c18; /* derived name: the type of Component05945c18 */
extern Type00503fb0 *D_5945c88; /* derived name: the type of Points05945c88 */

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived names: the place of a node's slot: without a component of
 * D_5945c18's type the node's own point at +0x120; else the slot's point
 * (the origin with w 1 when the component's points are not of D_5945c88's
 * type) turned by the rotation of the slot component's node and moved to
 * that node's point, its w kept */
// NONMATCHING: 32/107 in a mini with func_00503fb0.cpp (round 1183C, 3 compiles; isKindOf and the component
// search are the link's inlines, so single-unit is no measure): the void and out pointer are the base's (no `mov
// rax, r15`); left: the points object's type walk (the base keeps a "not found" byte, `mov dl, 1`, and picks the
// object with `cmovne` after the walk; isKindOf or kindOf here thread the object through the walk's edges), the
// slot's point copied as four dword moves where the base loads it with one `vmovups` and stores the chosen vector
// once (`vmovaps` for the origin), and the final adds' operands the other way round
void FUN_00757f20(Float4 *place, Object016b85e0 *node, unsigned slot) /* derived name */
{
    Component05945c18 *component =
        reinterpret_cast<Component05945c18 *>(node->component(D_5945c18));
    if (!component) {
        *place = reinterpret_cast<const Float4 &>(node->unknown120);
        return;
    }
    Component00503fb0 *held = component->slots[slot];
    Points05945c88 *points = component->points->isKindOf(D_5945c88)
                                 ? static_cast<Points05945c88 *>(component->points)
                                 : 0;
    Object016b85e0 *holder = held ? held->node : 0;
    const Float4A point = points
                              ? Float4A(reinterpret_cast<const Float4Data &>(points->points[slot]))
                              : Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Float4A turned;
    FUN_01343bb0(&turned, point, holder->unknown140);
    *place = Float4(turned.x + holder->unknown120.x, turned.y + holder->unknown120.y,
                    turned.z + holder->unknown120.z, turned.w);
}
