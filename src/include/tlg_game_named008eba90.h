/* src/include/tlg_game_named008eba90.h: the object of the type D_5814678
 * points to, as FUN_008eba90 and FUN_00a901f0 read it (game region;
 * docs/TARGETS.md). Every name here is derived; the object's other fields
 * and their meaning are not traced. */
#ifndef TLG_GAME_NAMED008EBA90_H
#define TLG_GAME_NAMED008EBA90_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of the two tables of numbers by name at +0x29a0
 * and +0x2ac0 of the object FUN_008eba90 reads (0x18 bytes) */
struct Entry008edad0 {   /* derived name */
    unsigned hash;       /* +0x0 */
    Name name;           /* +0x4 */
    float value;         /* +0x8 */
    Entry008edad0 *next; /* +0x10 */
};

typedef NameTable<Entry008edad0, 32> Table008edad0; /* derived name */

/* derived names: the object FUN_008eba90 reads: four lists of names from
 * +0x28f8 (0x18 bytes apart: FUN_00a901f0 pushes each name of each as a
 * key) and its two tables of numbers by name at +0x29a0 and +0x2ac0 (0x120
 * bytes apart) */
struct Named008eba90 : Object016b9108 { /* derived name */
    u8 unknown24[0x28f8 - 0x24];
    Array05943280<Name> names28f8; /* +0x28f8 */
    Array05943280<Name> names2910; /* +0x2910 */
    Array05943280<Name> names2928; /* +0x2928 */
    Array05943280<Name> names2940; /* +0x2940 */
    u8 unknown2958[0x29a0 - 0x2958];
    Table008edad0 table29a0; /* +0x29a0 */
    u8 unknown29a0[0x2ac0 - 0x29a0 - sizeof(Table008edad0)];
    Table008edad0 table2ac0; /* +0x2ac0 */
};

extern const Type00503fb0 *D_5814678; /* the object's type */

#endif
