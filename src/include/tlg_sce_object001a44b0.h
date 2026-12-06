/* src/include/tlg_sce_object001a44b0.h: the tile mode rewrite FUN_001a4350
 * (src/sce/unknown/; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SCE_OBJECT001A44B0_H
#define TLG_SCE_OBJECT001A44B0_H

#include "tlg_types.h"

/* derived names: the format number of `format`'s kind whose second field
 * (bits 2 to 5 of its word) is `wanted`, stored through `out` (`mov [r15],
 * ebx` at 0x1a439d): the format itself when its own field is, else one of a
 * fixed list by its kind (bits 22 to 24); 0, the readers' error, or
 * 0x80d30000 when there is none. The first argument, a minimum GPU mode, is
 * not read (FUN_001a44b0 in this unit passes it undefined); the other callers
 * pass the second word of a surface parameter block (FUN_001adf20, FUN_001ae0b0, FUN_001add40, FUN_001ada10, FUN_001af4a0:
 * `mov edi, dword [reg + 4]`), the tile mode's address as `out`, the tile
 * mode as `format` and the measured array mode (+0x18 of the result) as
 * `wanted`. */
int FUN_001a4350(u32 minGpuMode, u32 *out, u32 format, u32 wanted);

#endif
