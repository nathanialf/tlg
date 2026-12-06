/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: pushes the first child, else the
 * first grandchild, of the node at +0x358 of the component of the type
 * D_57d4a68 points to (the component of the node the first argument holds)
 * that has a record under the key at 0x57cb0d8, when that node has bit 0
 * of its +0x24 set; else nil. Returns 1. The children are counted as an
 * int (`movsxd; test; jle` at 0x469e73), the grandchildren unsigned
 * (`mov r13d, [rax+0x48]; test r13, r13; je` at 0x469f01). */
struct Record002a45c0;

struct Component00469d40 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x2cc];
    Object016b85e0 *unknown358; /* +0x358 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern const Name D_57cb0d8;    /* derived name: the key of the node's record */

Record002a45c0 *FUN_002a45c0(Object016b85e0 *node, const Name *key,
                             int unknown2); /* derived name */

/* derived name: the node's first child with a record under the key, the
 * children and their count read once (`mov r14, [rax+0x40]` and `mov r13d,
 * [rax+0x48]` before the loop at 0x469f20) */
static inline Object016b85e0 *childWithRecord(const Object016b85e0 *node)
{
    const Ref00503fb0<Object016b85e0> *end = node->children + node->childCount;
    for (const Ref00503fb0<Object016b85e0> *it = node->children; it != end; ++it) {
        Object016b85e0 *child = it->get();
        if (FUN_002a45c0(child, &D_57cb0d8, 1))
            return child;
    }
    return 0;
}

// NONMATCHING: in a mini with func_00503fb0.cpp 138/155 at 588 bytes: only the registers of the
// component lookup's loop (count, index and found in eax, ecx, edx where the base has ecx, edx,
// eax; leaf_00468c40.cpp's second lookup is the same class)
int FUN_00469d40(lua_State *state) /* derived name */
{
    Object016b85e0 *found = 0;
    if (Object016b9108 *object = nodeArgument(state)) {
        Component00469d40 *component = static_cast<Component00469d40 *>(
            static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
        if (component) {
            Object016b85e0 *parent = component->unknown358;
            if (parent && (parent->unknown24 & 1)) {
                const int count = parent->childCount;
                for (int i = 0; i < count; ++i) {
                    Object016b85e0 *child = parent->children[i].get();
                    if (FUN_002a45c0(child, &D_57cb0d8, 1)) {
                        found = child;
                        break;
                    }
                }
                if (!found) {
                    const int count = parent->childCount;
                    for (int i = 0; i < count && !found; ++i)
                        found = childWithRecord(parent->children[i].get());
                }
            }
        }
    }
    FUN_00c89360(state, found);
    return 1;
}
