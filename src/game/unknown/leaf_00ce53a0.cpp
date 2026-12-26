/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_listslot.h"
#include "tlg_game_object00cef280.h"

/* derived names: a job callback (its address taken by FUN_00cdde30, lea at
 * 0xce0546): runs FUN_00ce50e0 on its record with the two ints at +0x20 and +0x24,
 * then raises the shared count its pointer at +0x28 names with one locked
 * increment. Record and job unknown. */
struct Record00ce53a0 { /* derived name */
    u8 unknown0[0x20];
    int unknown20;
    int unknown24;
    int *unknown28;
};

void FUN_00ce50e0(Record00ce53a0 *record, int first, int second); /* derived name */

void FUN_00ce53a0(Record00ce53a0 *record) /* derived name */
{
    FUN_00ce50e0(record, record->unknown20, record->unknown24);
    __sync_fetch_and_add(record->unknown28, 1);
}

/* the list slot's destructor (tlg_game_listslot.h): it does nothing */
ListSlot::~ListSlot() {}

/* the same of the constraint motor's member (tlg_game_object00cef280.h) */
Member00cef280::~Member00cef280() {}
