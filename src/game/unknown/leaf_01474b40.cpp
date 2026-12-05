/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fadeparam013f9ca0.h"

/* derived names: the object whose groups of records are applied: its
 * groups at +0x58 (as ParamTarget013f9ca0's) and the block a record of
 * destination 0 is written into at +0x188 */
struct ParamBlockTarget01474b40 { /* derived name */
    u8 unknown0[0x58];
    ParamGroup013f9ca0 *groups; /* +0x58 */
    u8 unknown60[0x128];
    u8 *block; /* +0x188 */
};

/* derived name: FUN_013f9ca0's form (func_01067d40.cpp) with the target's
 * block at +0x188 for destination 0: the records of one of the target's
 * groups applied in order, each into that block or into the owner's element
 * it names. The group is `groups + group` (the array read before the index
 * is extended; a subscript extends it first and swaps rax and rcx). The
 * same bytes: 0x1489b20, 0x148aaf0, 0x148b5b0.
 * NONMATCHING: the int cases only (100 instructions, 340 bytes against 372),
 * FUN_013f9ca0's residual: here both writes share one extension of the
 * offset and one store after the three cases; the base writes the block's
 * three apart and the element's with the extension in each case and one
 * shared store. */
void FUN_01474b40(ParamOwner013f9ca0 *owner, ParamBlockTarget01474b40 *target,
                  int group) /* derived name */
{
    const ParamGroup013f9ca0 *records = target->groups + group;
    const int count = records->count;
    u8 *block = target->block;
    const ParamRecord013f9ca0 *next = records->records;
    for (int i = 0; i < count; ++i, ++next) {
        const ParamRecord013f9ca0 &record = *next;
        if (record.disabled != 0)
            continue;
        if (record.destination == 0) {
            writeParam(record, reinterpret_cast<u64>(block));
        } else if (record.destination == 1) {
            if (record.elementId) {
                ParamElement013f9ca0 *element = findParamElement(owner, record.elementId);
                if (element)
                    writeParam(record, reinterpret_cast<u64>(element));
            }
        }
    }
}
