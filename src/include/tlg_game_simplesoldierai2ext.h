/* src/include/tlg_game_simplesoldierai2ext.h: the soldier's component that
 * FUN_0043c0c0 appends codes to (game region; docs/TARGETS.md). The names
 * said to be registered are the executable's; the others are derived. */
#ifndef TLG_GAME_SIMPLESOLDIERAI2EXT_H
#define TLG_GAME_SIMPLESOLDIERAI2EXT_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object00abc3b0.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_object016b3a88.h"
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
struct Object0043c7b0_e8 : Object01343880 { /* derived name */
    u8 unknown34[0xfc];
    Float4A velocity; /* +0x130: its length is the hit's speed (0x440144) */
};

struct Motion0043c0c0 { /* derived name */
    u8 unknown0[0x24];
    Name name24;                   /* +0x24 */
    Array05943280<Name> unknown28; /* +0x28 */
    u8 unknown40[0x30];
    /* +0x70, +0x88: two arrays of names, asked for "isClimb", "allow_fall"
     * and others (FUN_0043c7b0; FUN_0045e660 asks all three) */
    Array05943280<Name> unknown70;
    Array05943280<Name> unknown88;
    int unknowna0;   /* +0xa0 */
    int unknowna4;   /* +0xa4 */
    Name unknowna8;  /* +0xa8: a node or a component, by its name */
    float unknownac; /* +0xac: read while +0xb0 is not over 1 (0xac8e8f, 0xaca92b) */
    float unknownb0; /* +0xb0 */
    u8 unknownb4[0x1c];
    int unknownd0;          /* +0xd0 */
    float unknownd4;        /* +0xd4: compared with 1.5 (FUN_00ac8170, 0xaca589) */
    float hitForce;         /* +0xd8: nothing is hit at 0 */
    float hitAngle;         /* +0xdc: degrees, 0 to 360 */
    Name hitKind;           /* +0xe0: "Soldier" and others */
    Object0043c7b0_e8 *hit; /* +0xe8: what the soldier is hit by */
    u8 unknownf0[0x8];
    float unknownf8; /* +0xf8: FUN_00ac7c90 compares it with a half */
    u8 unknownfc[0xd4];
    float slope1d0; /* +0x1d0: the slope across, degrees */
    float slope1d4; /* +0x1d4: the slope along */

    /* whether the name is in one of the three arrays (FUN_0045e660) */
    bool has(const Name &name) const /* derived name */
    {
        if (unknown70.indexOf(name) >= 0)
            return true;
        if (unknown88.indexOf(name) >= 0)
            return true;
        return unknown28.indexOf(name) >= 0;
    }

    /* whether the name is in one of the first two arrays */
    bool holds(const Name &name) const /* derived name */
    {
        return unknown70.indexOf(name) >= 0 || unknown88.indexOf(name) >= 0;
    }
};

/* derived names: the state at +0x380: FUN_00acd950 stores at +0x4 what
 * FUN_00abfac0 returns, or -1 when that equals the int at +0x0 */
struct SimpleSoldierAi2Ext;

struct Machines00ad5370 { /* derived name */
    /* leaf_00ad5370.cpp: the second machine stepped, true while it moves */
    bool step(SimpleSoldierAi2Ext *component);

    int target;  /* +0x0 */
    int current; /* +0x4 */
    /* +0x8 to +0x14: FUN_00ac7c90 sends nothing where +0x8 is 3, +0xc is
     * not -1 or +0x14 is set */
    int target8;
    int currentc;
    float time10; /* +0x10: a time (FUN_0043c7b0, 0x43ee50) */
    bool unknown14;
};

/* derived names: the record at +0x348: a time at +0x30 (FUN_00abfac0 holds the
 * state 6 back for half a second after it); its int at +0x58 (FUN_00ac1020); the
 * point it is at (+0xa0), the point an action is requested toward (+0xb0),
 * its state (+0xd0) and the action requested (+0xd4: 1 or 2), as the script
 * function FUN_0046b140 reads and writes them */
struct Object00ac8170_60 { /* derived name */
    u8 unknown0[0x4];
    int unknown4; /* +0x4: 1 or 2 where FUN_00ac8170 goes on (0xaca967) */
};

struct Part0043c0c0_348 { /* derived name */

    /* where the soldier stands and when (FUN_00ac6280) */
    void stand(const Float4A &point, float time) /* derived name */
    {
        ground = point;
        time3c = time;
    }

    u8 unknown0[0x30];
    float time30; /* +0x30 */
    u8 unknown34[0x4];
    float time38; /* +0x38: when the code 0x59 was last pushed */
    float time3c; /* +0x3c */
    u8 unknown40[0x4];
    /* +0x44 to +0x50: two values of the frame before and of this one */
    int unknown44;
    int unknown48;
    int unknown4c;
    int unknown50;
    int unknown54; /* +0x54 */
    int unknown58; /* +0x58 */
    u8 unknown5c[0x4];
    Object00ac8170_60 *unknown60; /* +0x60 */
    int unknown68;                /* +0x68: whether the point after it is looked at */
    u8 unknown6c[0x4];
    Float4A look70; /* +0x70 */
    float time80;   /* +0x80: until when the point after it is looked at */
    u8 unknown84[0xc];
    Float4A look90; /* +0x90 */
    Float4A at;     /* +0xa0 (aligned with the next: vmovaps at 0x46b375) */
    Float4A target; /* +0xb0 */
    Float4A ground; /* +0xc0: where it stood last */
    int unknownd0;  /* +0xd0 */
    int action;     /* +0xd4 */
};

/* derived names: the state at +0x390: a byte at +0x2f (`cmp byte
 * [rax+0x2f], 0` at 0x4590db) */
struct State004590c0 { /* derived name */
    u8 unknown0[0xc];
    int key;  /* +0xc: into the first mode's table at 0x582ba10, negative for none (FUN_00ac6280) */
    int kind; /* +0x10: 9 and 10 have keys of their own there, 101 and 100 */
    u8 unknown14[0x14];
    float unknown28; /* +0x28: negative for none (FUN_00ac7130, 0xac73e1) */
    u8 unknown2c[0x2];
    u8 unknown2e;   /* +0x2e: compared with the soldier's +0x9dc (FUN_00ac6280) */
    bool enabled;   /* +0x2f */
    u8 unknown30;   /* +0x30: compared with 0 (0x4426de, 0x4642d2) */
    bool unknown31; /* +0x31 */
    /* +0x32, +0x33: which of the world's two targets are told of the soldier, +0x34: whether its
     * node is switched off, when the first mode starts (FUN_00ac6280) */
    bool unknown32;
    bool unknown33;
    bool unknown34;
    bool unknown35; /* +0x35: FUN_00abfac0 leaves the state 1 alone while it is set */
    bool unknown36; /* +0x36 */
    bool unknown37; /* +0x37 (FUN_00481ec0) */
    /* +0x38, +0x39: either set, FUN_00abf840 weighs the distance and the pad */
    bool unknown38;
    bool unknown39;
    bool unknown3a; /* +0x3a (FUN_00463a90, 0x464901) */
    bool unknown3b; /* +0x3b */
    bool unknown3c; /* +0x3c */
    u8 unknown3d[0x3];
    bool unknown40; /* +0x40 */
    u8 unknown41[0x7];
    int unknown48; /* +0x48 */
};

extern const Type00503fb0 *D_57d84e0; /* SoldierTargetPlayer's type */

/* the record at +0x350, registered as "SoldierTargetInfoManager" (0x98 bytes, 0x498b6f): the targets
 * from +0x28 ("SoldierTargetInfo") and those chosen from them; the other names are derived */
struct SoldierTargetInfoManager {
    u8 unknown0[0x28];
    Array05943280<SoldierTargetInfo *> targets; /* +0x28 */
    SoldierTargetInfo *target40;                /* +0x40 */
    SoldierTargetInfo *target48; /* +0x48: tested as target40 is (FUN_004590c0, 0x459197) */
    SoldierTargetInfo *target50; /* +0x50 */
    u8 unknown58[0x8];
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    u8 unknown68[0x10];
    /* +0x78, +0x80: two references (FUN_004b5390 releases them); FUN_00463a90
     * asks whether both are empty: a node taken as the target, and a target */
    Object016b85e0 *unknown78;
    SoldierTargetInfo *unknown80;
    float unknown88; /* +0x88: nothing is taken below 0 */

    /* the two asks of takes(): each returns whether there is such a node and hands out whether it
     * is this one. The first answers before it looks whether it has one (0x43cbe9 above 0x43cbf3,
     * 0x43cd34 above 0x43cd3e); the second leaves the answer as it was without one (0x43cc23,
     * 0x43cc27) */
    bool nodeTakenIs(const Object016b85e0 *node, bool *same) const /* derived name */
    {
        *same = unknown78 == node;
        return unknown78 != 0;
    }

    bool targetTakenIs(const Object016b85e0 *node, bool *same) const /* derived name */
    {
        if (unknown80 && unknown80->taken87) {
            *same = unknown80->soldierTarget.get()->entity.get() == node;
            return true;
        }
        return false;
    }

    /* whether the node is what the soldier has taken: the one at +0x78, or without one the one the
     * target at +0x80 was made for; one answer that every way sets, no node among them (0x43cbdd,
     * 0x43cbe1) */
    bool takes(const Object016b85e0 *node) const /* derived name */
    {
        bool same;
        if (!node || unknown88 < 0.0f) {
            same = false;
        } else if (!nodeTakenIs(node, &same)) {
            const bool found = targetTakenIs(node, &same);
            same &= found;
        }
        return same;
    }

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

/* derived name: a target appended to the list under a key (leaf_00abc5b0.cpp) */
void FUN_00abc5b0(Object00abc3b0 *list, int key, SoldierTargetInfo *value);

struct SimpleSoldierAi2Ext;

/* derived names: the record at +0x370, which the soldier AI modes hold at
 * +0x8 (FUN_00abf490's object, tlg_game_object00abf490.h, as the modes read
 * it): its first field the owner, the soldier's component; its pointer at
 * +0x20 the state FUN_00ac0fa0 returns when the soldier counts more than 2;
 * at +0x78 the mode it is in, its kind at +0x10 */
struct Handle00acd950 { /* derived name */

    /* the states a soldier is passed over in (the base's `bt` of 0x803 over
     * the state plus one: FUN_00467000 at 0x467123, FUN_00469f90, FUN_004477a0,
     * FUN_00482b90) */
    bool resting() const /* derived name */
    {
        return state84 == -1 || state84 == 0 || state84 == 10;
    }

    /* those and the kind 13, whose test stands behind the mask's (FUN_00467000 at 0x467144, where the
     * switch behind it holds the 13; FUN_00469f90 at 0x46a1c9, FUN_00482b90 at 0x4831a0 and
     * 0x4843ca) */
    bool passedOver() const /* derived name */
    {
        return resting() || state84 == 13;
    }

    SimpleSoldierAi2Ext *owner; /* +0x0 */
    u8 unknown8[0x18];
    void *unknown20; /* +0x20 */
    u8 unknown28[0x10];
    State00abf750 *unknown38; /* +0x38: the mode of kind 6 */
    u8 unknown40[0x38];
    State00abf750 *mode; /* +0x78: slot 7 drops it (FUN_00431030) */
    bool unknown80;      /* +0x80: whether there is one */
    int state84;         /* +0x84 */
};

/* derived names: a group of soldiers by name (FUN_00481c10 makes one of
 * 0x10 bytes): the name, how many soldiers of it have a name of their own
 * at +0x3e4, and their bits (the low five bits of +0x3a0) */
struct Record00458fe0 { /* derived name */

    explicit Record00458fe0(const Name &name) : name(name), count4(0), mask8(0) {}

    Name name;  /* +0x0 */
    int count4; /* +0x4 */
    u64 mask8;  /* +0x8 */
};

/* derived names: a soldier's last 30 steps, each a time and a vector. FUN_0042f950 clears the
 * first five fields (0x42fbe5 to 0x42fc06) */
struct Moves0042f950 { /* derived name */

    struct Step { /* derived name */
        float time;
        Float4A value; /* +0x10 */
    };

    /* the mean over the last `time` of the steps, zero without one: the newest first, back from the
     * next one's index, until the time is used up. The same text at 0xac8ec0 and 0xac999f of
     * FUN_00ac8170 and at 0x43b5ff of FUN_004315b0 */
    Float4A mean(float time) const /* derived name */
    {
        if (count == 0)
            return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        Float4A sum(0.0f, 0.0f, 0.0f, 0.0f);
        float left = time;
        int remaining = count;
        int index = next;
        while (remaining > 0 && left > 0.0f) {
            index = index > 0 ? index - 1 : 29;
            left -= steps[index].time;
            sum.x += steps[index].value.x;
            sum.y += steps[index].value.y;
            sum.z += steps[index].value.z;
            const bool isLeft = left > 0.0f;
            remaining -= isLeft;
            if (!isLeft)
                break;
        }
        const float covered = time - left;
        if (covered > 0.0f) {
            const float scale = 1.0f / covered;
            return Float4A(sum.x * scale, sum.y * scale, sum.z * scale, 0.0f);
        }
        return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    int count;         /* +0x0 */
    int next;          /* +0x4: where the next step goes */
    int unknown8;      /* +0x8: 0 from FUN_0042f950 */
    Float4A unknown10; /* +0x10: zero from FUN_0042f950 */
    Step steps[30];    /* +0x20 */
};

/* The class and its size (0x1840) are the type registration's (0x494977), over "SimpleAi2Ext"
 * (0x238cce, tlg_game_simpleai2ext.h); a field whose comment quotes a name has it from there. */
struct SimpleSoldierAi2Ext : Object01343880 {
    /* derived name: whether the soldier can be sent a target: in a mode but the
     * first and the last kinds, neither flag at +0x486 set, its state at rest
     * (0xac7d96 to 0xac7dfd; the same run at 0xacb628 to 0xacb698) */
    bool isFree() const; /* derived name */

    /* the group (FUN_00458fe0, leaf_00458fe0.cpp): its name copied to +0x3e4, the name at
     * 0x57d4f60 without one */
    void setRecord(Record00458fe0 *record);

    u8 unknown34[0x14];
    int charaType; /* +0x48: "charaType" */
    u8 unknown4c[0x4];
    /* +0x50: "pos", a field of the soldier's parent type (SimpleAi2Ext:
     * FUN_002370b0, FUN_00cbb0e0 at 0x238cce); FUN_00ac1020 measures the
     * last entry of the history at +0x9b0 from it, or it from itself when
     * the history is empty (`lea rax, [rbx+0x50]`) */
    Float4A pos;
    Float4A lastPos;   /* +0x60: "lastPos" (the same registration) */
    Float4A dirXZ;     /* +0x70: "dirXZ" (the same registration) */
    Float4A lastDirXZ; /* +0x80: "lastDirXZ" */
    int suspend;       /* +0x90: "suspend": FUN_00ac7c90 sends nothing while it is set */
    u8 unknown94[0x2c];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
    u8 unknownc8[0x48];        /* not traced */
    Float4A point110;          /* +0x110: handed to the mesh's searches */
    u8 unknown120[0x100];
    u64 unknown220;     /* +0x220: handed to the path search (FUN_004417e0) */
    Mesh00912740 *mesh; /* +0x228: the navigation mesh (FUN_00441580) */
    u8 unknown230[0x30];
    Float4A position; /* +0x260: copied whole (0x43da28) */
    Float4A
        unknown270; /* +0x270: "dirXZ" kept when the first mode starts; handed to FUN_0044e770 */
    /* +0x280: the position FUN_00430580 keeps: its target's (+0x40 of the
     * record at +0x350) while that is shown, its own (+0x50) otherwise */
    Float4A shownPosition;
    u8 unknown290[0x10];
    Float4A foot2a0; /* +0x2a0, +0x2b0: two points, their middle asked for the ground */
    Float4A foot2b0;
    u8 unknown2c0[0x80];
    Motion0043c0c0 *motion340;    /* +0x340 */
    Part0043c0c0_348 *unknown348; /* +0x348 */
    /* +0x350: "SoldierTargetInfoManager" (the soldier type's field record at
     * 0x494977's registration) */
    SoldierTargetInfoManager *targetInfo;
    Object016b9108 *unknown358; /* +0x358: tested alone (FUN_00ac6280) */
    /* +0x360: the weapon it holds (FUN_00431100 compares it with the one it is given);
     * FUN_00ac7c90 sends nothing while there is one; FUN_00abfac0 reads its parent */
    Object016b85e0 *weapon;
    int unknown368;               /* +0x368: 8, 9 and 10 the weapons (leaf_00ad11a0.cpp), -1 none */
    float time36c;                /* +0x36c: when it was left without one (0x45c530) */
    Handle00acd950 *modes;        /* +0x370 */
    Object00abc3b0 *list;         /* +0x378 */
    Machines00ad5370 *unknown380; /* +0x380 */
    Part016a9a38_388 *part388;    /* +0x388 */
    State004590c0 *state390;      /* +0x390 */
    u8 unknown398[0x4];
    Name name39c;  /* +0x39c */
    int number3a0; /* +0x3a0: its low five bits its slot's bit (FUN_00481ec0) */
    u8 unknown3a4[0x4];
    Record00458fe0 *record; /* +0x3a8 */
    /* registered here and not read yet: "NeckLife" +0x3b8, "HelmetLife" +0x3bc, "debugDisp" +0x3ec,
     * "debugDispSoldier" +0x3f0, "debugSuspend" +0x3f4, "debugSoldier" +0x3f8 */
    Name name3b0;    /* +0x3b0: released when the first mode ends (0xac7154) */
    bool unknown3b4; /* +0x3b4 */
    u8 unknown3b5[0x2b];
    int unknown3e0; /* +0x3e0: 0 or 1 (FUN_00ad2030) */
    Name name3e4;   /* +0x3e4 */
    u8 unknown3e8[0x18];
    Array05943280<u32> codes; /* +0x400 */
    u8 unknown418[0x18];
    const Source00459a00 *source; /* +0x430 */
    Target00459a00 *target;       /* +0x438 */
    u8 unknown440[0x28];
    int unknown468;   /* +0x468: 0 and 1 the way FUN_00ac7c90's time runs */
    int flags46c;     /* +0x46c */
    float unknown470; /* +0x470: a time, below 0 for none (FUN_00ac8170, 0xac86ea) */
    u8 unknown474[0x8];
    /* +0x47c: how it died, 0 while it lives (leaf_00ad11a0.cpp's deadType). volatile:
     * every read is made, FUN_00ac2b90 reads it twice with nothing between (0xac2bcf) */
    volatile int unknown47c;
    int unknown480;  /* +0x480 */
    bool unknown484; /* +0x484 */
    u8 unknown485;
    bool unknown486; /* +0x486: with the next, FUN_00ac7c90 sends nothing while set */
    bool unknown487; /* +0x487: the s_Pickup events (leaf_00ad11a0.cpp) */
    u8 unknown488;
    bool unknown489; /* +0x489 */
    bool unknown48a; /* +0x48a */
    bool unknown48b; /* +0x48b */
    bool unknown48c; /* +0x48c: set when the first mode starts */
    u8 unknown48d;
    bool unknown48e; /* +0x48e */
    bool unknown48f; /* +0x48f */
    u8 unknown490[0x2];
    bool unknown492; /* +0x492 (FUN_00ac8170, 0xac8d1c) */
    u8 unknown493;
    bool unknown494; /* +0x494: set by a script (leaf_0046c230.cpp), tested at 0xad237a */
    bool unknown495; /* +0x495: set by a script (leaf_0046c3e0.cpp) */
    u8 unknown496[0x2];
    bool unknown498; /* +0x498 */
    bool unknown499; /* +0x499 (FUN_00463a90, 0x4648e2) */
    u8 unknown49a;
    bool unknown49b; /* +0x49b */
    u8 unknown49c[0x8];
    float time4a4; /* +0x4a4: until when it does not call (FUN_00acb430) */
    u8 unknown4a8[0x2c];
    float time4d4; /* +0x4d4: until when it is not hit again */
    /* +0x4dc: +0x520 as FUN_00ac8170 last kept it; +0x4d8: the gaps between two such times
     * summed, 0 again behind one over 0.5 (0xacaa34 to 0xacaa74) */
    float time4d8;
    float time4dc;
    u8 unknown4e0[0xc];
    float time4ec;    /* +0x4ec: until when a climber may fall */
    float unknown4f0; /* +0x4f0 */
    /* +0x4f4, +0x4f8: +0x520 kept by FUN_00ac8170, the first only where the second is over
     * 0.1 old or the first is not behind (0xaca8bc to 0xaca8f4) */
    float time4f4;
    float time4f8;
    u8 unknown4fc[0x8];
    float fallHeight; /* +0x504 */
    u8 unknown508[0xc];
    float time514; /* +0x514 */
    u8 unknown518[0x8];
    float time520; /* +0x520: a time (FUN_00ac1020 notes it and compares with it) */
    u8 unknown524[0xc];
    int unknown530; /* +0x530: above 2, above 0 or neither (FUN_00acb430) */
    u8 unknown534[0x4];
    int unknown538; /* +0x538: 13 from FUN_0042f950 */
    int unknown53c; /* +0x53c */
    u8 unknown540[0xa];
    bool unknown54a; /* +0x54a: it looks at the point at +0x570 */
    bool unknown54b; /* +0x54b */
    u8 unknown54c[0x24];
    Float4A look570; /* +0x570 */
    u8 unknown580[0x2c];
    float unknown5ac; /* +0x5ac: above 0, FUN_00abfac0 takes the long limit */
    u8 unknown5b0[0x10];
    Moves0042f950 moves; /* +0x5c0 */
    u8 unknown9a0[0x8];
    AtomicRef0045c470<SoldierTargetInfo> held9a8; /* +0x9a8 */
    Array05943280<Float4A> history;               /* +0x9b0: 16-byte points, the last one read */
    Name name9c8;                                 /* +0x9c8 */
    u8 unknown9cc[0xc];
    int unknown9d8;     /* +0x9d8 */
    u8 unknown9dc;      /* +0x9dc: compared with 0 (0xac6338; FUN_00abf840) */
    int unknown9e0;     /* +0x9e0 */
    Float4A unknown9f0; /* +0x9f0: three times one value, 0 to 1 */
    int unknowna00;     /* +0xa00 */
    float timea04;      /* +0xa04 */
    u8 unknowna08[0x40];
    /* +0xa48 to +0xa70: the hit it takes: its strength, until when, its side; the two sides
     * asked for by others; the side it leans to and the three weights of it */
    unsigned hitLevel;   /* +0xa48 (0x43eec9: its remainder by 3, 0x43ef9f: as a float) */
    float hitUntil;      /* +0xa4c */
    int hitSide;         /* +0xa50 */
    int askedSide;       /* +0xa54 */
    int askedSecondSide; /* +0xa58 */
    u8 unknowna5c[0x4];
    int leanSide; /* +0xa60 */
    /* the weights of the slope limits 7, 14 and 25 (0x43db97 on): three members, not an array
     * (0x43daee, 0x43daf8: zeroed as one dword, then one qword). Field names derived */
    float leanSmall;  /* +0xa64 */
    float leanMiddle; /* +0xa68 */
    float leanLarge;  /* +0xa6c */
    int unknowna70;   /* +0xa70 */
    int unknowna74;   /* +0xa74 */
    Name namea78;     /* +0xa78 */
    u8 unknowna7c[0x4];
    float timea80;  /* +0xa80 */
    int unknowna84; /* +0xa84: 1 from the first mode's end, when it is 0 (0xac73eb) */
    u8 unknowna88[0x230];
    int unknowncb8; /* +0xcb8: compared with 1 and 2 */
    u8 unknowncbc[0xac];
    Object016b3a88 *unknownd68; /* +0xd68: "SoldierVolumeEntity" (leaf_004673d0.cpp's) */

    /* leaf_0042e5e0.cpp; in line in FUN_00463a90 */
    int nextCondorState(const Part016a9a38_388 *part, bool noticed) const; /* derived name */

    /* whether the last point of its history (its position without one) lies within the radius of
     * the point; hands out how far from it the soldier is, infinity where it does not
     * (leaf_0042e5e0.cpp) */
    bool standsBy(const Float4A &point, float radius, float *length) const; /* derived name */

    /* the deletion of the soldier's node requested, where it has one: the name at 0x57d6b9c posted
     * for it. In the soldier's own file (func_0045f8f0.cpp) */
    void requestDelete() const; /* derived name */
};

inline bool SimpleSoldierAi2Ext::isFree() const
{
    const State00abf750 *mode = modes->mode;
    if (mode && (mode->kind == 0 || mode->kind == 13))
        return false;
    if (unknown487 || unknown486)
        return false;
    const Machines00ad5370 *state = unknown380;
    return state->current == -1 && state->target8 != 3 && state->currentc == -1 &&
           !state->unknown14;
}

static_assert(offsetof(Part0043c0c0_348, at) == 0xa0 && offsetof(Part0043c0c0_348, action) == 0xd4,
              "Part0043c0c0_348");
static_assert(offsetof(State004590c0, unknown35) == 0x35 &&
                  offsetof(State004590c0, unknown38) == 0x38,
              "State004590c0");

static_assert(offsetof(Motion0043c0c0, slope1d0) == 0x1d0, "Motion0043c0c0");

static_assert(offsetof(SimpleSoldierAi2Ext, held9a8) == 0x9a8 &&
                  offsetof(SimpleSoldierAi2Ext, unknown9f0) == 0x9f0 &&
                  offsetof(SimpleSoldierAi2Ext, hitLevel) == 0xa48 &&
                  offsetof(SimpleSoldierAi2Ext, unknownd68) == 0xd68 &&
                  offsetof(SimpleSoldierAi2Ext, look570) == 0x570 &&
                  offsetof(SimpleSoldierAi2Ext, time514) == 0x514 &&
                  offsetof(SimpleSoldierAi2Ext, pos) == 0x50 &&
                  offsetof(SimpleSoldierAi2Ext, skeleton) == 0xc0 &&
                  offsetof(SimpleSoldierAi2Ext, shownPosition) == 0x280 &&
                  offsetof(SimpleSoldierAi2Ext, motion340) == 0x340 &&
                  offsetof(SimpleSoldierAi2Ext, targetInfo) == 0x350 &&
                  offsetof(SimpleSoldierAi2Ext, mesh) == 0x228 &&
                  offsetof(SimpleSoldierAi2Ext, modes) == 0x370 &&
                  offsetof(SimpleSoldierAi2Ext, codes) == 0x400 &&
                  offsetof(SimpleSoldierAi2Ext, source) == 0x430 &&
                  offsetof(SimpleSoldierAi2Ext, unknown368) == 0x368 &&
                  offsetof(SimpleSoldierAi2Ext, part388) == 0x388 &&
                  offsetof(SimpleSoldierAi2Ext, unknown5ac) == 0x5ac &&
                  offsetof(SimpleSoldierAi2Ext, unknown468) == 0x468 &&
                  offsetof(SimpleSoldierAi2Ext, unknown47c) == 0x47c &&
                  offsetof(SimpleSoldierAi2Ext, unknown487) == 0x487 &&
                  offsetof(SimpleSoldierAi2Ext, unknown48e) == 0x48e &&
                  offsetof(SimpleSoldierAi2Ext, time520) == 0x520 &&
                  offsetof(SimpleSoldierAi2Ext, time4f8) == 0x4f8 &&
                  offsetof(SimpleSoldierAi2Ext, unknown538) == 0x538 &&
                  offsetof(SimpleSoldierAi2Ext, moves) == 0x5c0 &&
                  offsetof(SimpleSoldierAi2Ext, unknowncb8) == 0xcb8 &&
                  offsetof(SimpleSoldierAi2Ext, state390) == 0x390 &&
                  offsetof(SimpleSoldierAi2Ext, record) == 0x3a8 &&
                  offsetof(SimpleSoldierAi2Ext, name3e4) == 0x3e4 &&
                  offsetof(SimpleSoldierAi2Ext, unknown498) == 0x498 &&
                  offsetof(SimpleSoldierAi2Ext, history) == 0x9b0 &&
                  offsetof(SimpleSoldierAi2Ext, unknown9dc) == 0x9dc,
              "SimpleSoldierAi2Ext");

void FUN_0043c0c0(SimpleSoldierAi2Ext *self, u32 code); /* derived name */

/* the weapon held at +0x360 replaced (FUN_0045c530 passes the one picked up) */
void FUN_00431100(SimpleSoldierAi2Ext *self, Object016b9108 *weapon,
                  int unknown2); /* derived name */

/* derived name: the soldier's shownPosition refreshed (leaf_00430580.cpp) */
void FUN_00430580(SimpleSoldierAi2Ext *soldier);

/* derived name: a count for the soldier (FUN_00abec10 acts on 0,
 * FUN_00ac0fa0 on more than 2); 1609 bytes from 0x4593b0, not written: it
 * reads the part at +0x350 as FUN_004553c0 does */
int FUN_004593b0(SimpleSoldierAi2Ext *soldier);

/* derived names: the test of a grab from the soldier to a point, with both hands or not; the byte
 * at `out` is cleared first (0x455765) */
bool FUN_00455740(SimpleSoldierAi2Ext *soldier, const Float4A &point, bool both, int unknown,
                  bool *out);

#endif
