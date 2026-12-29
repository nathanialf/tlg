/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_component002a45c0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: pushes the first child, else the
 * first grandchild, of the node at +0x358 of the component of the type
 * D_57d4a68 points to (the component of the node the first argument holds)
 * that has a record under the key at 0x57cb0d8, when that node has bit 0
 * of its +0x24 set; else nil. Returns 1. The children are counted as an
 * int (`movsxd; test; jle` at 0x469e73), the grandchildren unsigned
 * (`mov r13d, [rax+0x48]; test r13, r13; je` at 0x469f01). */
struct Component00469d40 : Object01343880 { /* derived name */
    u8 unknown34[0x324];
    Object016b85e0 *unknown358; /* +0x358 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern const Name D_57cb0d8;    /* derived name: the key of the node's record */

/* derived name: the node's first child with a record under the key, the
 * children and their count read once (`mov r14, [rax+0x40]` and `mov r13d,
 * [rax+0x48]` before the loop at 0x469f20) */
static inline Object016b85e0 *childWithRecord(const Object016b85e0 *node)
{
    const Ref00503fb0<Object016b9108> *end = node->children.begin() + node->children.size();
    for (const Ref00503fb0<Object016b9108> *it = node->children.begin(); it != end; ++it) {
        Object016b85e0 *child = static_cast<Object016b85e0 *>(it->get());
        if (FUN_002a45c0(child, &D_57cb0d8, 1))
            return child;
    }
    return 0;
}

// NONMATCHING: 145/155 at the base's 588 bytes, every instruction in its place: only the registers of the component
// look-up's loop (found, count and index in rcx, eax, edx where the base has rax, ecx, edx). The allocator takes the
// longer range first and found is 588 slots against the count's 590; the base's is two slots longer or its rivals
// shorter (the class of FUN_00468c40, FUN_0075e810 and FUN_00ad78e0). The second loop's result is declared after its
// index: the base asks the count before it (0x469f51, then 0x469f57), the order of the two phis in the loop's header
// Round 2998D (r880): the component as `object ? ... : 0`, tested behind, gives the same code, 145 of 155.
int FUN_00469d40(lua_State *state) /* derived name */
{
    Object016b85e0 *found = 0;
    if (Object016b9108 *object = nodeArgument(state)) {
        Component00469d40 *component = static_cast<Component00469d40 *>(
            static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
        if (component) {
            Object016b85e0 *parent = component->unknown358;
            if (parent && (parent->unknown24 & 1)) {
                const int count = parent->children.size();
                for (int i = 0; i < count; ++i) {
                    Object016b85e0 *child = parent->children.at(i);
                    if (FUN_002a45c0(child, &D_57cb0d8, 1)) {
                        found = child;
                        break;
                    }
                }
                if (!found) {
                    const int count = parent->children.size();
                    int i = 0;
                    Object016b85e0 *grandchild = 0;
                    for (; i < count && !grandchild; ++i)
                        grandchild = childWithRecord(parent->children.at(i));
                    found = grandchild;
                }
            }
        }
    }
    FUN_00c89360(state, found);
    return 1;
}
