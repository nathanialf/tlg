/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ce208.h"

/* derived names (tlg_game_object016ce208.h): every record whose Name is
 * `name` takes `value` among its states (the count read again after each add,
 * the walk not stopped at the first); with none, a record is made, held by
 * a reference while it is given the name and the value and appended to the
 * array (FUN_00a18d00), then the reference dropped. */
// NONMATCHING: in a module probe with its callees (FUN_00a18d00, FUN_004cd930, FUN_00cbc5a0
// defined) 3 lines short: after FUN_00a18d00 the base reads the reference again and tests it
// for null (`mov r14, [rbp-0x38]; test r14, r14`), the record's pointer given up to the
// states' address (`add r12, 0x28`); the build keeps the record in r12 and drops the test.
// Written with the record read back from the reference the reread comes out but the record
// becomes a phi with null (`xor r12d, r12d` before the factory). Plus the order of the two
// clears before the walk.
void Object016ce208::FUN_00a174c0(const Name &name, const Name &value)
{
    int found = 0;
    for (unsigned i = 0; i < array28.size(); ++i) {
        Record016ce208 *record = static_cast<Record016ce208 *>(array28.at(i).get());
        if (record->name == name) {
            record->states.addUnique(value);
            found = 1;
        }
    }
    if (found)
        return;
    Record016ce208 *record = Record016ce208::makeState();
    Ref00503fb0<Object016b9108> reference(record);
    record->name = name;
    record->states.addUnique(value);
    FUN_00a18d00(reinterpret_cast<Array05943280<Ref00503fb0<Counted00a18d00>> *>(&array28),
                 reinterpret_cast<const Ref00503fb0<Counted00a18d00> &>(reference));
}
