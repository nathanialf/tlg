/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"

/* derived names: the object at +0x18 of the one at +0x50 below: the ints at
 * +0x5ac and +0x5b0 (FUN_00469f90) and at +0x5d8 */
struct Owner00481010 /* derived name */
{
    u8 unknown0[0x5ac];
    int unknown5ac; /* +0x5ac */
    int unknown5b0; /* +0x5b0 */
    u8 unknown5b4[0x24];
    int unknown5d8; /* +0x5d8 */
};

/* derived names: the soldiers' list below (FUN_00469f90): the state at
 * +0x84 of the record at +0x370, two objects at +0x40 and +0x48 of the
 * one at +0x350 with bit 0 at their +0x58, an int at +0xcb8 and the flag at
 * +0x496 set */
struct Part00469f90 { /* derived name */
    u8 unknown0[0x58];
    u8 flags58; /* +0x58 */
};

struct Body00469f90 { /* derived name */
    u8 unknown0[0x40];
    Part00469f90 *part40; /* +0x40 */
    Part00469f90 *part48; /* +0x48 */
};

struct State00469f90 { /* derived name */

    /* the states FUN_00469f90 marks at once (8, 6), never (-1, 0, 10, 13) */
    bool marked() const /* derived name */
    {
        return state84 == 8 || state84 == 6;
    }

    bool resting() const /* derived name */
    {
        return state84 == -1 || state84 == 0 || state84 == 10;
    }

    u8 unknown0[0x84];
    int state84; /* +0x84 */
};

struct Soldier00469f90 { /* derived name */
    u8 unknown0[0x350];
    Body00469f90 *body350; /* +0x350 */
    u8 unknown358[0x18];
    State00469f90 *state370; /* +0x370 */
    u8 unknown378[0x11e];
    bool unknown496; /* +0x496 */
    u8 unknown497[0x821];
    int unknowncb8; /* +0xcb8 */
};

struct Link00481010 /* derived name */
{
    u8 unknown0[0x18];
    Owner00481010 *owner18; /* +0x18 */
};

/* derived names: the object the reference at +0x1e8 below holds: bit 7 of
 * its byte at +0x24 is set before the reference is emptied */
struct Held00481010 : Object016b9108 /* derived name */
{
    u8 flags24; /* +0x24 */
};

/* derived names: the object at +0x88 below; two of its bytes are set */
struct Peer00481010 /* derived name */
{
    u8 unknown0[0xce];
    bool unknownCe; /* +0xce */
    u8 unknownCf;
    bool unknownD0; /* +0xd0 */
};

/* derived names: the object FUN_00469f90 and FUN_0047f170 stop through
 * FUN_00481010: six flags, the pointers at +0x50 and +0x88, a counted
 * reference another thread may replace at +0x1e8 and a name at +0x1f0.
 * Their meaning is not traced. */
struct Object00481010 /* derived name */
{
    /* 0x481010: the flags cleared, the int of the object at +0x50's owner
     * cleared, the held object marked and let go, the name released, then
     * two flags of the object at +0x88 set */
    void stop(); /* derived name */

    u8 unknown0[0x18];
    Array05943280<Soldier00469f90 *> soldiers; /* +0x18 */
    u8 unknown30[0x11];
    bool unknown41; /* +0x41 */
    u8 unknown42[0xe];
    Link00481010 *link50; /* +0x50 */
    u8 unknown58[0x30];
    Peer00481010 *peer88; /* +0x88 */
    u8 unknown90[0xe4];
    bool unknown174; /* +0x174 */
    bool unknown175; /* +0x175 */
    bool unknown176; /* +0x176 */
    u8 unknown177[0x6e];
    bool unknown1e5; /* +0x1e5 */
    bool unknown1e6; /* +0x1e6 */
    u8 unknown1e7[0x1];
    AtomicRef0045c470<Held00481010> held1e8; /* +0x1e8 */
    Name name1f0;                            /* +0x1f0 */
};

void Object00481010::stop()
{
    unknown41 = false;
    unknown1e5 = false;
    unknown175 = false;
    unknown174 = false;
    unknown176 = false;
    unknown1e6 = false;
    if (Owner00481010 *owner = link50->owner18)
        owner->unknown5d8 = 0;
    if (Held00481010 *held = held1e8.get()) {
        held->flags24 |= 0x80;
        held1e8.clear();
    }
    name1f0.release();
    if (Peer00481010 *peer = peer88) {
        peer->unknownD0 = true;
        peer->unknownCe = true;
    }
}

/* derived names: the global whose member at +0x38 holds the object above at
 * +0x900 */
struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Object00481010 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;

/* the static names of func_00470450.cpp the notice is compared with */
extern Name D_57d57b4; /* derived name */
extern Name D_57d57b8; /* derived name */
extern Name D_57d57bc; /* derived name */
extern Name D_57d57c0; /* derived name */
extern Name D_57d57c4; /* derived name */
extern Name D_57d57c8; /* derived name */
extern Name D_57d57cc; /* derived name */
extern Name D_57d57d0; /* derived name */
extern Name D_57d57d4; /* derived name */
extern Name D_57d57d8; /* derived name */
extern Name D_57d57dc; /* derived name */

bool FUN_004ba110(Owner00481010 *owner); /* derived name */

/* derived names: the script C function "Soldier_Notify" (FUN_002212a0's
 * registration): reads its first argument as a name and, by which static
 * name it is, stops the object above, sets or clears its flags, marks the
 * soldiers of its list whose state lets them, or sets the owner's ints from
 * FUN_004ba110; returns 0 (no results) */
int FUN_00469f90(lua_State *state) /* derived name */
{
    const Name notice = nameArgument(state, 1);
    if (notice == D_57d57b4) {
        D_57c9390->unknown38->unknown900->stop();
    } else if (notice == D_57d57b8) {
        Object00481010 *object = D_57c9390->unknown38->unknown900;
        object->unknown41 = true;
        object->unknown175 = true;
        if (Peer00481010 *peer = object->peer88)
            peer->unknownD0 = true;
    } else if (notice == D_57d57bc) {
        D_57c9390->unknown38->unknown900->unknown174 = true;
    } else if (notice == D_57d57c0) {
        D_57c9390->unknown38->unknown900->unknown174 = false;
    } else if (notice == D_57d57c4) {
        D_57c9390->unknown38->unknown900->unknown1e6 = true;
    } else if (notice == D_57d57c8) {
        D_57c9390->unknown38->unknown900->unknown1e6 = false;
    } else if (notice == D_57d57cc) {
        D_57c9390->unknown38->unknown900->peer88->unknownCe = true;
    } else if (notice == D_57d57d0) {
        D_57c9390->unknown38->unknown900->peer88->unknownCe = false;
    } else if (notice == D_57d57d4) {
        D_57c9390->unknown38->unknown900->unknown176 = true;
    } else if (notice == D_57d57d8) {
        Object00481010 *object = D_57c9390->unknown38->unknown900;
        for (Soldier00469f90 **soldier = object->soldiers.begin(), **last = object->soldiers.end();
             soldier != last; ++soldier) {
            Soldier00469f90 *one = *soldier;
            if (!one)
                continue;
            State00469f90 *state = one->state370;
            if (state->marked()) {
                one->unknown496 = true;
                continue;
            }
            if (state->resting() || state->state84 == 13)
                continue;
            Body00469f90 *body = one->body350;
            if (((body->part48 && (body->part48->flags58 & 1)) ||
                 (body->part40 && (body->part40->flags58 & 1))) &&
                one->unknowncb8 != 1)
                one->unknown496 = true;
        }
    } else if (notice == D_57d57dc) {
        if (Owner00481010 *owner = D_57c9390->unknown38->unknown900->link50->owner18) {
            owner->unknown5ac = FUN_004ba110(owner) + 1;
            owner->unknown5b0 = 0;
        }
    }
    return 0;
}
