/* src/include/tlg_game_play00587130.h: the arguments FUN_00587130 is queued
 * with (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PLAY00587130_H
#define TLG_GAME_PLAY00587130_H

#include "tlg_types.h"
#include "tlg_game_bhvnode.h"

/* derived names: one step of a clip: the times before and after the step,
 * the time the clip is left at and what is left over, the clip's key, the
 * clip and the flags (bit 3: no marker is collected). FUN_00586470 stores
 * it field by field into the queue (0x586ccd to 0x586d03); FUN_00587d10
 * reads the first time, the time left at, the key's frames, the clip's
 * markers and the flags */
struct Play00587130 {    /* derived name */
    float from;          /* +0x0 */
    float to;            /* +0x4 */
    float time;          /* +0x8 */
    float rest;          /* +0xc */
    Key00be3040 *key;    /* +0x10 */
    void *unknown18;     /* +0x18 */
    AnimationClip *clip; /* +0x20 */
    int flags;           /* +0x28 */
};

static_assert(__builtin_offsetof(Play00587130, key) == 0x10, "Play00587130: +0x10");
static_assert(__builtin_offsetof(Play00587130, clip) == 0x20, "Play00587130: +0x20");
static_assert(__builtin_offsetof(Play00587130, flags) == 0x28, "Play00587130: +0x28");

#endif
