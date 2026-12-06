/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0072bec0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15943b0[31];

Name D_5816f38(D_15943b0, false);

/* derived names: an element of Other0072bd40's array: bit 0 of +0x24 */
struct Element0072bd40 { /* derived name */
    u8 unknown0[0x24];
    u8 flags24; /* +0x24 */
};

/* derived names: what FUN_0072bd40 is given second: an array at +0xd8
 * whose first element it reads */
struct Other0072bd40 { /* derived name */
    u8 unknown0[0xd8];
    Array05943280<Element0072bd40 *> elements; /* +0xd8 */
};

/* derived names: an entry of the owner's parameters (the table at
 * +0x1ed8, as func_00b0bd60.cpp's Owner00b09040 reads it) */
struct Parameter0072bd40 {   /* derived name */
    u32 hash;                /* +0x0 */
    Name name;               /* +0x4 */
    void *value;             /* +0x8: not traced */
    Parameter0072bd40 *next; /* +0x10 */
};

/* derived names: the object FUN_0072bd40 works on: its node at +0x28, flags
 * at +0xae4 (bit 0x1000: its rigid-body snooper suspended) and its
 * parameters at +0x1ed8 */
struct Owner0072bd40 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0xab4];
    u32 flagsae4; /* +0xae4 */
    u8 unknownae8[0x13f0];
    NameTable<Parameter0072bd40, 32> parameters; /* +0x1ed8 */
};

extern const Type00503fb0 *D_5946918; /* derived name: the snooper's type */

/* derived name: the node's rigid-body snooper suspended (FUN_00cf14d0) while
 * the owner has the parameter D_5816f38 or the other's first element has
 * bit 0 of +0x24 set, resumed (FUN_00cf1630) when neither holds; bit 0x1000
 * of +0xae4 keeps which was done last. The snooper is a component of the
 * node; tlg_game_object00cf14d0.h's class is not yet traced as one, so it is
 * converted through the root class. */
void FUN_0072bd40(Owner0072bd40 *self, Other0072bd40 *other) /* derived name */
{
    Element0072bd40 *first = other && other->elements.size() ? other->elements[0] : 0;
    const int named = self->parameters.contains(D_5816f38.index);
    const bool flagged = first ? first->flags24 & 1 : false;
    const bool suspended = self->flagsae4 & 0x1000;
    if (!named && !flagged) {
        if (suspended) {
            self->flagsae4 &= ~0x1000;
            if (Component00503fb0 *snooper = self->node->component(D_5946918))
                FUN_00cf1630(static_cast<Object00cf14d0 *>(static_cast<Object016b9108 *>(snooper)));
        }
    } else if (!suspended) {
        self->flagsae4 |= 0x1000;
        if (Component00503fb0 *snooper = self->node->component(D_5946918))
            FUN_00cf14d0(static_cast<Object00cf14d0 *>(static_cast<Object016b9108 *>(snooper)));
    }
}
