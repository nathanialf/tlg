/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0061c400 (FollowCamera's deleting destructor, 28 bytes: a call of FUN_0061c330 and operator delete): the unit stage inlines the complete destructor into it at cost 220 against the threshold 225 (the inliner's remarks, round 1798S, scratch s1798/s1.sh); the base keeps the call, so the original's destructor cost at least 5 more there with the same bytes after the link. The thread flag's access (tlg_game_node.h's D_16dc088, docs/DECISIONS.md) is the candidate; a region-wide question, not this unit's. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_followcamera.h"

/* FollowCamera (tlg_game_followcamera.h). Both messages go through the
 * variadic FUN_00c831d0 (tlg_game_log.h), whose first argument is not read,
 * so the calls leave rdi unset (D50 addendum). */

extern const char D_15898a8[]; /* "FollowCamera(%s)::Term\n" */
extern const char D_1589864[]; /* "FollowCamera(%s)::Init\n" */

/* FUN_0061c420: slot 5 of the vtable (its pointer at 0x16abfa8): calls
 * FUN_00afded0 with 1 and 2, sets the three floats at +0xa0 (3, 0.5, 180)
 * and clears the two ints at +0xac (stored as one qword; as floats the five
 * stores are vectorised, as the base does not), then logs the Init message
 * with the name's string, a tail call. */
void FollowCamera::Init()
{
    initEntries(1, 2);
    distance = 3.0f;
    offsetY = 0.5f;
    keyRotSpd = 180.0f;
    isPitchReverse = 0;
    isYawReverse = 0;
    FUN_00c831d0(this, D_1589864, D_17ac870[name.index].string0);
}

/* derived name: the complete destructor: the Term message with the name's
 * string, then the reference at +0x60 released and the base's destructor
 * FUN_00afd410 run as a tail call. FUN_0061c400, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
FollowCamera::~FollowCamera()
{
    FUN_00c831d0(this, D_15898a8, D_17ac870[name.index].string0);
}

/* derived name: the record of FollowCamera's type, left for the root's
 * constructor (`mov rax, [0x580f558]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_580f558;

/* derived name: the creator of FollowCamera (the creator shape: the first
 * argument is not used), in this file with Init, which the constructor runs
 * inlined (0x61c2a6 to 0x61c2f3) */
Object016b9108 *FUN_0061c160(void *, const Name &name)
{
    void *memory = operator new(sizeof(FollowCamera));
    D_59458a4.lock();
    D_59458a8 = D_580f558;
    return new (memory) FollowCamera(name);
}
