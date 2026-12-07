/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: the node a name's index names, of the type D_5939080
 * points to (or one derived from it), usable by this thread, else null */
static inline Object016b85e0 *namedNode(unsigned index) /* derived name */
{
    if (const Type00503fb0 *type = D_5939080) {
        Object016b9108 *object = static_cast<Object016b9108 *>(D_17ac870[index].record18);
        if (object && ((object->flags16 & 4) || D_16dc098))
            return static_cast<Object016b85e0 *>(kindOf(object, type));
    }
    return 0;
}

/* derived names: FUN_008d9380 ("MSChangeParent" with mode 0, FUN_008d6330;
 * mode 1 from FUN_008d6460): the nodes the two names' indices name; with
 * both, the child's scale set to ones, its transform set (flags 1) to the
 * parent's (mode 1) or, given the parent, to its own (mode 0), each brought
 * up to date first, then its scale put back. Returns 1, or 0 without
 * both. */
// NONMATCHING: 670 bytes for 669 in a mini with func_00503fb0.cpp (3 compiles): the flow, the calls,
// the locks and the frame are the base's; register allocation: the build keeps the name table's
// address in rbx across both lookups and spills the child (`[rbp-0xa0]`), the base keeps it in rcx,
// parks it in rbx only over the first thread-flag call, and holds the child in rbx; the result is in
// ebx here, in eax in the base (`xor eax, eax` before the lookups).
int FUN_008d9380(unsigned child, unsigned parent, int mode) /* derived name */
{
    Object016b85e0 *node = namedNode(child);
    Object016b85e0 *newParent = namedNode(parent);
    if (!node || !newParent)
        return 0;
    Float4A saved = reinterpret_cast<const Float4Data &>(node->worldScale);
    Float4A one(1.0f, 1.0f, 1.0f, 1.0f);
    FUN_00c581c0(node, &one);
    Matrix0082abe0 transform;
    if (mode) {
        updateTransform(newParent);
        transform = localTransform(newParent);
    } else {
        updateTransform(node);
        transform = localTransform(node);
        FUN_00c55dd0(node, newParent, 0);
    }
    FUN_00c587f0(node, &transform, 1);
    FUN_00c581c0(node, &saved);
    return 1;
}
