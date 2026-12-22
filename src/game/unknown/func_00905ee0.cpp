/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_renderable008f3650.h"

/* derived names: FUN_00905ee0 and FUN_009060e0 (called by FUN_00903c90
 * at 0x904179 and 0x90447b, each with an empty array on its frame)
 * gather, depth first from a node, each node's first component of one type
 * (the type the pointer at 0x581b798 holds, and the one at 0x5948180) into
 * the array: the node's components scanned under its reader count, then
 * each child under a reference of its own. The children's array is read
 * once (its end formed before the first call); a null node adds nothing,
 * but its children are read all the same. The type is each function's own:
 * the two bodies differ in nothing else. */
extern const Type00503fb0 *D_581b798; /* derived name */
extern Type00503fb0 *D_5948180;       /* derived name */

// NONMATCHING: the reader count's exits: the base leaves the component search
// through one `lock dec dword [r14+0x30]` block (its address formed again
// after `lea rdi, [r14+0x30]` for FUN_01331c10) with the found component
// tested after it; this build keeps the address in r15 and threads the null
// result through a decrement of its own on each exit (the brief's class of
// the count's address formed twice); 17/140, 492 bytes against 508. The
// same in FUN_009060e0.
void FUN_00905ee0(Array05943280<Object01343880 *> *found, Object016b85e0 *node) /* derived name */
{
    if (node) {
        if (Object01343880 *component = node->findComponent(D_581b798))
            found->push(component);
    }
    for (Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                     *end = child + node->children.size();
         child != end; ++child) {
        Ref00503fb0<Object016b9108> held(*child);
        FUN_00905ee0(found, static_cast<Object016b85e0 *>(held.get()));
    }
}

void FUN_009060e0(Array05943280<Object01343880 *> *found, Object016b85e0 *node) /* derived name */
{
    if (node) {
        if (Object01343880 *component = node->findComponent(D_5948180))
            found->push(component);
    }
    for (Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                     *end = child + node->children.size();
         child != end; ++child) {
        Ref00503fb0<Object016b9108> held(*child);
        FUN_009060e0(found, static_cast<Object016b85e0 *>(held.get()));
    }
}

/* derived names: FUN_00906400 (called by FUN_00904bb0 and by itself) grows
 * a box, depth first from a node, by the world bounds of every node that
 * shows: the node's renderables (the components of D_5948180's type) are
 * scanned under its reader count, and each one that is not of the type
 * D_59385b8 points to, whose flags at +0x38 have neither bit 0 nor bit 8
 * set, and whose own node is there with its int at +0x21c set, takes the
 * box's minimum and maximum to that node's "worldMin" and "worldMax"; then
 * each child (its count read again after each call) */
extern const Type00503fb0 *D_59385b8; /* derived name */

struct Box00906400 { /* derived name */
    Float4A min;     /* +0x0 */
    Float4A max;     /* +0x10 */
};

void FUN_00906400(Object016b85e0 *node, Box00906400 *box) /* derived name */
{
    if (!node)
        return;
    unsigned next = 0;
    for (Object01343880 *found = node->nextComponent(D_5948180, next); found;
         found = node->nextComponent(D_5948180, next)) {
        Renderable008f3650 *renderable = static_cast<Renderable008f3650 *>(found);
        if (renderable->type == D_59385b8 || (renderable->renderableFlags & 0x101))
            continue;
        Object016b85e0 *shown = renderable->node;
        if (!shown || !shown->unknown21c)
            continue;
        const Float4A &low = shown->worldMin;
        const float minX = box->min.x < low.x ? box->min.x : low.x;
        const float minY = box->min.y < low.y ? box->min.y : low.y;
        const float minZ = box->min.z < low.z ? box->min.z : low.z;
        box->min.x = minX;
        box->min.y = minY;
        box->min.z = minZ;
        const Float4A &high = shown->worldMax;
        const float maxX = box->max.x > high.x ? box->max.x : high.x;
        const float maxY = box->max.y > high.y ? box->max.y : high.y;
        const float maxZ = box->max.z > high.z ? box->max.z : high.z;
        box->max.x = maxX;
        box->max.y = maxY;
        box->max.z = maxZ;
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00906400(node->childAt(i), box);
}
