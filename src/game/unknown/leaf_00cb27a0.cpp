/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b8e48.h"
#include "tlg_game_vertexcluster.h"

/* the type registered as "VertexCluster" (FUN_00cac080 stores it) */
extern Type00503fb0 *D_59455a0;

/* derived name: a VertexClusterSimFade's settings handed to every
 * VertexCluster of the node (slot 7 of its class passes the node it is a
 * component of, leaf_00cabe40.cpp) and, through itself, of the node's
 * children: the two lengths when bit 0 of useFlags is set, the parameters'
 * reference when bit 1 is */
void FUN_00cb27a0(Object016b85e0 *node, Object016b8e48 *self)
{
    unsigned next = 0;
    for (Component00503fb0 *found = node->nextComponent(D_59455a0, next); found;
         found = node->nextComponent(D_59455a0, next)) {
        VertexCluster *cluster = static_cast<VertexCluster *>(found);
        if (self->useFlags & 1)
            cluster->setSimFadeLength(self->simFadeLength, self->simFadeDemoLength);
        if (self->useFlags & 2)
            cluster->param.set(self->param.get());
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00cb27a0(node->childAt(i), self);
}
