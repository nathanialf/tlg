/* src/include/tlg_game_component0043c0c0.h: the soldier's component that
 * FUN_0043c0c0 appends codes to (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_COMPONENT0043C0C0_H
#define TLG_GAME_COMPONENT0043C0C0_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016b85e0.h"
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

/* derived names: the record at +0x348: its int at +0x58 (FUN_00ac1020) */
struct Part0043c0c0_348 { /* derived name */
    u8 unknown0[0x58];
    int unknown58; /* +0x58 */
    u8 unknown5c[0x74];
    int unknownd0; /* +0xd0 */
};

/* derived names: the part a target's model holds at +0x30, hidden by bit 0
 * of its flags at +0x5c (FUN_00430580) */
struct Part00430580 { /* derived name */
    u8 unknown0[0x5c];
    u32 flags; /* +0x5c */
};

/* derived names: a target's model (+0x50), the type registered as
 * "SoldierTarget" (FUN_00490100 at 0x4969bf, over the root object: its type
 * at +0x18 walked by FUN_004560f0): when it answers slot 5 and holds a part
 * (+0x30) that is hidden (its byte at +0x3c, or the part's bit 0), the
 * target is not shown; its position at +0x40 (FUN_00430580) */
class Model00430580 : public Object016b9108 /* derived name */
{
  public:
    virtual bool slot5(); /* derived name */

    u8 unknown24[0x4];
    Object016b85e0 *target; /* +0x28: the node (tlg_game_object004b63a0.h) */
    Part00430580 *part;     /* +0x30 */
    int kind;               /* +0x38: 9 and 10 the soldier climbs for (FUN_00ac7c90) */
    bool hidden;            /* +0x3c */
    u8 unknown3d[0x3];
    Float4A position; /* +0x40 */
};

/* the player as a soldier's target, registered as "SoldierTargetPlayer"
 * (0x5f0 bytes, FUN_00490100 at 0x496d95, derived from "SoldierTarget"):
 * two points at +0x70 and +0x80, the upper and the lower by their y
 * (FUN_004560f0 places the soldier's height between them) */
class SoldierTargetPlayer : public Model00430580
{
  public:
    u8 unknown50[0x20];
    Float4A upper; /* +0x70 (derived name) */
    Float4A lower; /* +0x80 (derived name) */
};

extern const Type00503fb0 *D_57d84e0; /* SoldierTargetPlayer's type */

/* derived names: a target of the record at +0x350, the type registered as
 * "SoldierTargetInfo" (0x90 bytes, FUN_00490100 at 0x49866f: its fields
 * "recognitionFlags" +0x58, "aiRecognitionFlags" +0x5c and "SoldierTarget"
 * +0x50), bit 7 of its recognitionFlags tested (FUN_00ac1020).
 * FUN_00430580 reads the one at +0x40: shown by bit 0 of recognitionFlags
 * when bit 3 of aiRecognitionFlags is set, otherwise bit 0 with neither bit
 * 8 of it nor bits 0 and 1 of aiRecognitionFlags (and not when its model
 * hides it); its position its own at +0x30 when bit 7 of recognitionFlags
 * is set, its model's otherwise */
struct Target0043c0c0 : Object016b9108 { /* derived name */
    u8 unknown24[0xc];
    Float4A position; /* +0x30 */
    u8 unknown40[0x10];
    Model00430580 *model; /* +0x50: "SoldierTarget" */
    /* +0x58: a word, its bit 7 tested a byte wide (`test byte [rax+0x58], 0x80`) */
    unsigned recognitionFlags;
    u32 aiRecognitionFlags; /* +0x5c */
    u8 unknown60[0x18];
    int unknown78; /* +0x78: compared with 4 and 6 (FUN_00ac7c90) */
    u8 unknown7c[0xb];
    bool unknown87; /* +0x87: set for FUN_004560f0 to place the soldier by the player's points */

    /* the model while the target takes it (+0x87) */
    Model00430580 *activeModel() const /* derived name */
    {
        return unknown87 ? model : 0;
    }

    bool shown() const
    {
        Model00430580 *shown = model;
        if (shown->slot5() && shown->part && (shown->hidden || (shown->part->flags & 1)))
            return false;
        bool enabled = recognitionFlags & 1;
        if (aiRecognitionFlags & 8)
            return enabled;
        return enabled && !(recognitionFlags & 0x100) && !(aiRecognitionFlags & 3);
    }

    const Float4A &worldPosition() const
    {
        if (recognitionFlags & 0x80)
            return position;
        return model->position;
    }
};

/* derived names: the record at +0x350 and its two targets at +0x40 and +0x50 */
struct TargetInfo0043c0c0 { /* derived name */
    u8 unknown0[0x40];
    Target0043c0c0 *target40; /* +0x40 */
    u8 unknown48[0x8];
    Target0043c0c0 *target50; /* +0x50 */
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
void FUN_00abc5b0(List00abc5b0 *list, int key, Target0043c0c0 *value);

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
    u8 unknown28[0x50];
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
    void *unknown360; /* +0x360: FUN_00ac7c90 sends nothing while there is one */
    u8 unknown368[0x8];
    Handle00acd950 *modes;     /* +0x370 */
    List00abc5b0 *list;        /* +0x378 */
    State00acd950 *unknown380; /* +0x380 */
    u8 unknown388[0x78];
    Array05943280<u32> codes; /* +0x400 */
    u8 unknown418[0x18];
    const Source00459a00 *source; /* +0x430 */
    Target00459a00 *target;       /* +0x438 */
    u8 unknown440[0x28];
    int unknown468; /* +0x468: 0 and 1 the way FUN_00ac7c90's time runs */
    u8 unknown46c[0x1a];
    bool unknown486; /* +0x486: with the next, FUN_00ac7c90 sends nothing while set */
    bool unknown487; /* +0x487: the s_Pickup events (leaf_00ad11a0.cpp) */
    u8 unknown488[0x3];
    bool unknown48b; /* +0x48b */
    u8 unknown48c[0x3];
    bool unknown48f; /* +0x48f */
    u8 unknown490[0x90];
    float time520; /* +0x520: a time (FUN_00ac1020 notes it and compares with it) */
    u8 unknown524[0x18];
    int unknown53c; /* +0x53c */
    u8 unknown540[0x470];
    Array05943280<Float4A> history; /* +0x9b0: 16-byte points, the last one read */
};

static_assert(offsetof(Target0043c0c0, model) == 0x50 &&
                  offsetof(Target0043c0c0, aiRecognitionFlags) == 0x5c &&
                  offsetof(Target0043c0c0, unknown87) == 0x87,
              "Target0043c0c0");
static_assert(offsetof(Component0043c0c0, pos) == 0x50 &&
                  offsetof(Component0043c0c0, skeleton) == 0xc0 &&
                  offsetof(Component0043c0c0, shownPosition) == 0x280 &&
                  offsetof(Component0043c0c0, motion340) == 0x340 &&
                  offsetof(Component0043c0c0, targetInfo) == 0x350 &&
                  offsetof(Component0043c0c0, mesh) == 0x228 &&
                  offsetof(Component0043c0c0, modes) == 0x370 &&
                  offsetof(Component0043c0c0, codes) == 0x400 &&
                  offsetof(Component0043c0c0, source) == 0x430 &&
                  offsetof(Component0043c0c0, unknown468) == 0x468 &&
                  offsetof(Component0043c0c0, unknown487) == 0x487 &&
                  offsetof(Component0043c0c0, time520) == 0x520 &&
                  offsetof(Component0043c0c0, history) == 0x9b0,
              "Component0043c0c0");

void FUN_0043c0c0(Component0043c0c0 *self, u32 code); /* derived name */

/* derived name: the soldier's shownPosition refreshed (leaf_00430580.cpp) */
void FUN_00430580(Component0043c0c0 *soldier);

/* derived name: a count for the soldier (FUN_00abec10 acts on 0,
 * FUN_00ac0fa0 on more than 2); 1609 bytes from 0x4593b0, not written: it
 * reads the part at +0x350 as FUN_004553c0 does */
int FUN_004593b0(Component0043c0c0 *soldier);

#endif
