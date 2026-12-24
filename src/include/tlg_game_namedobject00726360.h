/* src/include/tlg_game_namedobject00726360.h: an object and one of its properties by name (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NAMEDOBJECT00726360_H
#define TLG_GAME_NAMEDOBJECT00726360_H

#include "tlg_game_object016b9108.h"

/* derived names: an object with the name of the property to change in it,
 * 0x10 bytes (FUN_007204d0's two calls pass an array of them) */
struct NamedObject00726360 { /* derived name */
    const char *name;        /* +0x0 */
    Object016b9108 *object;  /* +0x8 */
};

#endif
