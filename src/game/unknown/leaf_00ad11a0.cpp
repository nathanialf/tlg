/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_log.h"
#include "tlg_game_markerevent00ad3090.h"
#include "tlg_game_tokenizer00cbf480.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object004ba970.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object057d6660.h"
#include "tlg_game_part016a9a38_388.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_segment002a4840.h"
#include "tlg_game_trophysetting.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the handlers of a marker's events "Marker.s_Allow_Push",
 * "Marker.s_AllowExploreSlope", "Marker.s_RequestGazeTarget" and
 * "Marker.s_RequestGazeTarget_Weak", each with its .enter and .leave
 * (FUN_00ad3090 stores each handler's address after its name's hash, lea
 * at 0xad3f04 to 0xad4070). The event names the object at +0x10; when this
 * thread may use it and it is a node of the type D_5939080 points to (or
 * one derived from it), the node's first component of the type D_57d4a68
 * points to is looked up and its flag at +0xa74 (Allow_Push) or +0xa70
 * (AllowExploreSlope) set on enter and cleared on leave; the gaze target
 * handlers look the component up and change nothing. The same table's
 * s_CaptureVolume, s_CaptureUpVolume and s_CaptureDownVolume handlers set
 * and clear bits 0 to 2 of the byte at +0x46c, the s_Pickup ones the bool
 * at +0x487 (stored at 0xad3826 to 0xad3aca, each after the next event's
 * name). The event is tlg_game_markerevent00ad3090.h's. */

/* the part at +0x348 of the component (FUN_00ace8e0, FUN_00acf290) */
struct Part057d4a68_348 { /* derived name */
    u8 unknown0[0x40];
    int unknown40; /* +0x40: 1 and 0 (FUN_00ace8e0, FUN_00ace9e0) */
    u8 unknown44[0x24];
    int unknown68;     /* +0x68 */
    Float4A unknown70; /* +0x70: zero with the int at +0x68 (FUN_00acf290) */
};

/* the part at +0x340 of the component: a name at +0x24 (FUN_00ad1cc0) */
struct Part057d4a68_340 { /* derived name */
    u8 unknown0[0x24];
    Name unknown24; /* +0x24 */
    u8 unknown28[0xac];
    float unknownd4; /* +0xd4: FUN_00ad2770 acts above 1.5 */
};

struct Component057d4a68;

/* what a slot of the part at +0x378 runs: the names that end it at +0x8, a
 * list the empty name ends, and the function called when it ends, null for
 * none (FUN_00ad07f0) */
struct SlotKind057d4a68_378 { /* derived name */
    u8 unknown0[0x8];
    const Name *endNames; /* +0x8, derived name */
    u8 unknown10[0x18];
    void (*ended)(Component057d4a68 *owner, int index, float time); /* +0x28, derived name */
};

/* a slot of the part at +0x378, 0x28 bytes (leaf_00abc3b0.cpp's
 * Slot00abc3b0, as FUN_00ad07f0 reads it) */
struct Slot057d4a68_378 {                     /* derived name */
    int index;                                /* +0x0 */
    SlotKind057d4a68_378 *kind;               /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    float time18;                             /* +0x18 */
    int unknown1c;
    bool unknown20;
    int state24; /* +0x24: 1 while it runs, 2 once ended */

    /* ended when one of its kind's names is the marker's or the name at
     * 0x582accc: the time cleared and handed to the kind's function with the
     * owner (the caller's read once it knows there are names: `mov rdi,
     * [r15]` at 0xad0934, before the names' loop) */
    bool endBy(Component057d4a68 *owner, const Name &marker); /* derived name */
};

/* the part at +0x378 of the component (leaf_00abc3b0.cpp's Object00abc3b0):
 * its owner, the two slots, the slot that ended last and its object */
struct Part057d4a68_378 {     /* derived name */
    Component057d4a68 *owner; /* +0x0 */
    u8 unknown8[0x48];
    Slot057d4a68_378 slots[2];                /* +0x50 */
    Slot057d4a68_378 *endeda0;                /* +0xa0 */
    AtomicRef0045c470<Object016b9108> helda8; /* +0xa8 */
};

/* the object at +0x238 of the part at +0xd68: its node at +0x38 */
struct Holder057d4a68_d68_238 { /* derived name */
    u8 unknown0[0x38];
    Object016b85e0 *node; /* +0x38 */
};

struct Part057d4a68_d68 { /* derived name */
    u8 unknown0[0x238];
    Holder057d4a68_d68_238 *unknown238; /* +0x238 */
};

/* the part at +0x390 of the component (FUN_00ad2bc0) */
struct Part057d4a68_390 { /* derived name */
    u8 unknown0[0x24];
    float unknown24; /* +0x24: a time FUN_00acfac0 adds when it is not negative */
    u8 unknown28[0x16];
    u8 unknown3e; /* +0x3e */
    u8 unknown3f; /* +0x3f: FUN_00ad2df0 does nothing when it is set */
};

struct Component057d4a68 : Object01343880 /* derived name */
{
    u8 unknown34[0x1c];
    Float4 position; /* derived name: +0x50 (FUN_00acf3a0) */
    u8 unknown60[0x10];
    Float4 offset70; /* derived name: +0x70, added to the position by FUN_00acf3a0 */
    u8 unknown80[0x40];
    Skeleton0148a5e0 skeleton; /* +0xc0: the model whose joints FUN_00ad2770 finds by name */
    u8 unknownc8[0x10];
    Array05943280<Name> namesd8; /* +0xd8: 0xad06d0 adds the event's second name */
    u8 unknownf0[0x20];
    Filter00b36600 *filter110[1]; /* +0x110: its address handed to the search (0xacf695) */
    u8 unknown118[0x110];
    Mesh00912740 *navmesh; /* derived name: +0x228 */
    u8 unknown230[0x110];
    Part057d4a68_340 *part340; /* +0x340 */
    Part057d4a68_348 *part348; /* +0x348 */
    u8 unknown350[0x18];
    int unknown368; /* +0x368: FUN_00ad1cc0 drops the shield for 10, the spear for 9 */
    u8 unknown36c[0xc];
    Part057d4a68_378 *part378; /* +0x378 */
    u8 unknown380[0x8];
    Part016a9a38_388 *part388; /* +0x388 */
    Part057d4a68_390 *part390; /* +0x390 */
    u8 unknown398[0x48];
    int unknown3e0; /* +0x3e0: set to 1 by FUN_00ad1cc0 */
    u8 unknown3e4[0x88];
    /* +0x46c: bit 0 inside a capture volume, bit 1 an up one, bit 2 a down
     * one (the s_CaptureVolume, s_CaptureUpVolume and s_CaptureDownVolume
     * events: `or byte` and `and byte` at 0xace281 to 0xace781); an int,
     * read whole by FUN_00ad2030 (`mov eax, [rdi+0x46c]` at 0xad2165) */
    u32 captureVolumes; /* derived name */
    u8 unknown470[0xc];
    /* +0x47c: how it died, set once: 7 for "PulseDead", 9 for "FallDead"
     * (FUN_00ad0280), 1 to 4 for the "DeadType_" names (FUN_00ad0a80).
     * volatile: every read is made, two in a row with nothing between in
     * FUN_00ac2b90 (`mov ecx, [rdi+0x47c]; cmp ecx, 7; je; mov ecx,
     * [rdi+0x47c]; cmp ecx, 6` at 0xac2bcf), and the test after the trophy's
     * count is not taken from the one before it (0xad04ad, 0xad0524) */
    volatile int deadType; /* derived name */
    int unknown480;        /* +0x480: FUN_00ace7a0 acts for 1 to 5 */
    u8 unknown484[0x3];
    bool pickup;   /* derived name: +0x487, the s_Pickup events */
    u8 unknown488; /* +0x488: cleared by FUN_00acfd10 */
    u8 unknown489[0xb];
    u8 unknown494; /* +0x494: FUN_00ad2770 acts when it is set */
    u8 unknown495[0xf];
    /* +0x4a4: a time, the clock plus 25 less up to 14.99 at random
     * (FUN_00acee30; FUN_00ac0160 stores the same at its owner's +0x4a4) */
    float unknown4a4;
    u8 unknown4a8[0x1c];
    float unknown4c4; /* +0x4c4: a time, set past the one at +0x520 (FUN_00acfac0) */
    u8 unknown4c8[0xc];
    float unknown4d4; /* +0x4d4: a time (FUN_00ad0020, FUN_00ad0150) */
    u8 unknown4d8[0x48];
    float unknown520; /* +0x520: a time */
    u8 unknown524[0x524];
    int unknowna48;        /* +0xa48 */
    float unknowna4c;      /* +0xa4c */
    int unknowna50;        /* +0xa50 */
    int unknowna54;        /* +0xa54 */
    int unknowna58;        /* +0xa58 */
    int unknowna5c;        /* +0xa5c */
    int unknowna60;        /* +0xa60 */
    int unknowna64;        /* +0xa64 */
    int unknowna68;        /* +0xa68 */
    int unknowna6c;        /* +0xa6c */
    int allowExploreSlope; /* derived name: +0xa70 */
    int allowPush;         /* derived name: +0xa74 */
    u8 unknowna78[0x8];
    float unknowna80; /* +0xa80: a time (FUN_00ad2df0) */
    u8 unknowna84[0x2e4];
    Part057d4a68_d68 *partd68; /* +0xd68 */

    void setDeadType(int value) /* derived name */
    {
        if (deadType == 0)
            deadType = value;
    }

    /* dies of `type` unless it has died: FUN_00459230 with its node first
     * (FUN_00ad0a80) */
    void die(int type); /* derived name */

    /* the values from +0xa48 on reset (FUN_00ad1050: the four ints from
     * +0xa64 stored as one 16-byte zero) */
    void resetA48() /* derived name */
    {
        unknowna48 = 0;
        unknowna50 = -1;
        unknowna4c = -HUGE_VALF;
        unknowna54 = -1;
        unknowna58 = -1;
        unknowna60 = -1;
        unknowna64 = 0;
        unknowna68 = 0;
        unknowna6c = 0;
        allowExploreSlope = 0;
    }
};

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

/* the component of the type D_57d4a68 points to on the node the event
 * names, or null; a handler that stores tests it before its cast (the
 * found component's register: round 569D). The type is read here, after
 * the node's lookup (a parameter loads it before: round 569D) */
static inline Object01343880 *markerComponent(MarkerEvent00ad3090 *event) /* derived name */
{
    Object016b85e0 *node = findNamed<Object016b85e0>(event->unknown10, D_5939080);
    if (!node)
        return 0;
    return node->findComponent(D_57d4a68);
}

void FUN_00ad11a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_Allow_Push.enter" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->allowPush = 1;
    }
}

void FUN_00ad12a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_Allow_Push.leave" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->allowPush = 0;
    }
}

void FUN_00ad13a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_AllowExploreSlope.enter" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->allowExploreSlope = 1;
    }
}

void FUN_00ad14a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_AllowExploreSlope.leave" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->allowExploreSlope = 0;
    }
}

void FUN_00ad15a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_RequestGazeTarget.enter" */
{
    if (event)
        markerComponent(event);
}

void FUN_00ad1690(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_RequestGazeTarget.leave" */
{
    if (event)
        markerComponent(event);
}

void FUN_00ad1780(
    MarkerEvent00ad3090 *event) /* derived name: "Marker.s_RequestGazeTarget_Weak.enter" */
{
    if (event)
        markerComponent(event);
}

void FUN_00ad1870(
    MarkerEvent00ad3090 *event) /* derived name: "Marker.s_RequestGazeTarget_Weak.leave" */
{
    if (event)
        markerComponent(event);
}

/* the event's second name added to the component's names at +0xd8 (the
 * array's add, a tail call) */
void FUN_00ad06d0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->namesd8.add(event->unknown14);
    }
}

void FUN_00ace1a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_CaptureVolume.enter" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->captureVolumes |= 1;
    }
}

void FUN_00ace2a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_CaptureVolume.leave" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->captureVolumes &= ~1;
    }
}

void FUN_00ace3a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_CaptureUpVolume.enter" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->captureVolumes |= 2;
    }
}

void FUN_00ace4a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_CaptureUpVolume.leave" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->captureVolumes &= ~2;
    }
}

void FUN_00ace5a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_CaptureDownVolume.enter" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->captureVolumes |= 4;
    }
}

void FUN_00ace6a0(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_CaptureDownVolume.leave" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->captureVolumes &= ~4;
    }
}

void FUN_00acef90(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_Pickup.enter" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->pickup = true;
    }
}

void FUN_00acf090(MarkerEvent00ad3090 *event) /* derived name: "Marker.s_Pickup.leave" */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->pickup = false;
    }
}

/* derived names: the trophy counters of the same table (lea at 0xad43c8 and
 * 0xad43fc): a count of the save record's perpetual data
 * (tlg_game_object016b1c18.h: +0x108 of the object at 0x57c9390;
 * "soldierKillByBoy" at +0xb4 or "soldierPulseKill" at +0xb8) is raised; at
 * the threshold the trophy setting holds (tlg_game_trophysetting.h) the
 * trophy is unlocked (FUN_00cb5f90, as the script's "UnlockTrophy" does);
 * the progress is reported (FUN_00a1cd10) and the data saved (FUN_00a26130,
 * as "SavePerpetual" does). */

/* the record at +0x900 of the record at +0x38: the time at +0x44
 * (FUN_00ad0020, FUN_00ad0150) */
struct Component057d4a68;

/* the object at +0x18 of the record's member at +0x50: the object it holds
 * at +0x5b8 (FUN_00ad1cc0 compares its name with the component's node's) */
struct Member057c9390_38_900_50 { /* derived name */
    u8 unknown0[0x18];
    Object004ba970 *unknown18; /* +0x18 */
};

/* what a grab of the record is: 1 at +0x24 for the test of FUN_004562f0,
 * else FUN_00455740's */
struct Grab00ad2030 { /* derived name */
    u8 unknown0[0x24];
    int kind; /* derived name: +0x24 */
};

struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x18];
    Component057d4a68 **components18; /* +0x18: the components (FUN_00ad0280) */
    int count20;                      /* +0x20: their count */
    u8 unknown24[0x1d];
    u8 unknown41; /* +0x41: FUN_00ad2770 does nothing when it is set */
    u8 unknown42[0x2];
    float unknown44; /* +0x44 */
    u8 unknown48[0x8];
    Member057c9390_38_900_50 *unknown50; /* +0x50 */
    u8 unknown58[0x78];
    Name named0;     /* +0xd0: released by FUN_00acec80 */
    float unknownd4; /* +0xd4: the time at +0x44 when the name was released */
    u8 unknownd8[0x10];
    Name namee8; /* +0xe8: a component's name (FUN_00ad1cc0) */
    u8 unknownec[0x89];
    u8 unknown175; /* +0x175: clear for FUN_00ad2770 to act */
    u8 unknown176[0x2];
    /* +0x178, +0x180: the grab with both hands and the one of a run
     * (FUN_00ad2030) */
    Grab00ad2030 *grab;    /* derived name */
    Grab00ad2030 *runGrab; /* derived name */
    u8 unknown188[0x5e];
    u8 unknown1e6; /* +0x1e6: the same as +0x175 */
    u8 unknown1e7[0x21];
    u8 unknown208; /* +0x208 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Member057c9390_38_900 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
    u8 unknown40[0xc8];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

struct Trophies00cb5f90; /* derived name */

/* the script VM's thread the game's functions run on: its state at +0x8
 * (FUN_00ad4580) */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

/* the script functions' registry (+0x40 of the game): its lock at +0x8 and
 * the thread at +0x20, null before there is one (FUN_00ad4580 reads the
 * state through it either way) */
struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

/* the world (+0x108 of the game), as far as its readers go
 * (tlg_game_object01388080.h's World05938c40): a thread that is not the
 * writer at +0x248 takes a reader's place in the count at +0x23c and gives
 * it back with an atomic decrement */
struct World00ad2770 { /* derived name */

    void lockRead() /* derived name */
    {
        if (scePthreadSelf() != writer)
            FUN_01331c10(&readers);
    }

    void unlockRead() /* derived name */
    {
        if (scePthreadSelf() != writer)
            __sync_fetch_and_sub(&readers.count, 1);
    }

    u8 unknown0[0x23c];
    ReadLock01331c10 readers; /* +0x23c */
    u8 unknown240[0x8];
    pthread_t writer; /* +0x248 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x40];
    ScriptFunctions05938c40 *functions; /* +0x40 */
    u8 unknown48[0xc0];
    World00ad2770 *world; /* +0x108 */
    u8 unknown110[0xe58];
    Trophies00cb5f90 *unknownf68; /* +0xf68 */
};

extern Object057c9390 *D_57c9390;
extern Object05938c40 *D_5938c40;

void FUN_00cb5f90(Trophies00cb5f90 *member, const char *name); /* derived name */
void FUN_00a1cd10(const char *name, int progress);             /* derived name */

void FUN_00ad2cf0(MarkerEvent00ad3090 *) /* derived name */
{
    Object016ce308 *counts = D_57c9390->unknown108->PerpetualData.get();
    int count = ++counts->soldierKillByBoy;
    if (count >= FUN_00a285e0()->soldierHelmetDefeat)
        FUN_00cb5f90(D_5938c40->unknownf68, "TROPHY_Pull_off_Soldier_Helmet");
    FUN_00a1cd10("TROPHY_Pull_off_Soldier_Helmet", counts->soldierKillByBoy);
    FUN_00a26130(D_57c9390->unknown108);
}

void FUN_00ad2d70(MarkerEvent00ad3090 *) /* derived name */
{
    Object016ce308 *counts = D_57c9390->unknown108->PerpetualData.get();
    int count = ++counts->soldierPulseKill;
    if (count >= FUN_00a285e0()->soldierPulseKill)
        FUN_00cb5f90(D_5938c40->unknownf68, "TROPHY_Pulse_Soldier_Defeat");
    FUN_00a1cd10("TROPHY_Pulse_Soldier_Defeat", counts->soldierPulseKill);
    FUN_00a26130(D_57c9390->unknown108);
}

/* derived names: the handlers of the same table found by their shape (the
 * component of the type D_57d4a68 points to on the node the event names);
 * their events' names are not traced. */
struct
    Value00ad1960 { /* derived name: the int at +0x44 of the component of the type D_57d5968 points to */
    u8 unknown0[0x44];
    int unknown44;
};

extern Type00503fb0 *D_57d5968; /* derived name */
extern Type00503fb0 *D_5945fa0; /* derived name: OverlapSensorExt's type (regs) */
extern const Name D_57d6b9c;    /* derived name */
extern const Name D_57d6b8c;    /* derived name */

void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */

void FUN_00ace8e0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->part348->unknown40 = 1;
    }
}

void FUN_00ace9e0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->part348->unknown40 = 0;
    }
}

void FUN_00acf290(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event)) {
            Part057d4a68_348 *part = static_cast<Component057d4a68 *>(component)->part348;
            part->unknown68 = 0;
            part->unknown70.set(0, 0, 0, 0);
        }
    }
}

void FUN_00ad1960(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event)) {
            if (Object016b85e0 *node = component->node) {
                if (Object01343880 *other = node->component(D_57d5968))
                    reinterpret_cast<Value00ad1960 *>(other)->unknown44 = 0;
            }
        }
    }
}

// NONMATCHING: the second search's registers: the base finds into rcx with the counter in edx
// (0xacfe3c), this build rdx and ecx; casting before the null test changes nothing (round 573D). The
// cast folded into the search's phi (a static inline helper returning the typed component, cookbook
// 10301) moves the found component to rsi and the array to rdx, the counter still ecx: not the base's
// (round 1562S, one compile, taken back)
void FUN_00acfd10(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            Object016b85e0 *node = component->partd68->unknown238->node;
            if (OverlapSensorExt *sensor =
                    static_cast<OverlapSensorExt *>(node->component(D_5945fa0)))
                sensor->setActive(1);
            component->unknown488 = 0;
        }
    }
}

// NONMATCHING: FUN_00acfd10's residual (the second search's registers)
void FUN_00acfea0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            Object016b85e0 *node = component->partd68->unknown238->node;
            if (OverlapSensorExt *sensor =
                    static_cast<OverlapSensorExt *>(node->component(D_5945fa0)))
                sensor->setActive(0);
        }
    }
}

void FUN_00ace7a0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            if (unsigned(component->unknown480 - 1) <= 4) {
                if (Object016b85e0 *node = component->node)
                    FUN_004a6bf0(D_57d6b9c, D_57d6b8c, node->name);
            }
        }
    }
}

void FUN_00ad1050(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->resetA48();
    }
}

void FUN_00ad0020(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->unknown4d4 =
                D_57c9390->unknown38->unknown900->unknown44 + 4.0f;
    }
}

void FUN_00ad0150(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->unknown4d4 =
                D_57c9390->unknown38->unknown900->unknown44 + 4.0f;
    }
}

/* derived names: a handler of the same table found by its shape (its
 * event's name is not traced): the component's time at +0x4a4 set to the
 * clock plus 25 less up to 14.99 at random, as FUN_00ac0160 sets it (the
 * one constant -14.99f / 2^30 at 0x14d8dd8: RAND_MAX is 0x3fffffff) */
// NONMATCHING: 347 against 346 bytes, every instruction the base's but two registers: the node the
// name names and the component found trade r12 and r15 (the base's node r12, component r15, so the
// store is `[r15+0x4a4]` and the node's operands carry no SIB byte). The sibling handlers store with
// no call after the search; here rand() keeps the component live across a call. Casting before the
// test gives the same bytes (round 586C)
void FUN_00acee30(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            static_cast<Component057d4a68 *>(component)->unknown4a4 =
                D_57c9390->unknown38->unknown900->unknown44 +
                (25.0f - 14.99f * (rand() / (float)RAND_MAX));
    }
}

/* derived names: more handlers of the same table found by their shape;
 * their events' names are not traced. The callees take the component, its
 * node or the event's fields as the handlers pass them; none is traced. */

/* the object FUN_0045f4e0 returns for a node: its bits at +0x60, a change
 * of them marked in bit 2 of the flags at +0x20 */
struct Value0045f4e0 { /* derived name */
    u8 unknown0[0x20];
    u8 flags; /* +0x20 */
    u8 unknown21[0x3f];
    u32 unknown60; /* +0x60 */

    void set60(u32 bits) /* derived name */
    {
        u32 value = unknown60 | bits;
        if (unknown60 != value) {
            unknown60 = value;
            flags |= 4;
        }
    }

    void assign60(u32 value) /* derived name */
    {
        if (unknown60 != value) {
            unknown60 = value;
            flags |= 4;
        }
    }
};

void FUN_0045ce80(Object01343880 *component);         /* derived name */
void FUN_00455050(Object016b85e0 *node, Name *name);  /* derived name */
Value0045f4e0 *FUN_0045f4e0(Object016b85e0 *node);    /* derived name */
void FUN_0043bdc0(Object01343880 *component, bool t); /* derived name */
void FUN_0048d080(Object016b85e0 *node);              /* derived name */

void FUN_00acf190(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            FUN_0045ce80(component);
    }
}

/* markerComponent for a name the handler holds */
static inline Object01343880 *markerComponentOf(const Name &name) /* derived name */
{
    Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080);
    if (!node)
        return 0;
    return node->findComponent(D_57d4a68);
}

/* the event's three fields handed on (as FUN_00ad06b0) unless the
 * component's byte at +0x488 is set. The object's name is one reference
 * for the lookup and the call (the base keeps its address, `lea r14,
 * [r12+0x10]`, and reads the index through it) */
void FUN_00ad0580(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        Name &name = event->unknown10;
        Object01343880 *component = markerComponentOf(name);
        if (component && !static_cast<Component057d4a68 *>(component)->unknown488)
            FUN_00ad4580(&event->unknownc, &name, &event->unknown14);
    }
}

// NONMATCHING: FUN_00ad0e10: 70/82, 274 bytes both (mini with func_00503fb0.cpp): the search's registers: the base finds the component into rax with the count in ecx and the counter in edx; this build rdx, eax and ecx (the found component allocated after the count). FUN_00ad06d0, the same shape with a `lea` for the first argument, is equal.
void FUN_00ad0e10(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            FUN_00455050(component->node, &event->unknown14);
    }
}

void FUN_00ad0f30(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event)) {
            if (Value0045f4e0 *value = FUN_0045f4e0(component->node))
                value->set60(0x400000);
        }
    }
}

/* the component told whether the event's second name begins with 't' */
void FUN_00ad1ad0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event))
            FUN_0043bdc0(component, *event->unknown14.string() == 't');
    }
}

void FUN_00ad1ef0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *component = markerComponent(event)) {
            if (D_57c9390->unknown38->unknown900)
                FUN_0048d080(component->node);
        }
    }
}

void FUN_0048e040(Object01343880 *component, bool on); /* derived name */

/* the component told whether the event's second name is "true" (when the
 * record at +0x900 is there); for any other name the bits at +0x60 of its
 * node's value are cleared. The event is not tested */
void FUN_00aceae0(MarkerEvent00ad3090 *event) /* derived name */
{
    bool on = event->unknown14 == Name("true", false);
    if (Object01343880 *component = markerComponent(event)) {
        if (D_57c9390->unknown38->unknown900)
            FUN_0048e040(component, on);
        if (!on) {
            if (Value0045f4e0 *value = FUN_0045f4e0(component->node))
                value->assign60(0);
        }
    }
}

/* the event's three fields handed on (as FUN_00ad06b0), the record's name at
 * +0xd0 released with the time it was at +0xd4, and the component's time at
 * +0x4a4 set 20 ahead */
void FUN_00acec80(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        Name &name = event->unknown10;
        if (Object01343880 *component = markerComponentOf(name)) {
            FUN_00ad4580(&event->unknownc, &name, &event->unknown14);
            Member057c9390_38_900 *record = D_57c9390->unknown38->unknown900;
            record->named0.release();
            /* the object is read again here, before the time is copied
             * (0xacede9: reloaded on the release's path only, and kept in
             * rax over the store to +0xd4) */
            Object057c9390 *data = D_57c9390;
            record->unknownd4 = record->unknown44;
            static_cast<Component057d4a68 *>(component)->unknown4a4 =
                data->unknown38->unknown900->unknown44 + 20.0f;
        }
    }
}

struct SimpleSoldierAi2Ext; /* leaf_0043c0c0.cpp */

extern Type00503fb0 *D_57d6660; /* derived name */

void FUN_0043c0c0(SimpleSoldierAi2Ext *self, u32 code); /* derived name */

/* while the component's time at +0x4c4 is past the one at +0x520, one event
 * in three gives it the code 0x6f; else the code 0x6e, and the time is set
 * past the one at +0x520 by the part's time at +0x24, or when that is
 * negative (or there is no part) by the named object's at +0x254, 60 when
 * that is negative too */
void FUN_00acfac0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            if (component->unknown4c4 > component->unknown520) {
                if ((unsigned)rand() % 3 == 0)
                    FUN_0043c0c0(reinterpret_cast<SimpleSoldierAi2Ext *>(component), 0x6f);
            } else {
                FUN_0043c0c0(reinterpret_cast<SimpleSoldierAi2Ext *>(component), 0x6e);
                float from = component->unknown520;
                Part057d4a68_390 *part = component->part390;
                float time;
                if (part && part->unknown24 >= 0.0f) {
                    time = part->unknown24;
                } else {
                    time = 60.0f;
                    if (Object057d6660 *object =
                            findNamedOf<Object057d6660>(D_57d6b8c, D_57d6660)) {
                        float objectTime = object->unknown254;
                        time = objectTime >= 0.0f ? objectTime : 60.0f;
                    }
                }
                component->unknown4c4 = from + time;
            }
        }
    }
}

/* this file's names, in the order FUN_00ad3090 (the file's initializer) makes
 * them (0xad31e6 to 0xad37f4) */
extern const char D_15a813c[37];
extern const char D_15a8161[21];
extern const char D_15a8176[25];
extern const char D_15a818f[33];
extern const char D_15a81b0[36];
extern const char D_15a81d4[31];
extern const char D_15a81f3[18];
extern const char D_15a8205[24];
extern const char D_15a821d[17];
extern const char D_15a822e[18];
extern const char D_15a8240[7];
extern const char D_15a8247[14];
extern const char D_15cb026[11];
extern const char D_15cb031[13];
extern const char D_15a8255[10];
extern const char D_15a825f[9];
extern const char D_15a8268[40];
extern const char D_15a8290[15];
extern const char D_15a829f[17];
extern const char D_15a82b0[19];
extern const char D_15a82c3[13];
extern const char D_15a82d0[13];
extern const char D_15a82dd[15];
extern const char D_15a82ec[22];
extern const char D_15a8302[24];
extern const char D_15a831a[26];
extern const char D_15a8334[8];
extern const char D_15a833c[5];

static Name D_582c770(D_15a813c, false);
static Name D_582c7b4(D_15a8161, false);
static Name D_582c7bc(D_15a8176, false);
static Name D_582c7a8(D_15a818f, false);
static Name D_582c7a4(D_15a81b0, false);
static Name D_582c7a0(D_15a81d4, false);
static Name D_582ccd0(D_15a81f3, false);
static Name D_582c774(D_15a8205, false);
static Name D_582c778(D_15a821d, false);
static Name D_582c77c(D_15a822e, false);
static Name D_582c754(D_15a8240, false);
static Name D_582c758(D_15a8247, false);
static Name D_582c7ac(D_15cb026, false);
static Name D_582c7b0(D_15cb031, false);
static Name D_582c75c(D_15a8255, false);
static Name D_582c760(D_15a825f, false);
static Name D_582ccd4(D_15a8268, false);
static Name D_582c78c(D_15a8290, false);
static Name D_582c790(D_15a829f, false);
static Name D_582c794(D_15a82b0, false);
static Name D_582c784(D_15a82c3, false);
static Name D_582c79c(D_15a82d0, false);
static Name D_582c7b8(D_15a82dd, false);
static Name D_582c780(D_15a82ec, false);
static Name D_582c798(D_15a8302, false);
static Name D_582c788(D_15a831a, false);
static Name D_582c750(D_15a8334, false);
static Name D_582c764(D_15a833c, false);

/* the time at +0x28 of the part at +0x388 of every other component of the
 * record's changed by `change`, 0 at least */
static inline void changeOthers(Component057d4a68 *component, float change) /* derived name */
{
    Member057c9390_38_900 *record = D_57c9390->unknown38->unknown900;
    for (int i = 0, count = record->count20; i < count; ++i) {
        Component057d4a68 *other = record->components18[i];
        if (other != component) {
            Part016a9a38_388 *part = other->part388;
            part->unknown28 = std::max(0.0f, part->unknown28 + change);
        }
    }
}

/* by the event's second name: "Charge" and "DeathInBattle" lower the others'
 * times by 10 and 15, "PulseDead" counts a pulse defeat (FUN_00ad2d70) and
 * sets the component's dead type to 7, "FallDead" to 9, each while it is 0 */
void FUN_00ad0280(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            if (D_582c754 == event->unknown14) {
                changeOthers(component, -10.0f);
            } else if (D_582c758 == event->unknown14) {
                changeOthers(component, -15.0f);
            } else if (D_582c75c == event->unknown14) {
                if (component->deadType == 0)
                    FUN_00ad2d70(event);
                component->setDeadType(7);
            } else if (D_582c760 == event->unknown14) {
                component->setDeadType(9);
            }
        }
    }
}

/* the count at +0x2c of the perpetual data's record raised and the data
 * saved (as the trophy counters above) unless the byte at +0x3e of the
 * component's part at +0x390 is set; the event is not tested */
void FUN_00ad2bc0(MarkerEvent00ad3090 *event) /* derived name */
{
    Object01343880 *component = markerComponent(event);
    if (component && !static_cast<Component057d4a68 *>(component)->part390->unknown3e) {
        Object057c9390 *data = D_57c9390;
        ++data->unknown108->PerpetualData.get()->numCaptured;
        FUN_00a26130(data->unknown108);
    }
}

/* derived names: the two tables FUN_00ad3090 (this file's static initializer)
 * builds: each event's name, copied into the name
 * table (literal false), and its handler, the second table's second entry
 * a copy of the name at 0x582c770 (which three of this file's functions
 * read: FUN_00ad1cc0, FUN_00ad2030, FUN_00ad2770). Each is destroyed by the
 * array destructor the compiler writes for it: FUN_00ad4a80 and FUN_00ad4af0
 * (registered at 0xad40d8 and 0xad4430). */
extern const char D_15a8341[29];
extern const char D_15a835e[29];
extern const char D_15a837b[31];
extern const char D_15a839a[31];
extern const char D_15a83b9[33];
extern const char D_15a83da[33];
extern const char D_15a83fb[31];
extern const char D_15a841a[24];
extern const char D_15a8432[25];
extern const char D_15a844b[30];
extern const char D_15a8469[27];
extern const char D_15a8484[27];
extern const char D_15a849f[22];
extern const char D_15a84b5[22];
extern const char D_15a84cb[30];
extern const char D_15a84e9[30];
extern const char D_15a8507[25];
extern const char D_15a8520[25];
extern const char D_15a8539[36];
extern const char D_15a855d[30];
extern const char D_15a857b[27];
extern const char D_15a8596[27];
extern const char D_15a85b1[25];
extern const char D_15a85ca[25];
extern const char D_15a85e3[18];
extern const char D_15a85f5[18];
extern const char D_15a8607[16];
extern const char D_15a8617[27];
extern const char D_15a8632[24];
extern const char D_15a864a[24];
extern const char D_15a8662[27];
extern const char D_15a867d[45];
extern const char D_15a86aa[50];
extern const char D_15a86dc[32];
extern const char D_15a86fc[26];
extern const char D_15a8716[26];
extern const char D_15a8730[33];
extern const char D_15a8751[33];
extern const char D_15a8772[33];
extern const char D_15a8793[33];
extern const char D_15a87b4[38];
extern const char D_15a87da[38];
extern const char D_15a8800[40];
extern const char D_15a8828[29];
extern const char D_15a8845[29];
extern const char D_15a8862[37];
extern const char D_15a8887[24];
extern const char D_15a889f[24];
extern const char D_15a88b7[36];
extern const char D_15a88db[40];
extern const char D_15a8903[36];
extern const char D_15a8927[29];
extern const char D_15a8944[29];
extern const char D_15a8961[25];
extern const char D_15a897a[29];
extern const char D_15a8997[32];
extern const char D_15a89b7[35];
extern const char D_15a89da[36];
extern const char D_15a89fe[31];

void FUN_00aceae0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00acec80(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00acf190(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00acf3a0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00acfac0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad0280(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad0580(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad06b0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad07f0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad0a70(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad0a80(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad0e10(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad0f30(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1ad0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1c10(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1ca0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1cc0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1ec0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1ed0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1ee0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad1ef0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad2020(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad2030(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad2770(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad2bc0(MarkerEvent00ad3090 *event); /* derived name */
void FUN_00ad2df0(MarkerEvent00ad3090 *event); /* derived name */

MarkerHandlerEntry00ad3090 D_582c7c0[] = {
    {Name(D_15a8341, false), FUN_00ace1a0},
    {Name(D_15a835e, false), FUN_00ace2a0},
    {Name(D_15a837b, false), FUN_00ace3a0},
    {Name(D_15a839a, false), FUN_00ace4a0},
    {Name(D_15a83b9, false), FUN_00ace5a0},
    {Name(D_15a83da, false), FUN_00ace6a0},
    {Name(D_15a83fb, false), FUN_00ace7a0},
    {Name(D_15a841a, false), FUN_00ace8e0},
    {Name(D_15a8432, false), FUN_00ace9e0},
    {Name(D_15a844b, false), FUN_00aceae0},
    {Name(D_15a8469, false), FUN_00acec80},
    {Name(D_15a8484, false), FUN_00acee30},
    {Name(D_15a849f, false), FUN_00acef90},
    {Name(D_15a84b5, false), FUN_00acf090},
    {Name(D_15a84cb, false), FUN_00acf190},
    {Name(D_15a84e9, false), FUN_00acf290},
    {Name(D_15a8507, false), FUN_00acf3a0},
    {Name(D_15a8520, false), FUN_00acf290},
    {Name(D_15a8539, false), FUN_00acfac0},
    {Name(D_15a855d, false), 0},
    {Name(D_15a857b, false), FUN_00acfd10},
    {Name(D_15a8596, false), FUN_00acfea0},
    {Name(D_15a85b1, false), FUN_00ad0020},
    {Name(D_15a85ca, false), FUN_00ad0150},
    {Name(D_15a85e3, false), FUN_00ad0280},
    {Name(D_15a85f5, false), FUN_00ad0580},
    {Name(D_15a8607, false), FUN_00ad06b0},
    {Name(D_15a8617, false), FUN_00ad06d0},
    {Name(D_15a8632, false), FUN_00ad07f0},
    {Name(D_15a864a, false), FUN_00ad0a70},
    {Name(D_15a8662, false), FUN_00ad0a80},
    {Name(D_15a867d, false), FUN_00ad0e10},
    {Name(D_15a86aa, false), FUN_00ad0f30},
    {Name(D_15a86dc, false), FUN_00ad1050},
    {Name(D_15a86fc, false), FUN_00ad11a0},
    {Name(D_15a8716, false), FUN_00ad12a0},
    {Name(D_15a8730, false), FUN_00ad13a0},
    {Name(D_15a8751, false), FUN_00ad14a0},
    {Name(D_15a8772, false), FUN_00ad15a0},
    {Name(D_15a8793, false), FUN_00ad1690},
    {Name(D_15a87b4, false), FUN_00ad1780},
    {Name(D_15a87da, false), FUN_00ad1870},
    {Name(D_15a8800, false), FUN_00ad1960},
    {Name(D_15a8828, false), FUN_00ad1ad0},
    {Name(), 0},
};

MarkerHandlerEntry00ad3090 D_582ca90[] = {
    {Name(D_15a8845, false), FUN_00ad1c10},
    {D_582c770, FUN_00ad1ca0},
    {Name(D_15a8862, false), 0},
    {Name(D_15a8887, false), FUN_00ad1cc0},
    {Name(D_15a889f, false), FUN_00ad1cc0},
    {Name(D_15a88b7, false), FUN_00ad1ec0},
    {Name(D_15a88db, false), FUN_00ad1ed0},
    {Name(D_15a8903, false), FUN_00ad1ee0},
    {Name(D_15a8927, false), FUN_00ad1ef0},
    {Name(D_15a8944, false), FUN_00ad2020},
    {Name(D_15a8961, false), FUN_00ad2030},
    {Name(D_15a897a, false), FUN_00ad2770},
    {Name(D_15a8997, false), FUN_00ad2bc0},
    {Name(D_15a89b7, false), FUN_00ad2cf0},
    {Name(D_15a89da, false), FUN_00ad2d70},
    {Name(D_15a89fe, false), FUN_00ad2df0},
    {Name(), 0},
};

/* the names made after the tables (0xad4478 to 0xad4577) */
extern const char D_15a8a1d[24];
extern const char D_15a8a35[20];
extern const char D_15a8a6c[13];

static Name D_582c76c(D_15a8a1d, false);
static Name D_582c768(D_15a8a35, false);
static Name D_582ccd8(D_15a82ec, false);
static Name D_582ccdc(D_15a8302, false);
static Name D_582cce0(D_15a8a6c, false);

/* unless the byte at +0x3f of the component's part at +0x390 is set: the
 * count at +0x54 raised, and a defeat within a quarter second of the
 * component's time at +0xa80 counted for the trophy (as the counters above).
 * The event is not tested; the component is looked up twice */
static inline void countTricoDefeat(MarkerEvent00ad3090 *event) /* derived name */
{
    if (Object01343880 *component = markerComponent(event)) {
        if (D_57c9390->unknown38->unknown900->unknown44 -
                static_cast<Component057d4a68 *>(component)->unknowna80 <
            0.25f) {
            Object016ce308 *counts = D_57c9390->unknown108->PerpetualData.get();
            int count = ++counts->soldierRescueKill;
            if (count >= FUN_00a285e0()->soldierRescueKill)
                FUN_00cb5f90(D_5938c40->unknownf68, "TROPHY_Trico_Soldier_Defeat");
            FUN_00a1cd10("TROPHY_Trico_Soldier_Defeat", counts->soldierRescueKill);
            FUN_00a26130(D_57c9390->unknown108);
        }
    }
}

void FUN_00ad2df0(MarkerEvent00ad3090 *event) /* derived name */
{
    Object01343880 *component = markerComponent(event);
    if (component && !static_cast<Component057d4a68 *>(component)->part390->unknown3f) {
        ++D_57c9390->unknown108->GameProgress.get()->soldierKillByCondor;
        countTricoDefeat(event);
    }
}

extern const Name D_582accc; /* func_00abd0f0.cpp's */

inline bool Slot057d4a68_378::endBy(Component057d4a68 *owner, const Name &marker)
{
    for (const Name *name = kind->endNames; name->index; ++name) {
        if (marker == *name || D_582accc == *name) {
            const float time = time18;
            state24 = 2;
            time18 = 0.0f;
            if (kind->ended)
                kind->ended(owner, index, time);
            return true;
        }
    }
    return false;
}

/* each running slot of the component's part at +0x378 whose kind is ended
 * by the event's second name, or by the name at 0x582accc, ends, and the
 * slot and its object are kept as the part's last */
// NONMATCHING: FUN_00ad07f0: 636 against 636 bytes, 164 of 171 instructions (mini with func_00503fb0.cpp
// and leaf_00c831d0.cpp): two registers of the names' loop trade places: the base keeps the name read
// in edx and the marker's in esi (`mov edx, [rcx]` at 0xad092a, `mov esi, [r10+0x14]` at 0xad0937), this
// build esi and edx. The owner's read before the loop is the base's (the caller's guard on the first
// name, round 888E); a do-while over the names gives the same bytes.
void FUN_00ad07f0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Part057d4a68_378 *part = static_cast<Component057d4a68 *>(found)->part378;
            for (int i = 0; i < 2; ++i) {
                Slot057d4a68_378 &slot = part->slots[i];
                if (slot.state24 == 1 && slot.kind->endNames->index &&
                    slot.endBy(part->owner, event->unknown14)) {
                    part->endeda0 = &slot;
                    part->helda8 = slot.held10;
                }
            }
        }
    }
}

/* the two names of func_0045f8f0.cpp's table at 0x57d5190 (8 bytes apart) */
extern const Name D_57d5190; /* derived name */
extern const Name D_57d5198; /* derived name */

/* the component leaves its capture volumes; the event at 0x582c770 is handed
 * on with "S_shoulder_end_shock_MK" when the record's name at +0xe8 is the
 * component's; the int at +0x3e0 set when the object held through the
 * record's +0x50 has the node's name and the part's name at +0x24 is neither
 * of the table's; then with "S_drop_shield_MKE" for the state 10 at +0x368
 * and "S_drop_spear_MKE" for 9 */
void FUN_00ad1cc0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        Name &name = event->unknown10;
        if (Object01343880 *found = markerComponentOf(name)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            component->captureVolumes &= ~7;
            if (D_57c9390->unknown38->unknown900->namee8 == component->Object016b9108::name)
                FUN_00ad4580(&D_582c770, &name, &D_582c774);
            if (Object004ba970 *holder = D_57c9390->unknown38->unknown900->unknown50->unknown18) {
                if (Object016b85e0 *node = component->node) {
                    Object016b9108 *held = holder->unknown5b8;
                    if (held && held->name == node->name) {
                        const Name &part = component->part340->unknown24;
                        if (!(part == D_57d5190) && !(part == D_57d5198))
                            component->unknown3e0 = 1;
                    }
                }
            }
            switch (component->unknown368) {
            case 9:
                FUN_00ad4580(&D_582c770, &name, &D_582c778);
                break;
            case 10:
                FUN_00ad4580(&D_582c770, &name, &D_582c77c);
                break;
            }
        }
    }
}

void FUN_00c59ef0(Object016b85e0 *node); /* derived name */
/* derived name: a point of the component (three floats of it summed with
 * the vector at 0x57d5240; not traced further) */
void FUN_004553c0(Float4A *point, Component057d4a68 *component, int unknown);

/* the model's joint of the name, null without the model or the joint */
static inline Joint0148a5e0 *jointNamed(const Skeleton0148a5e0 &skeleton,
                                        const Name &name) /* derived name */
{
    if (!skeleton.model)
        return 0;
    const s16 index = skeleton.jointIndex(name);
    if (index < 0)
        return 0;
    return skeleton.model->joints.at(index).get();
}

/* a component in a down capture volume whose part is of the name at
 * 0x582c7b8: its right hand's and lower arm's joints are updated under the
 * world's read lock, and when the component's point is within 0.2 of the
 * segment between them, the record's holder is not escaping, the byte at
 * +0x494 is set, the record's bytes at +0x175 and +0x1e6 are clear and the
 * part's float at +0xd4 is above 1.5, the event at 0x582c770 is handed on
 * with the name at 0x582c7bc and the component leaves the down volume. The
 * record's byte at +0x41 stops all of it. */
// NONMATCHING: FUN_00ad2770: 1087 bytes against 1099 (mini with func_00503fb0.cpp, leaf_00c831d0.cpp and
// joints.cpp; round 908E, 1 compile), the frame, the locks, the calls and the tail the base's. Two residuals:
// (1) after the first joint's lookup the base tests the model again on the
// paths that went through a search loop (`test r8, r8` at 0xad2963; the empty bucket and the zero count jump past
// it to 0xad296c) and reads the model's +0x478 again, where this build keeps +0x478 in r8d over both lookups and
// has no second test: at the link the two lookups' loads were not merged before the last JumpThreading in the
// base (lead: what stands between them at the unit stage, a helper of another shape or a member's own lookup);
// (2) the two vector locals are the other way round in the frame (the point at -0x50, the nearest at -0x40;
// not read again since round 1706E made them Float4A for FUN_002a4840's one declaration: 1087 bytes as before).
// The record's byte is tested ahead of the event in the text (round 1990X): the base reads it into al and tests
// al below the event's own test (0xad27ae), which the other order folds into one compare
void FUN_00ad2770(MarkerEvent00ad3090 *event) /* derived name */
{
    if (!D_57c9390->unknown38->unknown900->unknown41 && event) {
        Name &name = event->unknown10;
        if (Object01343880 *found = markerComponentOf(name)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            if ((component->captureVolumes & 4) && component->part340->unknown24 == D_582c7b8) {
                Joint0148a5e0 *hand = jointNamed(component->skeleton, D_582c7ac);
                Joint0148a5e0 *arm = jointNamed(component->skeleton, D_582c7b0);
                if (hand && arm) {
                    D_5938c40->world->lockRead();
                    FUN_00c59ef0(hand);
                    D_5938c40->world->unlockRead();
                    D_5938c40->world->lockRead();
                    FUN_00c59ef0(arm);
                    D_5938c40->world->unlockRead();
                    if (Object004ba970 *holder =
                            D_57c9390->unknown38->unknown900->unknown50->unknown18) {
                        Float4A point;
                        FUN_004553c0(&point, component, 1);
                        Float4A nearest;
                        if (FUN_002a4840(point, hand->unknown120, arm->unknown120, &nearest) <=
                                0.2f &&
                            !FUN_004ba970(holder) && component->unknown494 &&
                            !D_57c9390->unknown38->unknown900->unknown175 &&
                            !D_57c9390->unknown38->unknown900->unknown1e6 &&
                            component->part340->unknownd4 > 1.5f) {
                            FUN_00ad4580(&D_582c770, &name, &D_582c7bc);
                            component->captureVolumes &= ~4;
                        }
                    }
                }
            }
        }
    }
}

/* the point `time` ahead of the holder (leaf_004ba640 not written): its
 * point moved by the mean of its last velocities */
Float4A FUN_004ba640(const Object004ba970 *holder, float time, float window); /* derived name */

/* derived name: the angle in degrees at the component between a point and
 * the holder's */
static inline float angleBetween(const Component057d4a68 *component, const Float4A &point,
                                 const Object004ba970 *holder)
{
    const Float4 &from = component->position;
    float cosine = (holder->position.x - from.x) * (point.x - from.x) +
                   (holder->position.y - from.y) * (point.y - from.y) +
                   (holder->position.z - from.z) * (point.z - from.z);
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
}

/* derived name: how far the way from the holder to a point is free on the
 * component's navigation mesh: the point itself, where the search was
 * stopped, or the holder's when there is no answer */
static inline Float4A reachable(const Component057d4a68 *component, const Object004ba970 *holder,
                                const Float4A &point)
{
    if (component->navmesh) {
        Object016c7368 request(holder->position, point);
        request.unknown30 = const_cast<Filter00b36600 **>(component->filter110);
        FUN_00912740(component->navmesh, &request);
        if (request.unknown70) {
            if (!request.found)
                return point;
            const Float4 &from = holder->position;
            return Float4A(from.x + request.hitTime * (point.x - from.x),
                           from.y + request.hitTime * (point.y - from.y),
                           from.z + request.hitTime * (point.z - from.z), from.w);
        }
    }
    return holder->position;
}

/* derived name: the part's point set and the int before it raised */
static inline void setPoint(Component057d4a68 *component, const Float4A &point)
{
    component->part348->unknown68 = 1;
    component->part348->unknown70 = point;
}

/* the part's point at +0x70 set to where the component goes for the record's
 * holder: its own point moved by the vector at +0x70 without one; for the
 * second name "capture" where the holder is in 0.5 (0.2 with the record's
 * byte at +0x208), else in 0.5 unless the way passes the component within
 * 0.5; the holder's own point when that is more than 90 degrees from it */
// NONMATCHING: FUN_00acf3a0: 2017 bytes for 1820, 0.47 of the instructions in order (round 2164E, 1 compile):
// the way's point is copied whole into the request in the base (`vmovaps xmm0, [rbp-0x100]` at 0xacf6b1)
// where this build takes it lane by lane, and the cosine's first clamp stays three branches in the base
// (0xacf60e to 0xacf62a), FUN_002ee610's open question
void FUN_00acf3a0(MarkerEvent00ad3090 *event) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            Member057c9390_38_900 *record = D_57c9390->unknown38->unknown900;
            Object004ba970 *holder = record->unknown50->unknown18;
            if (!holder) {
                const Float4 &from = component->position;
                const Float4 &offset = component->offset70;
                setPoint(component,
                         Float4A(from.x + offset.x, from.y + offset.y, from.z + offset.z, from.w));
            } else if (event->unknown14 == D_582c750) {
                const Float4A ahead = FUN_004ba640(holder, record->unknown208 ? 0.2f : 0.5f, 0.5f);
                if (angleBetween(component, ahead, holder) > 90.0f)
                    setPoint(component, holder->position);
                else
                    setPoint(component, reachable(component, holder, ahead));
            } else {
                const Float4A ahead = FUN_004ba640(holder, 0.5f, 0.5f);
                Float4A nearest;
                if (FUN_002a4840(reinterpret_cast<const Float4A &>(component->position), ahead,
                                 reinterpret_cast<const Float4A &>(holder->position),
                                 &nearest) < 0.5f &&
                    angleBetween(component, ahead, holder) > 90.0f) {
                    setPoint(component, holder->position);
                } else {
                    nearest = reachable(component, holder, ahead);
                    setPoint(component, nearest);
                }
            }
        }
    }
}

/* derived names: the tests of a grab from the component to a point, with
 * both hands or not; the second leaves a vector behind */
bool FUN_004562f0(Component057d4a68 *component, const Float4 &point, bool both);
bool FUN_00455740(Component057d4a68 *component, const Float4 &point, bool both, int unknown,
                  Float4A *out);
Float4A FUN_0043c530(Component057d4a68 *component, int unknown); /* derived name */

/* whether the holder can be grabbed now: it is not escaping, the component's
 * byte at +0x494 is set and the record's at +0x175 and +0x1e6 are clear */
static inline bool canGrab(const Component057d4a68 *component,
                           const Object004ba970 *holder) /* derived name */
{
    return !FUN_004ba970(holder) && component->unknown494 &&
           !D_57c9390->unknown38->unknown900->unknown175 &&
           !D_57c9390->unknown38->unknown900->unknown1e6;
}

/* a component in a capture volume (bit 0) or an up one (bit 1) whose part
 * is of one of their names. With the record's byte at +0x208 set, a grab in
 * a capture volume leaves both volumes; the record's grab is tried from the
 * component to the holder's point and the event at 0x582c770 is handed on
 * with the name for a run, for standing with both hands up or for standing.
 * Else the right hand's and lower arm's joints are updated under the world's
 * read lock, and when the component's point is within 0.2 of the segment
 * between them (at the point's height, kept to theirs, in a capture volume)
 * the event is handed on with "S_attach_hand_boy_MK". The record's byte at
 * +0x41 stops all of it. */
// NONMATCHING: FUN_00ad2030: 1698 bytes for 1856, 0.53 of the instructions in order (round 2164E, 1 compile,
// a mini without the joint lookup's unit, so its two calls stand here); left open: the names' tests are a
// chain of branches in the base (0xad21d5 to 0xad21ff), and FUN_00ad2770's residual (1)
void FUN_00ad2030(MarkerEvent00ad3090 *event) /* derived name */
{
    if (!D_57c9390->unknown38->unknown900->unknown41 && event) {
        Name &name = event->unknown10;
        if (Object01343880 *found = markerComponentOf(name)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            bool other = true;
            bool run = false;
            bool standUp = false;
            bool up = false;
            if (component->captureVolumes & 1) {
                const Name &part = component->part340->unknown24;
                if (part == D_582c780 || part == D_582c784) {
                    run = true;
                    other = false;
                } else if (part == D_582c788) {
                    standUp = true;
                    other = false;
                } else if (part == D_582c78c || part == D_582c790 || part == D_582c794 ||
                           part == D_582c798) {
                    other = false;
                }
            } else if (component->captureVolumes & 2) {
                other = !(component->part340->unknown24 == D_582c79c);
                up = true;
            }
            if (!up && D_57c9390->unknown38->unknown900->unknown208)
                component->captureVolumes &= ~3;
            if (other)
                return;
            if (!up && D_57c9390->unknown38->unknown900->unknown208) {
                component->captureVolumes &= ~3;
                Member057c9390_38_900 *record = D_57c9390->unknown38->unknown900;
                Object004ba970 *holder = record->unknown50->unknown18;
                if (!holder)
                    return;
                const Grab00ad2030 *grab = run ? record->runGrab : record->grab;
                Float4A out;
                const bool can = grab->kind == 1
                                     ? FUN_004562f0(component, holder->position, !run)
                                     : FUN_00455740(component, holder->position, !run, 1, &out);
                if (can && canGrab(component, holder)) {
                    const Name &part = component->part340->unknown24;
                    component->unknown3e0 = !(part == D_57d5190 || part == D_57d5198);
                    Name reaction;
                    if (run)
                        reaction = D_582c7a0;
                    else if (standUp)
                        reaction = D_582c7a4;
                    else
                        reaction = D_582c7a8;
                    FUN_00ad4580(&D_582c770, &name, &reaction);
                }
                return;
            }
            Joint0148a5e0 *hand = jointNamed(component->skeleton, D_582c7ac);
            Joint0148a5e0 *arm = jointNamed(component->skeleton, D_582c7b0);
            if (hand && arm) {
                D_5938c40->world->lockRead();
                FUN_00c59ef0(hand);
                D_5938c40->world->unlockRead();
                D_5938c40->world->lockRead();
                FUN_00c59ef0(arm);
                D_5938c40->world->unlockRead();
                if (Object004ba970 *holder =
                        D_57c9390->unknown38->unknown900->unknown50->unknown18) {
                    const Float4A point = FUN_0043c530(component, 1);
                    Float4A start = hand->unknown120;
                    Float4A end = arm->unknown120;
                    if (component->captureVolumes & 1) {
                        const float low = start.y > end.y ? end.y : start.y;
                        const float high = start.y > end.y ? start.y : end.y;
                        const float y = point.y < low ? low : (point.y > high ? high : point.y);
                        start.y = y;
                        end.y = y;
                    }
                    Float4A nearest;
                    if (FUN_002a4840(point, start, end, &nearest) <= 0.2f &&
                        canGrab(component, holder))
                        FUN_00ad4580(&D_582c770, &name, &D_582c7b4);
                }
            }
        }
    }
}

void FUN_00459230(const Object016b9108 *object); /* derived name */

inline void Component057d4a68::die(int type)
{
    if (deadType == 0) {
        FUN_00459230(node);
        deadType = type;
    }
}

/* the component dies of the type the event's second name gives (1 to 4 for
 * the four "DeadType_Condor_" names); then, with or without a component or
 * an event, the event "Ai2.BattleScript.Soldier.OnDyingStart" is handed on
 * with the event's two names (FUN_00ad4580) */
void FUN_00ad0a80(MarkerEvent00ad3090 *event) /* derived name */
{
    Name &name = event->unknown10;
    if (event) {
        if (Object01343880 *found = markerComponentOf(name)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            if (event->unknown14 == Name("DeadType_Condor_Normal_Attack", false))
                component->die(1);
            if (event->unknown14 == Name("DeadType_Condor_Vertical_Attack", false))
                component->die(2);
            if (event->unknown14 == Name("DeadType_Condor_Hind_Attack", false))
                component->die(3);
            if (event->unknown14 == Name("DeadType_Condor_Narrow_Attack", false))
                component->die(4);
        }
    }
    Name started("Ai2.BattleScript.Soldier.OnDyingStart", false);
    FUN_00ad4580(&started, &name, &event->unknown14);
}

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: Lua's lua_settop: nil pushed up to the frame's base plus
 * the index, which becomes the top; a negative index counts from the top */
static inline void setTopAt(lua_State *state, int index)
{
    HksObject *top = state->top;
    if (index >= 0) {
        HksObject *newTop = state->base + index;
        for (; top < newTop; ++top)
            top->type = 0;
        state->top = newTop;
    } else {
        state->top = top + (index + 1);
    }
}

/* derived name: whether the stack's top value is a function (tags 9 and
 * 10; false for an empty frame) */
static inline bool topIsFunction(lua_State *state)
{
    const HksObject *value = state->top - 1;
    if (!(value >= state->base))
        return false;
    const int type = value->type & 0xf;
    return type == 9 || type == 10;
}

/* derived names: under the script functions' lock, the script's global
 * function "SimpleSoldierEventHandler" called with two nils and the three
 * names' strings (a failed call's message logged, "Lua unknown error" when
 * it reads as no string); the stack's top is put back to where it was. */
void FUN_00ad4580(Name *first, Name *second, Name *third) /* derived name */
{
    D_5938c40->functions->mutex.lock();
    lua_State *state = D_5938c40->functions->state();
    const int top = argumentCount(state);
    const HksObject globals = state->globalTable;
    pushString(state, "SimpleSoldierEventHandler");
    const HksObject handler = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = handler;
    state->top = slot + 1;
    if (topIsFunction(state)) {
        pushNil(state);
        pushNil(state);
        FUN_013aacc0(state, first->string(), first->length());
        FUN_013aacc0(state, second->string(), second->length());
        FUN_013aacc0(state, third->string(), third->length());
        if (FUN_00d95600(state, 5, 0, 0)) {
            HksObject *value = state->top - 1;
            const char *error = value < state->base ? 0 : FUN_00db6b20(state, value, 0);
            pop(state, 1);
            FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
        }
    }
    setTopAt(state, top);
    D_5938c40->functions->mutex.unlock();
}

/* derived name: a soldier's part taken off, the soldier's node, the part's
 * name and the marker's two flags handed over (0x48c380, not written) */
void FUN_0048c380(Member057c9390_38_900 *record, Object016b85e0 *node, const Name &part, u8 first,
                  u8 second); /* derived name */

/* derived names: the "Marker.phy_DetachSoldierParts" handlers' work
 * (FUN_00ad1ec0, FUN_00ad1ed0, FUN_00ad1ee0): for a soldier whose int at
 * +0x480 is 1 to 5 or 10, each of the parts the event's second name lists
 * between commas */
// NONMATCHING: 722 bytes against 720, 144 of 171 instructions in place (round 2776C, a mini without
// FUN_0048c380, which main has not): the part's name is read from its slot again behind that call
// (0xad4a10 tests r13d in the base, kept over it), and the registers and spills follow
void FUN_00ad47b0(MarkerEvent00ad3090 *event, int first, int second) /* derived name */
{
    if (event) {
        if (Object01343880 *found = markerComponent(event)) {
            Component057d4a68 *component = static_cast<Component057d4a68 *>(found);
            switch (component->unknown480) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 10: {
                const NameTableEntry017ac870 &entry = D_17ac870[event->unknown14.index];
                Tokenizer00cbf480 parts(entry.string0, entry.length14);
                while (FUN_00cbf480(&parts, ',')) {
                    const Name part(Name::intern(parts.word));
                    if (Member057c9390_38_900 *record = D_57c9390->unknown38->unknown900)
                        FUN_0048c380(record, component->node, part, first, second);
                }
                break;
            }
            }
        }
    }
}
