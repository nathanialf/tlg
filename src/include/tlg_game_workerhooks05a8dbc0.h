/* src/include/tlg_game_workerhooks05a8dbc0.h: the hooks a physics worker
 * thread runs at its start and its end. derived names throughout. */
#ifndef TLG_GAME_WORKERHOOKS05A8DBC0_H
#define TLG_GAME_WORKERHOOKS05A8DBC0_H

#include "tlg_types.h"

struct
    WorkerContext00e99330; /* derived name: what the thread hands its start and end; not traced */

/* The object the pointer at 0x5a8dbc0 holds: two optional functions called
 * with the worker's context, at its start (+0x3e8, FUN_00e99330) and at its
 * end (+0x3f0, FUN_00e99440), and the motor function at +0x18. The rest
 * is not traced. */
struct Target00ea8480;
struct MotorStep00e98da0;
struct MotorResult00e98da0;

struct WorkerHooks05a8dbc0 /* derived name */
{
    u8 unknown0[0x18];
    /* +0x18: the game's motor function, called by the callback motors'
     * function (FUN_00e98da0) with the motor's target, the step and the
     * result */
    void (*motorStep)(Target00ea8480 *target, MotorStep00e98da0 *step,
                      MotorResult00e98da0 *result); /* derived name */
    u8 unknown20[0x3c8];
    void (*threadStart)(WorkerContext00e99330 *context); /* derived name */
    void (*threadEnd)(WorkerContext00e99330 *context);   /* derived name */
};

extern WorkerHooks05a8dbc0 *D_5a8dbc0;

#endif
