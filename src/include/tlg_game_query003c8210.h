/* src/include/tlg_game_query003c8210.h: what the condor's path generator is
 * asked about the rest of a path and what it answers (FUN_003c8210; game
 * region, docs/TARGETS.md). */
#ifndef TLG_GAME_QUERY003C8210_H
#define TLG_GAME_QUERY003C8210_H

#include "tlg_math.h"
#include "tlg_types.h"

class Object016a8430;  /* tlg_game_object016a8430.h: the condor */
class Object016ab1d8;  /* tlg_game_object016ab1d8.h: the path */
struct Holder00301740; /* tlg_game_object016a8430.h: the path generator */

/* derived names: what FUN_003c8210 is asked and what it answers, by the
 * fields FUN_0031d110 gives and reads; the answers' names are the keys of the
 * script's table (0x31d4a7 on) */
struct Query003c8210 { /* derived name */

    Query003c8210() : foundCross(0), connectAngle(0.0f), restLen(0.0f) {}

    Object016ab1d8 *path; /* +0x0 */
    int unknown8;         /* +0x8: the script's third argument */
    int unknownc;         /* +0xc: its fourth, 0 without it */
    int foundCross;       /* +0x10 */
    Float4A crossPos;     /* +0x20 */
    Float4A approachDir;  /* +0x30 */
    float connectAngle;   /* +0x40 */
    float restLen;        /* +0x44 */
};

/* derived name: the condor's path generator answers the query; not traced */
void FUN_003c8210(Holder00301740 *generator, Object016a8430 *condor, Query003c8210 *query);

#endif
