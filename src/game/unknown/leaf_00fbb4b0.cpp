/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00fbb4b0: in the inlined clear(size) the base reads the owner index (+0x10) before the block (+0x0), resize's order (tlg_game_array.h: owner worked out first); clear reads the block first, so two loads are swapped (63/65). */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the 32-byte element of an array copied by FUN_00fa3340 and
 * FUN_012374c0: a 16-byte aligned point copied lane by lane, then a
 * pointer; the fields are not traced */
struct Entry00fbb4b0 { /* derived name */
    Float4A unknown0;  /* +0x0 */
    void *unknown10;   /* +0x10 */
};

/* FUN_00fbb4b0: the array's copy (tlg_game_array.h), out of line */
template void Array05943280<Entry00fbb4b0>::operator=(const Array05943280<Entry00fbb4b0> &);
