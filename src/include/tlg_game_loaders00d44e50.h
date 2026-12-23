/* src/include/tlg_game_loaders00d44e50.h: the resource manager's loaders,
 * one for each kind of file (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_LOADERS00D44E50_H
#define TLG_GAME_LOADERS00D44E50_H

#include "tlg_types.h"

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the three functions FUN_00c32940 registers with
 * FUN_00d43e50 (0xc33b26, 0xc33b41, 0xc33b5c), each of the type Load00d43e50:
 * "json" (not written: it reads the object, the path and nothing of the name,
 * 0xd44e6b, and returns the object, 0xd455f3), "bod" and "gnf"
 * (leaf_00d45610.cpp) */
Object016b9108 *FUN_00d44e50(Object016b9108 *object, const Name &name, const char *path, u32 flags);
Object016b9108 *FUN_00d45610(Object016b9108 *object, const Name &name, const char *path, u32 flags);
Object016b9108 *FUN_00d457d0(Object016b9108 *object, const Name &name, const char *path, u32 flags);

#endif
