/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016a8110.h"
#include "tlg_game_object016ab5d0.h"
#include "tlg_game_record057cb848.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_57db6d8; /* derived name: CondorPaVariableExt's type (regs) */
extern const Type00503fb0 *D_581cb60; /* derived name: Volume's type (regs) */
extern Type00503fb0 *D_5945fa0;       /* derived name: OverlapSensorExt's type (regs) */

/* slot 8 (FUN_002c4300): a volume not yet taken (bit 0 of +0x288; with
 * the int at +0x60 set only one with flag 0x10 at +0x284) is put under the
 * record, its entries and names emptied, then by its mode: 0 its
 * component's name added to the record's sensors' names unless there and
 * that component's int set, 3 the rows of the object's component copied in
 * (flag 0x40), 1 its child volume linked under the names at +0x68 and
 * +0x6c; the marker linked last and the volume marked taken */
// NONMATCHING: 171/256, 1036 bytes as the base (mini with func_00503fb0.cpp; the dispatch is the
// base's 0, 3, 1 with case 1 written first, COOKBOOK 36942). Left: registers in mode 0 only: the
// sensors pointer in r14 for r12 (the names' address `lea rdi, [r14+0x30]` before the release
// where the base adds 0x30 to r12 after the size's load and copies it to rdi for the add), the
// search's counter ebx for edi, and the second lookup's counter and result swapped (ecx/edx).
// names.find(name) < 0 for the loop gave 1046 bytes.
void Object016a8110::slot8(Object003319f0 *object, void *argument, Object016a7ea8 *volume)
{
    if (unknown60 && !(volume->flags284 & 0x10))
        return;
    if (volume->flags288 & 1)
        return;
    Record057cb848 *record = static_cast<Record057cb848 *>(argument);
    FUN_00c55dd0(volume, record, 0);
    volume->entries268.removeAll();
    volume->names250.removeAll();
    switch (volume->mode280) {
    case 1:
        if (Object016b85e0 *child = FUN_00c57870(volume, D_581cb60, 0)) {
            FUN_00c633b0(D_5938c40->links, name68, child->name, held28);
            FUN_00c633b0(D_5938c40->links, name6c, child->name, held28);
        }
        break;
    case 0: {
        Array05943280<Name> &names = record->sensors->names30;
        const Name &name = static_cast<Object016b9108 *>(volume->component(D_5945fa0))->name;
        bool found = false;
        for (unsigned i = 0; i < names.size(); ++i) {
            if (name == names.at(i)) {
                found = true;
                break;
            }
        }
        if (!found)
            names.add(name);
        if (OverlapSensorExt *sensor =
                static_cast<OverlapSensorExt *>(volume->component(D_5945fa0)))
            sensor->setActive(1);
        break;
    }
    case 3:
        if ((volume->flags284 & 0x40) && object->unknown28) {
            Object016ab5d0 *variables = static_cast<Object016ab5d0 *>(
                static_cast<Object016b9108 *>(object->unknown28->component(D_57db6d8)));
            if (variables && variables->held4d8.get() && variables->held4d8.get()->rows1b8) {
                Rows016ab5d0 *rows = variables->held4d8.get()->rows1b8;
                volume->row2d0 = rows->row2b0;
                volume->row2e0 = rows->row2c0;
                volume->flags288 |= 0x100;
            }
        }
        break;
    }
    volume->linkMarker(held28);
    volume->flags288 |= 1;
}
