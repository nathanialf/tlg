/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ae1c0.h"
#include "tlg_game_step00802be0.h"

/* derived names: two of the names func_00805360.cpp builds; with bit 1 of
 * the table's flags the first given as the object's name is taken as the
 * second */
extern Name D_5819a04; /* derived name */
extern Name D_5819a08; /* derived name */

/* the template's addUnique over names, compiled once in leaf_004cd930.cpp */
extern template void Array05943280<Name>::addUnique(const Name &);

/* the object's name at +0x268 set: from the string when one is given (the
 * table copies it; the empty name for an empty string); else, unless bit 0
 * of the table's flags is set, from the current step: its name at +0xf0
 * when it has one, else the name after it (the state at +0x274 set to 1
 * when that is the step's +0x24, or with bit 1 of the flags the first name
 * of the file swapped for the second). The state is 4 whenever the step's
 * own name or a forced one is taken. Last, the step's name at +0x34, when
 * set, joins the names at +0x3a8 once. */
void Object016ae1c0::FUN_008028b0(const char *text)
{
    if (text) {
        name268 = Name(Name::intern(text));
    } else if (table260->dbgFlags & 1) {
        unknown274 = 4;
    } else {
        Step00802be0 *step = step320;
        if (step->namef0.index != 0) {
            if (name268 == step->namef0)
                unknown274 = 4;
            name268 = step->namef0;
        } else {
            name268 = FUN_00802be0(0);
            if (step->name24 == name268) {
                unknown274 = 1;
            } else if ((table260->dbgFlags & 2) && name268 == D_5819a04) {
                name268 = D_5819a08;
                unknown274 = 4;
            }
        }
    }
    if (step320->name34.index != 0)
        names3a8.addUnique(step320->name34);
}

/* the name after a step (the current one for null): the step's own name at
 * +0x28 when it has one, else the name at +0x24 of the step after it in the
 * steps at +0x2b0, else the empty name. The step is referenced while it is
 * looked for. FUN_007ff7e0 and FUN_008028b0 call it. */
// NONMATCHING: 99 of 99 instructions and one more, 349 bytes against 346 (round 2172B): the answer's address
// returned in rax (`mov rax, r15`), which the base leaves out. The link's ArgumentPromotion drops the sret
// attribute of a LOCAL function (ArgumentPromotion.cpp:248), so in the original this one is local to the file
// of its two callers; written so with FUN_008028b0 its only written caller the link would take it in line
// there. It waits for FUN_007ff7e0 (12 KB, four calls) in this unit.
Name Object016ae1c0::FUN_00802be0(Step00802be0 *step) const
{
    if (step == 0)
        step = step320;
    Name name;
    if (step->name28.index != 0) {
        name.index = step->name28.retained();
        return name;
    }
    int index = steps2b0.indexOf(Ref00503fb0<Step00802be0>(step));
    if (index != -1 && index != int(steps2b0.size()) - 1) {
        const Name &after = steps2b0.at(index + 1).get()->name24;
        if (after.index != 0)
            name.index = after.retained();
    }
    return name;
}
