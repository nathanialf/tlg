/* src/include/tlg_game_workerhooks05a8dbc0.h: the hooks a physics worker
 * thread runs at its start and its end. derived names throughout. */
#ifndef TLG_GAME_WORKERHOOKS05A8DBC0_H
#define TLG_GAME_WORKERHOOKS05A8DBC0_H

#include "tlg_types.h"

struct
    WorkerContext00e99330; /* derived name: what the thread hands its start and end; not traced */

/* The object the pointer at 0x5a8dbc0 holds: two optional functions called
 * with the worker's context, at its start (+0x3e8, FUN_00e99330) and at its
 * end (+0x3f0, FUN_00e99440). The rest is not traced. */
struct WorkerHooks05a8dbc0 /* derived name */
{
    u8 unknown0[0x3e8];
    void (*threadStart)(WorkerContext00e99330 *context); /* derived name */
    void (*threadEnd)(WorkerContext00e99330 *context);   /* derived name */
};

extern WorkerHooks05a8dbc0 *D_5a8dbc0;

#endif
