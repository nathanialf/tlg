/* src/include/tlg_game_handlers004acf60.h: the functions a name stands for
 * and the entry of a table of 16 buckets that holds them by the name's hash
 * (game region; docs/TARGETS.md). Every name here is derived. Two tables of
 * this entry are known: the one at +0x48 of the record FUN_004ac3d0 fills
 * (func_004acae0.cpp) and the dispatcher's at +0x870
 * (tlg_game_dispatcher00c644d0.h); both enter a name through the one
 * instantiation FUN_004acf60. */
#ifndef TLG_GAME_HANDLERS004ACF60_H
#define TLG_GAME_HANDLERS004ACF60_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_types.h"

struct Object004ad600; /* derived name */
class Object016a9fe8;  /* derived name */

typedef void (*Handler004acae0)(Object004ad600 *self, Object016a9fe8 *target); /* derived name */

/* derived names: an entry of a table of handlers, 0x18 bytes: the name's
 * hash at +0x0, the name at +0x4, its handler at +0x8, the next entry at
 * +0x10 */
struct HandlerEntry004acf60 {   /* derived name */
    u32 hash;                   /* +0x0 */
    Name name;                  /* +0x4 */
    Handler004acae0 value;      /* +0x8 */
    HandlerEntry004acf60 *next; /* +0x10 */
};

/* the entry of a name made or its handler replaced, the hash alone compared
 * (FUN_004acf60, func_004acae0.cpp): a call wherever a table enters a name */
extern template void
NameTable<HandlerEntry004acf60, 16>::setByHash<Handler004acae0>(const Name &name, unsigned hash,
                                                                Handler004acae0 value);

#endif
