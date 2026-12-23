/* src/include/tlg_game_component0043c0c0.h: the soldier's component that
 * FUN_0043c0c0 appends codes to (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_COMPONENT0043C0C0_H
#define TLG_GAME_COMPONENT0043C0C0_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_part016a9a38_388.h"
#include "tlg_game_request00912740.h"
#include "tlg_game_source00459a00.h"
#include "tlg_math.h"

/* derived names: a component (FUN_0046a860 hands one found by its type,
 * FUN_00abec10 its own object, FUN_004702d0 the soldiers of the list at
 * +0x900 of the record at +0x38 of the object at 0x57c9390) with an array of
 * 32-bit codes at +0x400; FUN_0043c0c0 appends a code of at most 0x9a to it
 * and ignores a larger one (`cmp r14d, 0x9a; ja`, unsigned:
 * tlg_game_array.h's push). The callers pass 0x12, 0x55 and 126; what the
 * codes name is not traced. The model's skeleton is at +0xc0
 * (FUN_0045bad0: `mov rax, [rdi + 0xc0]`, its joints looked up by name).
 * The fields at +0x340, +0x380 and +0x430 are the soldier AI modes'
 * (FUN_00acd950, FUN_00acd5b0: the mode's owner through the record at its
 * +0x8 is this component, which FUN_00acd5b0 hands to FUN_0043c0c0). */

/* derived names: the record at +0x340: its Name at +0x24 is compared with
 * "s_Cling_Start" (FUN_00acd5b0) */
struct Motion0043c0c0 { /* derived name */
    u8 unknown0[0x24];
    Name name24; /* +0x24 */
    u8 unknown28[0xd0];
    float unknownf8; /* +0xf8: FUN_00ac7c90 compares it with a half */
};

/* derived names: the state at +0x380: FUN_00acd950 stores at +0x4 what
 * FUN_00abfac0 returns, or -1 when that equals the int at +0x0 */
struct State00acd950 { /* derived name */
    int unknown0;      /* +0x0 */
    int unknown4;      /* +0x4 */
    /* +0x8 to +0x14: FUN_00ac7c90 sends nothing where +0x8 is 3, +0xc is
     * not -1 or +0x14 is set */
    int unknown8;
    int unknownc;
    u8 unknown10[0x4];
    bool unknown14;
};

/* derived names: the record at +0x348: a time at +0x30 (FUN_00abfac0 holds the
 * state 6 back for half a second after it); its int at +0x58 (FUN_00ac1020); the
 * point it is at (+0xa0), the point an action is requested toward (+0xb0),
 * its state (+0xd0) and the action requested (+0xd4: 1 or 2), as the script
 * function FUN_0046b140 reads and writes them */
struct Part0043c0c0_348 { /* derived name */
    u8 unknown0[0x30];
    float time30; /* +0x30 */
    u8 unknown34[0x24];
    int unknown58; /* +0x58 */
    u8 unknown5c[0x44];
    Float4A at;     /* +0xa0 (aligned with the next: vmovaps at 0x46b375) */
    Float4A target; /* +0xb0 */
    u8 unknownc0[0x10];
    int unknownd0; /* +0xd0 */
    int action;    /* +0xd4 */
};

/* derived names: the state at +0x390: a byte at +0x2f (`cmp byte
 * [rax+0x2f], 0` at 0x4590db) */
struct State004590c0 { /* derived name */
    u8 unknown0[0x2f];
    bool enabled;   /* +0x2f */
    bool unknown30; /* +0x30 (FUN_00463a90, 0x4642d2) */
    u8 unknown31[0x4];
    bool unknown35; /* +0x35: FUN_00abfac0 leaves the state 1 alone while it is set */
    u8 unknown36[0x2];
    /* +0x38, +0x39: either set, FUN_00abf840 weighs the distance and the pad */
    bool unknown38;
    bool unknown39;
    bool unknown3a; /* +0x3a (FUN_00463a90, 0x464901) */
};

extern const Type00503fb0 *D_57d84e0; /* SoldierTargetPlayer's type */

/* derived names: the record at +0x350 and its two targets at +0x40 and +0x50 */
struct TargetInfo0043c0c0 { /* derived name */
    u8 unknown0[0x40];
    SoldierTargetInfo *target40; /* +0x40 */
    SoldierTargetInfo *target48; /* +0x48: tested as target40 is (FUN_004590c0, 0x459197) */
    SoldierTargetInfo *target50; /* +0x50 */
    u8 unknown58[0x20];
    /* +0x78, +0x80: two references (FUN_004b5390 releases them); FUN_00463a90
     * asks whether both are empty */
    Object016b9108 *unknown78;
    Object016b9108 *unknown80;

    /* the target at +0x40 while it is shown (FUN_00430580, FUN_004560f0:
     * read again after its test and tested again, 0x430605, 0x4561d0) */
    SoldierTargetInfo *shownTarget() const /* derived name */
    {
        return target40 && target40->shown() ? target40 : 0;
    }

    /* the target at +0x48 likewise (FUN_004590c0, read again at 0x4591ee) */
    SoldierTargetInfo *shownTarget48() const /* derived name */
    {
        return target48 && target48->shown() ? target48 : 0;
    }
};

/* derived names: an entry of the list FUN_00abc5b0 appends to: an int key
 * and a counted reference, 16 bytes */
struct Entry00abc5b0 {                       /* derived name */
    int key;                                 /* +0x0 */
    AtomicRef0045c470<Object016b9108> value; /* +0x8 */
};

/* derived names: the list at +0x378: four entries from +0x8 and their count
 * at +0x48 (signed: `movsxd rax, [rdi+0x48]`) */
struct List00abc5b0 { /* derived name */
    u8 unknown0[8];
    Entry00abc5b0 entries[4]; /* +0x8 */
    int count;                /* +0x48 */
};

/* derived name: a target appended to the list under a key (leaf_00abc5b0.cpp) */
void FUN_00abc5b0(List00abc5b0 *list, int key, SoldierTargetInfo *value);

struct Component0043c0c0;

/* derived names: the record at +0x370, which the soldier AI modes hold at
 * +0x8 (FUN_00abf490's object, tlg_game_object00abf490.h, as the modes read
 * it): its first field the owner, the soldier's component; its pointer at
 * +0x20 the state FUN_00ac0fa0 returns when the soldier counts more than 2;
 * at +0x78 the mode it is in, its kind at +0x10 */
struct Handle00acd950 {       /* derived name */
    Component0043c0c0 *owner; /* +0x0 */
    u8 unknown8[0x18];
    void *unknown20; /* +0x20 */
    u8 unknown28[0x10];
    State00abf750 *unknown38; /* +0x38: the mode of kind 6 */
    u8 unknown40[0x38];
    State00abf750 *mode; /* +0x78 */
};

struct Component0043c0c0 : Object01343880 { /* derived name */
    u8 unknown34[0x1c];
    /* +0x50: "pos", a field of the soldier's parent type (SimpleAi2Ext:
     * FUN_002370b0, FUN_00cbb0e0 at 0x238cce); FUN_00ac1020 measures the
     * last entry of the history at +0x9b0 from it, or it from itself when
     * the history is empty (`lea rax, [rbx+0x50]`) */
    Float4A pos;
    Float4A lastPos; /* +0x60: "lastPos" (the same registration) */
    Float4A dirXZ;   /* +0x70: "dirXZ" (the same registration) */
    u8 unknown80[0x10];
    int unknown90; /* +0x90: FUN_00ac7c90 sends nothing while it is set */
    u8 unknown94[0x2c];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
    u8 unknownc8[0x48];        /* not traced */
    Float4A point110;          /* +0x110: handed to the mesh's searches */
    u8 unknown120[0x100];
    u64 unknown220;     /* +0x220: handed to the path search (FUN_004417e0) */
    Mesh00912740 *mesh; /* +0x228: the navigation mesh (FUN_00441580) */
    u8 unknown230[0x30];
    Float4 position;     /* +0x260 */
    u8 unknown270[0x10]; /* +0x270: handed to FUN_0044e770 */
    /* +0x280: the position FUN_00430580 keeps: its target's (+0x40 of the
     * record at +0x350) while that is shown, its own (+0x50) otherwise */
    Float4A shownPosition;
    u8 unknown290[0xb0];
    Motion0043c0c0 *motion340;    /* +0x340 */
    Part0043c0c0_348 *unknown348; /* +0x348 */
    /* +0x350: "SoldierTargetInfoManager" (the soldier type's field record at
     * 0x494977's registration) */
    TargetInfo0043c0c0 *targetInfo;
    u8 unknown358[0x8];
    /* +0x360: FUN_00ac7c90 sends nothing while there is one; FUN_00abfac0
     * reads its parent */
    Object016b85e0 *unknown360;
    int unknown368; /* +0x368: 8, 9 and 10 the weapons (leaf_00ad11a0.cpp), -1 none */
    u8 unknown36c[0x4];
    Handle00acd950 *modes;     /* +0x370 */
    List00abc5b0 *list;        /* +0x378 */
    State00acd950 *unknown380; /* +0x380 */
    Part016a9a38_388 *part388; /* +0x388 */
    State004590c0 *state390;   /* +0x390 */
    u8 unknown398[0x68];
    Array05943280<u32> codes; /* +0x400 */
    u8 unknown418[0x18];
    const Source00459a00 *source; /* +0x430 */
    Target00459a00 *target;       /* +0x438 */
    u8 unknown440[0x28];
    int unknown468; /* +0x468: 0 and 1 the way FUN_00ac7c90's time runs */
    u8 unknown46c[0x10];
    /* +0x47c: how it died, 0 while it lives (leaf_00ad11a0.cpp's deadType). volatile:
     * every read is made, FUN_00ac2b90 reads it twice with nothing between (0xac2bcf) */
    volatile int unknown47c;
    u8 unknown480[0x6];
    bool unknown486; /* +0x486: with the next, FUN_00ac7c90 sends nothing while set */
    bool unknown487; /* +0x487: the s_Pickup events (leaf_00ad11a0.cpp) */
    u8 unknown488[0x3];
    bool unknown48b; /* +0x48b */
    u8 unknown48c[0x2];
    bool unknown48e; /* +0x48e */
    bool unknown48f; /* +0x48f */
    u8 unknown490[0x5];
    bool unknown495; /* +0x495: set by a script (leaf_0046c3e0.cpp) */
    u8 unknown496[0x3];
    bool unknown499; /* +0x499 (FUN_00463a90, 0x4648e2) */
    u8 unknown49a[0x86];
    float time520; /* +0x520: a time (FUN_00ac1020 notes it and compares with it) */
    u8 unknown524[0x18];
    int unknown53c; /* +0x53c */
    u8 unknown540[0x6c];
    float unknown5ac; /* +0x5ac: above 0, FUN_00abfac0 takes the long limit */
    u8 unknown5b0[0x400];
    Array05943280<Float4A> history; /* +0x9b0: 16-byte points, the last one read */
    u8 unknown9c8[0x14];
    bool unknown9dc; /* +0x9dc (FUN_00abf840) */

    /* component0043c0c0_condorstate.cpp; in line in FUN_00463a90 */
    int nextCondorState(const Part016a9a38_388 *part, bool noticed) const; /* derived name */
};

static_assert(offsetof(Part0043c0c0_348, at) == 0xa0 && offsetof(Part0043c0c0_348, action) == 0xd4,
              "Part0043c0c0_348");
static_assert(offsetof(State004590c0, unknown35) == 0x35 &&
                  offsetof(State004590c0, unknown38) == 0x38,
              "State004590c0");

static_assert(offsetof(Component0043c0c0, pos) == 0x50 &&
                  offsetof(Component0043c0c0, skeleton) == 0xc0 &&
                  offsetof(Component0043c0c0, shownPosition) == 0x280 &&
                  offsetof(Component0043c0c0, motion340) == 0x340 &&
                  offsetof(Component0043c0c0, targetInfo) == 0x350 &&
                  offsetof(Component0043c0c0, mesh) == 0x228 &&
                  offsetof(Component0043c0c0, modes) == 0x370 &&
                  offsetof(Component0043c0c0, codes) == 0x400 &&
                  offsetof(Component0043c0c0, source) == 0x430 &&
                  offsetof(Component0043c0c0, unknown368) == 0x368 &&
                  offsetof(Component0043c0c0, part388) == 0x388 &&
                  offsetof(Component0043c0c0, unknown5ac) == 0x5ac &&
                  offsetof(Component0043c0c0, unknown468) == 0x468 &&
                  offsetof(Component0043c0c0, unknown47c) == 0x47c &&
                  offsetof(Component0043c0c0, unknown487) == 0x487 &&
                  offsetof(Component0043c0c0, unknown48e) == 0x48e &&
                  offsetof(Component0043c0c0, time520) == 0x520 &&
                  offsetof(Component0043c0c0, state390) == 0x390 &&
                  offsetof(Component0043c0c0, history) == 0x9b0 &&
                  offsetof(Component0043c0c0, unknown9dc) == 0x9dc,
              "Component0043c0c0");

void FUN_0043c0c0(Component0043c0c0 *self, u32 code); /* derived name */

/* derived name: the soldier's shownPosition refreshed (leaf_00430580.cpp) */
void FUN_00430580(Component0043c0c0 *soldier);

/* derived name: a count for the soldier (FUN_00abec10 acts on 0,
 * FUN_00ac0fa0 on more than 2); 1609 bytes from 0x4593b0, not written: it
 * reads the part at +0x350 as FUN_004553c0 does */
int FUN_004593b0(Component0043c0c0 *soldier);

#endif
