/* src/include/tlg_game_values0052c500.h: the values by name an object of the
 * type D_57db090 points to holds, shared by every scope and per scope, as
 * FUN_0052c500 looks them up (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_VALUES0052C500_H
#define TLG_GAME_VALUES0052C500_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of a table of values by name, 0x18 bytes: the
 * hash (the name's index) at +0x0, the name at +0x4, the value at +0x8, the
 * next entry at +0x10 */
struct ValueEntry0052c500 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    int value;              /* +0x8 */
    u8 unknownc[0x4];
    ValueEntry0052c500 *next; /* +0x10 */
};

typedef NameTable<ValueEntry0052c500, 32> ValueTable0052c500; /* derived name */

/* derived names: an entry of the table of scopes, each with its own table
 * of values (+0x8) */
struct ScopeEntry0052c500 {     /* derived name */
    u32 hash;                   /* +0x0 */
    Name name;                  /* +0x4 */
    ValueTable0052c500 *values; /* +0x8 */
    ScopeEntry0052c500 *next;   /* +0x10 */
};

/* derived names: the object FUN_005269a0, FUN_005f3370, FUN_00b10280 and
 * FUN_00b108e0 look values up in: the table of values every scope shares
 * at +0x4b38 and the table of scopes after it (+0x4c58) */
struct Values0052c500 : Object016b9108 /* derived name */
{
    u8 unknown24[0x4b14];
    ValueTable0052c500 values;                /* +0x4b38 */
    NameTable<ScopeEntry0052c500, 32> scopes; /* +0x4c58 */
};

/* derived names: the value of a name in a scope (0 for the shared values)
 * and whether there is one */
void FUN_0052c500(const Values0052c500 *self, const Name &name, unsigned scope, int *found,
                  int *value);

#endif
