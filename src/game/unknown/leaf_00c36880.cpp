/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_value00c36880.h"

extern Type00503fb0 *D_59488e8;

/* derived names: the object the pointer at 0x5938c40 holds, seen from
 * here: eight counted references replaced by compare-and-swap at +0x118,
 * the next one's index after them (FUN_00d42880 passes the object) */
struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0x118];
    AtomicRef0045c470<Object016b9108> recent[8]; /* +0x118 */
    unsigned recentIndex;                        /* +0x158 */
};

/* derived name: an object of the type at 0x59488e8 made under the name,
 * set up with the mode, the sizes, the int and the reference, kept in the owner's next
 * slot (the index raised without a bound) and returned */
// NONMATCHING: 492 of 508 bytes single-unit: the copy's pointer is read again after the call to
// FUN_00d42e00 (`mov r12, [rbp-0x38]`), where the base keeps it in r15 and tail-duplicates the
// call onto the released-mark path: the base's link knew FUN_00d42e00 only reads the reference.
// In a mini with leaf_00d42e00.cpp (a draft) 508 bytes as the base and no read after the call,
// but the base also reads the copy again right after its raise (`lock inc [r15]; mov r15,
// [rbp-0x38]`) and duplicates the call onto the no-raise path; the build keeps it in a register
// and spills the owner where the base spills the fifth argument. Next: the copy's form.
Value00c36880 *FUN_00c36880(Object05938c40 *owner, const Name &name, int mode, int width,
                            int height, int unknown54, AtomicRef0045c470<Object016b9108> reference)
{
    Value00c36880 *value =
        static_cast<Value00c36880 *>(FUN_00cbc5a0(D_5945a38, D_59488e8, name, 0));
    FUN_00d42e00(value, mode, width, height, unknown54, reference);
    owner->recent[owner->recentIndex++].set(value);
    return value;
}
