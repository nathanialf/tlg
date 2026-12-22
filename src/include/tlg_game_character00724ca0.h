/* src/include/tlg_game_character00724ca0.h: a character as the script
 * functions take it, an object of the type D_5814e08 points to
 * ("CustomProxyExt", tlg_game_object016ac7c8.h), and the other holder of a
 * table of kept objects (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_CHARACTER00724CA0_H
#define TLG_GAME_CHARACTER00724CA0_H

#include "tlg_game_kepttable00724ca0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016b9108.h"

/* the holder FUN_00404620 reads, at +0x38 of the game's record */
struct Holder00404620 { /* derived name */
    u8 unknown0[0x8f0];
    KeptTable00724ca0 *kept; /* +0x8f0 */
};

extern Type00503fb0 *D_5814e08; /* derived name: the character's type */

/* the object when it is a character (its type D_5814e08 or one derived from
 * it), else null: the script functions' cast of their first argument
 * (FUN_007d6590 at 0x7d6650 and FUN_007d6b30 at 0x7d6bf0:
 * a second walk after the test's, its flag choosing null) */
static inline Object016ac7c8 *castCharacter(Object016b9108 *object) /* derived name */
{
    return isA(object, D_5814e08) ? static_cast<Object016ac7c8 *>(object) : 0;
}

#endif
