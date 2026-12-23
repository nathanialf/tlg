/* src/include/tlg_game_filerecord00e5b7e0.h: what a file system tells of a
 * file (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FILERECORD00E5B7E0_H
#define TLG_GAME_FILERECORD00E5B7E0_H

#include "tlg_libc.h"

/* derived names: 0x20 bytes slot 9 fills for a handle from fstat, cleared
 * by slot 9 and slot 12 when there is no status (one 32-byte store) */
struct Record00e5b7e0 {
    time_t changed;  /* +0x0: the status change time (st_ctim) */
    time_t accessed; /* +0x8: st_atim */
    time_t modified; /* +0x10: st_mtim */
    int access;      /* +0x18: 1 the owner may read, 2 write */
};

#endif
