/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0061c400 (FollowCamera's deleting destructor, 28 bytes: a call of FUN_0061c330 and operator delete): the unit stage inlines the complete destructor into it at cost 220 against the threshold 225 (the inliner's remarks, round 1798S, scratch s1798/s1.sh); the base keeps the call, so the original's destructor cost at least 5 more there with the same bytes after the link. The thread flag's access (tlg_game_node.h's D_16dc088, docs/DECISIONS.md) is the candidate; a region-wide question, not this unit's. */
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c7d08.h"

/* FollowCamera (the class's name from its message "FollowCamera(%s)::Init";
 * derived names otherwise), its vtable at 0x16abf70 (config/
 * vtables.derived.base.txt, stored by FUN_0061c160, whose body inlines this
 * function, and FUN_0061c330). Slot 5 of the vtable (its pointer at
 * 0x16abfa8), written as a free function as FixCamera's (leaf_0061ae60.cpp):
 * calls FUN_00afded0 with 1 and 2, sets the three floats at +0xa0 (3, 0.5,
 * 180) and clears the two ints at +0xac (stored as one qword; as floats the
 * five stores are vectorised, as the base does not), then logs the Init
 * message with the name's string through the variadic FUN_00c831d0, a tail
 * call (its first
 * argument is not read, so rdi is left unset). The name at +0xc is the base's
 * (the root class's, through Object016c7d08: tlg_game_object016c7d08.h). */
class FollowCamera : public Object016c7d08
{
  public:
    virtual ~FollowCamera();

    Ref00503fb0<Object016b9108> unknown60; /* +0x60: released by the destructor */
    u8 unknown68[0x38];
    float unknownA0;
    float unknownA4;
    float unknownA8;
    int unknownAC;
    int unknownB0;
};

extern const char D_15898a8[]; /* "FollowCamera(%s)::Term\n" */
extern const char D_1589864[]; /* "FollowCamera(%s)::Init\n" */

void FUN_0061c420(FollowCamera *self) /* derived name */
{
    self->initEntries(1, 2);
    self->unknownA0 = 3.0f;
    self->unknownA4 = 0.5f;
    self->unknownA8 = 180.0f;
    self->unknownAC = 0;
    self->unknownB0 = 0;
    FUN_00c831d0(self, D_1589864, D_17ac870[self->name.index].string0);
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
