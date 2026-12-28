/* src/include/tlg_game_object016bad98.h: the class whose vtable is at
 * 0x16bad98 (game region; docs/TARGETS.md), as far as its slots 5 to 7 use
 * it. Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BAD98_H
#define TLG_GAME_OBJECT016BAD98_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_types.h"

struct Object00d866c0; /* derived name: the pointee, not traced */

/* derived names: the object, stored by its constructor FUN_00d86010 and its
 * destructor FUN_00d86290 */
struct Object00d86010 { /* derived name */
    u8 unknown0[0xd8];
    /* +0xd8 and +0xe0: the two types of its grass, made by slot 5
     * (FUN_00d87cc0): the swaying one (the type D_598a060) and the plain one
     * (D_598a5f8) */
    AtomicRef0045c470<Object016b9108> swayType;
    AtomicRef0045c470<Object016b9108> grassType;
    u8 unknowne8[0x138];
    Object00d866c0 *
        unknown220; /* null after FUN_00d86010; read by FUN_00d866c0 (slot 1), which loads its 32-bit fields from +0x190; stored by FUN_00d87ca0, cleared by FUN_00d87cb0 */
};

/* derived names: what slots 5 to 7 are handed */
struct Object00d87cc0 { /* derived name */
    u8 unknown0[0x28];
    Object00d866c0 *unknown28; /* copied to +0x220 of the object by FUN_00d87ca0 */
    u8 unknown30[0x20];
    Name name50; /* +0x50: the path the grass types are named after */
};

#endif
