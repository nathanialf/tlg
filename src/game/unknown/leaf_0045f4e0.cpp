/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_children0045b950.h"
#include "tlg_game_component002a45c0.h"

extern const Name D_57d54e0;    /* derived name: the key of a child's record */
extern Type00503fb0 *D_5946a58; /* derived name: the component's type */

/* derived name: the component of the type D_5946a58 points to of the first
 * child of the node with a record under the key at 0x57d54e0, the children
 * walked under the world's reader lock; null without one */
// NONMATCHING: mini (with func_00503fb0.cpp) 305 bytes against 308, leaf_0045bad0.cpp's way out:
// the base numbers the exit (`mov ebx, 2` past the last child, `mov ebx, 1` after the component's
// search, `cmp ebx, 2; jne; xor ebx, ebx` after the lock's release) and answers `test ebx, ebx;
// cmovne rax, r15`, where this build selects the component on the loop's number alone (`cmp r15d,
// 2; jne; xor r14d, r14d; mov rax, r14`); the rest is that register shift. The callers declare it
// returning their own views of the component (leaf_00ad11a0.cpp, leaf_00ac33d0.cpp): not settled.
Component00503fb0 *FUN_0045f4e0(Object016b85e0 *node) /* derived name */
{
    if (node) {
        for (ChildIterator0045b950<Object016b85e0> child(node); !child.done(); child.next()) {
            Object016b85e0 *found = child.get();
            if (FUN_002a45c0(found, &D_57d54e0, 0))
                return found->component(D_5946a58);
        }
    }
    return 0;
}
