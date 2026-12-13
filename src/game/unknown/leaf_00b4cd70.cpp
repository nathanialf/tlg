/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6788.h"

extern Type00503fb0 *D_5939080;       /* derived name: the scene node's type */
extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived names: the component of the type the pointer at 0x5946a58 holds,
 * read for its vector at +0x130 (as leaf_007a88e0.cpp's) */
struct Mover00b4cfc0 : Component00503fb0 { /* derived name */
    u8 unknown34[0xfc];
    Float4A unknown130; /* +0x130 */
};

Object016b6788::~Object016b6788()
{
    pool.shutdown();
}

/* while bit 0 of +0x24 is set: the node the name at +0x240 names, held by a
 * counted reference, when its own bit 0 of +0x24 is set, moves this object
 * to its +0x120 (FUN_00c57c10) and gives its component of D_5946a58's type's
 * vector at +0x130 to +0x250. The search is the node's own under its reader
 * count, the drop through the count's address (`lea r15, [r14+0x30]`) */
void Object016b6788::FUN_00b4cfc0()
{
    if (!(unknown24 & 1) || refEntityName.index == 0)
        return;
    Object016b85e0 *node = findNamed<Object016b85e0>(refEntityName, D_5939080);
    if (!node)
        return;
    Ref00503fb0<Object016b85e0> held(node);
    if (node->unknown24 & 1) {
        FUN_00c57c10(this, &node->unknown120);
        Mover00b4cfc0 *mover = static_cast<Mover00b4cfc0 *>(node->findComponent(D_5946a58));
        if (mover)
            velocity = mover->unknown130;
    }
}
