/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"

/* derived names: slot 11 of the vtable at 0x16ac108 (its pointer at
 * 0x16ac170), stored by FUN_00670560: looks the 64-bit value at 0x581b938 up
 * through FUN_00c57870 in the object the pointer at +0x38 holds (when there is
 * one), with 0, and passes bit 0 of the int at +0x250 of the record it
 * returns (0 when there is no object or no record) to FUN_00822740 with the
 * object, a tail call. The value's and the records' types and the callees'
 * results are not traced. Class and method unknown. */
struct Record00c57870 : Object016b85e0 /* derived name */
{
    u8 unknown238[0x18];
    int unknown250; /* +0x250 */
};

struct Object00670990 : Object016b85e0 /* derived name */
{};

extern const Type00503fb0 *D_581b938; /* derived name: the type looked up in the parent */

void FUN_00822740(Object00670990 *self, int flag); /* derived name */

// NONMATCHING: the default's placement (D48's edge splitting the candidate): this
// sets the 0 before the first test in a callee-saved register kept across the
// call, where the base sets it in one block both null tests reach (`xor esi, esi`
// before the tail call); a ternary spelling gives the same.
// Round 560C, link-stage IR cut and compiled alone: the IR with both null tests branching to one
// block of 0 before the call compiles to the same bytes as now (CodeGenPrepare removes the empty
// block); the base's block is the D48 placement class, not a phi shape.
void FUN_00670990(Object00670990 *self) /* derived name */
{
    int flag = 0;
    if (self->parent) {
        Record00c57870 *record =
            static_cast<Record00c57870 *>(FUN_00c57870(self->parent, D_581b938, 0));
        if (record)
            flag = record->unknown250 & 1;
    }
    FUN_00822740(self, flag);
}
