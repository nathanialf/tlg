/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a virtual method that passes its argument on to FUN_0080b3d0
 * as a tail call, the object unused; slot 1 of the vtable at 0x16ae3d0 (its
 * pointer at 0x16ae3e8), no storing constructor listed. The argument is
 * the node FUN_0080b3d0 links the children of; the return type is not
 * traced. Class and method unknown. */
struct Object0080b3c0;

/* the node whose children FUN_0080b3d0 links (leaf_0080b3d0.cpp) */
struct Node0080b3d0;
void FUN_0080b3d0(Node0080b3d0 *node); /* derived name */

void FUN_0080b3c0(Object0080b3c0 *self, void *argument) /* derived name */
{
    FUN_0080b3d0(static_cast<Node0080b3d0 *>(argument));
}
