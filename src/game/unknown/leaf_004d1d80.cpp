/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the component of the type the pointer at 0x5814678 holds
 * (leaf_00b0ac30.cpp's mover), as far as its names at +0x28f8 (the block
 * at +0x28f8, the count at +0x2900) */
struct Mover004d1d80 : Component00503fb0 { /* derived name */
    u8 unknown90[0x28f8 - 0x90];
    Array05943280<Name> names28f8; /* +0x28f8 */
};

extern const Type00503fb0 *D_5814678; /* derived name: the mover's type */

/* derived names: what FUN_004d1d80 sets: an int at +0x490 */
struct Object004d1d80 { /* derived name */
    u8 unknown0[0x490];
    int sleeping490; /* +0x490 */
};

extern const char D_15c8db4[7];
extern const char D_156f66c[6];

/* derived name: the int at +0x490 set when the mover of the object named
 * "Condor" (usable by this thread) holds the name "sleep", else cleared.
 * The mover is found from the node's first component on (findComponent:
 * the reader count dropped through the call's address, `lock dec dword ptr
 * [r14]` at 0x4d1e88). */
// NONMATCHING: 125/132 in the module (land1035 gate), 7 bytes: the node is in r13 where the base has r15 after
// the thread-heap block (round 1024B saw the same in its probe).
void FUN_004d1d80(Object004d1d80 *self) /* derived name */
{
    self->sleeping490 = 0;
    Name name(D_15c8db4);
    Object016b85e0 *record = static_cast<Object016b85e0 *>(D_17ac870[name.index].record18);
    Object016b85e0 *object = 0;
    if (record && ((record->flags16 & 4) || threadMayUse()))
        object = record;
    name.release();
    if (!object)
        return;
    unsigned next = 0;
    Mover004d1d80 *mover = static_cast<Mover004d1d80 *>(object->findComponent(D_5814678, next));
    if (!mover)
        return;
    for (Name entry : mover->names28f8)
        if (entry == Name(D_156f66c, false))
            self->sleeping490 = 1;
}
