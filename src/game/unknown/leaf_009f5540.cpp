/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b6c20.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived name: the reference made to hold the node's component of
 * D_5946a58's type: emptied when there is no node, left alone when it
 * already holds a component of that node */
// NONMATCHING: 118/131 in a module with func_00503fb0.cpp (isKindOf inlined
// there), 465 bytes as the base's (3 compiles): the reference and the node
// swap r14 and r15 (the base keeps the node in r15); every instruction else
// is the base's. With the node passed as `void *` the drop's address was kept
// in a register of its own (12/132): the parameter is the node's type.
void FUN_009f5540(Ref00503fb0<Object016b9108> *reference, Object016b85e0 *node)
{
    if (!node) {
        reference->clear();
        return;
    }
    Component00503fb0 *held = static_cast<Component00503fb0 *>(reference->get());
    if (held && held->node == node)
        return;
    reference->set(node->component(D_5946a58));
}
