/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component0043c0c0.h"

/* derived names: the function at 0x16b35c0 (+0x20 from the vtable stored at
 * 0x16b35a0): when FUN_004593b0 returns more than 2 for the pointer at +0x0 of
 * the record at +0x8, returns the record's pointer at +0x20, else what
 * FUN_00abf840 returns for the record. The record's +0x0 is the soldier's
 * component (FUN_004593b0's argument, tlg_game_component0043c0c0.h). */
struct Record00ac0fa0 { /* derived name */
    Component0043c0c0 *soldier;
    u8 unknown8[0x18];
    void *unknown20;
};

class Object00ac0fa0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */

    Record00ac0fa0 *unknown8;
};

void *FUN_00abf840(Record00ac0fa0 *record); /* derived name */

void *FUN_00ac0fa0(Object00ac0fa0 *self) /* derived name */
{
    if (FUN_004593b0(self->unknown8->soldier) > 2) {
        return self->unknown8->unknown20;
    }
    return FUN_00abf840(self->unknown8);
}
