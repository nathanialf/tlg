/* src/include/tlg_sce_object001a44b0.h: the format FUN_001a4350 rewrites
 * (src/sce/unknown/; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SCE_OBJECT001A44B0_H
#define TLG_SCE_OBJECT001A44B0_H

#include "tlg_types.h"

/* derived name: what FUN_001a44b0 hands FUN_001a4350 twice: the second is
 * where the chosen format number is stored (`mov [r15], ebx` at 0x1a439d);
 * the first is not read */
struct Object001a44b0 { /* derived name */
    u32 format;         /* derived name */
};

/* derived name: the format number of `format`'s kind whose second field
 * (bits 2 to 5 of its word) is `wanted`: the format itself when its own
 * field is, else one of a fixed list by its kind (bits 22 to 24); 0, the
 * readers' error, or 0x80d30000 when there is none */
int FUN_001a4350(Object001a44b0 *unused, Object001a44b0 *out, u32 format,
                 u32 wanted); /* derived name */

#endif
