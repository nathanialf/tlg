/* src/include/tlg_game_surface001af030.h: a texture surface's record as the
 * library's surface queries fill it (FUN_001ada10) and its copies read
 * (FUN_001af030, FUN_001af3c0): its width, height and depth at +0x8, and
 * whether it is block compressed with the bits of an element. Every name
 * here is derived; the record's size beyond +0x30 is not traced. */
#ifndef TLG_GAME_SURFACE001AF030_H
#define TLG_GAME_SURFACE001AF030_H

#include "tlg_types.h"
#include "tlg_sce_surface.h"

/* the record is the SDK objects' surface parameter block,
 * SurfaceParams001aebe0 (tlg_sce_surface.h): its words are words, not bytes:
 * the slots 18 and 19 of the compute context hold the record below their
 * scalars, as a record with no array in it lies under the stack protector
 * (leaf_013025c0.cpp) */

struct Texture01499fa0; /* tlg_game_gnm.h */

/* derived names: a texture's surface at a mip level and slice: its offset
 * and size (FUN_001ae8e0), its record (FUN_001ada10) */
int FUN_001ae8e0(u64 *offset, u64 *size, const Texture01499fa0 *texture, u32 mip, u32 slice);
int FUN_001ada10(SurfaceParams001aebe0 *surface, const Texture01499fa0 *texture, u32 mip,
                 u32 slice);

/* derived name: a copy of a whole surface (leaf_001af030.cpp) */
int FUN_001af030(void *destination, const void *source, const SurfaceParams001aebe0 *surface);

#endif
