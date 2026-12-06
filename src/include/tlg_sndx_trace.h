/* src/include/tlg_sndx_trace.h: the sound runtime's API trace (game region,
 * the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_SNDX_TRACE_H
#define TLG_SNDX_TRACE_H

#include "tlg_types.h"

extern u32 D_179efa0; /* the log mask */

/* derived name: the trace of an API call (leaf_00ef9ba0.cpp): the caller's
 * address, the call's result and its name, then the arguments as `format`
 * names them, printed when the log mask holds a trace bit. `mask` is the bit
 * of the API's part (0x1000 the instances); the first parameter is not read
 * (the callers leave rdi unset). */
void FUN_00ef9ba0(int, u32 mask, void *caller, int result, const char *name, const char *format,
                  ...); /* derived name */

#endif
