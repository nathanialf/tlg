/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fadeparam013f9ca0.h"

// NONMATCHING: FUN_013f9ca0's residual (340 bytes against 372): the build's
// tail merge (BranchFolding) shares the type-0 int cases' offset load and
// store and the type-1 cases' too; the base keeps the type-0 cases apart and
// shares only the store of the type-1 cases
/* derived name: FUN_013f9ca0's bytes (func_01067d40.cpp) in another unit:
 * the records of one of the target's groups applied in order, each into the
 * target itself or into the owner's element it names */
void FUN_0148aaf0(ParamOwner013f9ca0 *owner, ParamTarget013f9ca0 *target,
                  int group) /* derived name */
{
    const ParamGroup013f9ca0 *records = target->groups + group;
    const int count = records->count;
    const ParamRecord013f9ca0 *next = records->records;
    for (int i = 0; i < count; ++i, ++next) {
        const ParamRecord013f9ca0 &record = *next;
        if (record.disabled != 0)
            continue;
        if (record.destination == 0) {
            writeParam(record, reinterpret_cast<u64>(target));
        } else if (record.destination == 1) {
            if (record.elementId) {
                ParamElement013f9ca0 *element = findParamElement(owner, record.elementId);
                if (element)
                    writeParam(record, reinterpret_cast<u64>(element));
            }
        }
    }
}
