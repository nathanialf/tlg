/* The game object main() builds on its stack, the object the pointer at
 * 0x5938c40 holds (game region; derived names). Object00c324b0 is the base:
 * its constructor 0xc32190 (vtable 0x16c80a0) fills members up to the int
 * at +0xf88, so it is 0xf90 bytes; its destructor is 0xc324b0. Object013b3a80
 * derives from it (vtable 0x16b9cb0, config/vtables.derived.base.txt): a
 * 0x844-byte block at +0xf90 and four pointers at +0x17d8, all cleared by
 * its constructor, which also clears the base's int at +0x214 and leaves
 * itself in the global at 0x5938c40 (FUN_001afd70, `mov [rip], r15` at
 * 0x1afe4c). The members below 0xf90 are the base's: the parts the game
 * holds, as its users read them (round 1976S: one class for what five
 * headers declared as five views). */
#ifndef TLG_GAME_OBJECT013B3A80_H
#define TLG_GAME_OBJECT013B3A80_H

#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_float2.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object00d317f0.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b89c8.h"

/* derived names: the object at +0xe8 of the game, as the script's command
 * makers read it: no command is made unless bit 3 at +0x6c is set
 * (tlg_game_command003e4440.h); a counted object, the game's constructor
 * and destructor dropping their reference to it */
struct State003e4440 : public Object016b9108 { /* derived name */
    u8 unknown24[0x48];
    u8 flags6c; /* +0x6c */
};

/* the input's state as the script's table "Input" hands it on (FUN_00c885e0:
 * the table's and the fields' names are its strings): the keys by their
 * codes ("shift" 0x86, "ctrl" 0x85, "alt" 0x84), the cursor, and two pads'
 * axes ("LX", "LY", "LMag", "RX", ...) and buttons ("hold", "down", "rept",
 * "up"). An axis pair is a Float2, whose constructor leaves it as it is: the
 * game's constructor clears the whole after it (0xc322d4, the address formed
 * before the reference at +0xe8 is let go). 0xd10 bytes. */
struct Input {
    struct Axes { /* derived name */
        Float2 L; /* +0x0: LX, LY */
        float LMag;
        Float2 R; /* +0xc: RX, RY */
        float RMag;
        float LTMag;
        float RTMag;
    };

    struct Buttons { /* derived name */
        u32 hold;
        u32 down;
        u32 rept;
        u32 up;
    };

    int keys[3][256]; /* +0x0: the first row the keys held; the others not traced */
    int unknownc00;   /* +0xc00: not traced */
    int cursorX;      /* +0xc04; derived name */
    int cursorY;      /* +0xc08; derived name */
    u8 unknownc0c[0xc];
    Axes axes[2];       /* +0xc18 */
    Buttons buttons[2]; /* +0xc58 */
    u8 unknownc78[0x98];
};

class Object00c324b0 /* derived name */
{
  public:
    explicit Object00c324b0(int mode); /* 0xc32190; derived name */
    virtual ~Object00c324b0();
    /* slot 25 of 0x16c80a0 (0x16c8168; slot 24 is the pure-virtual import),
     * FUN_00c51940: handed the time now and the time since the last frame,
     * each scaled by a rate (0xcfeea5, Object013b3a80's slot 24) */
    virtual void slot25(float now, float elapsed); /* derived name */

    /* +0x8: a locked array whose elements need no destructor (the base's
     * destructor gives its block back last, 0xc328b2); not traced */
    Array01343a80<void *> array8;
    u8 unknown20[0x8];
    FileSystem05938c40 *fileSystem; /* +0x28 */
    void *unknown30;                /* +0x30: null from the constructor; not traced */
    Member05938c40_38
        *unknown38; /* +0x38: its +0x30 is set at +0x40 of an object by FUN_00c68570 */
    /* +0x40: the script functions' registry, which also holds the scripts'
     * requests (0xe6fd61) */
    Object016b89c8 *functions;
    Holder0139d9f0 *unknown48; /* +0x48 */
    void *unknown50;           /* +0x50: null from the constructor; not traced */
    /* +0x58: the views, one picked by +0x88 while bit 0 of the owner's
     * flags is set (Object016a7650::currentView, FUN_01336680; how many not
     * traced) */
    View01336680 *views[6];
    u32 current;   /* +0x88 */
    int unknown8c; /* +0x8c, +0x90: 0 from the constructor; not traced */
    int unknown90;
    u8 unknown94[0x14];
    /* +0xa8: made by FUN_00c32940 (operator new of 0x1c160 bytes at
     * 0xc33167, FUN_00d317f0 at 0xc3317c, stored at 0xc33186) */
    Object00d317f0 *unknowna8;
    CommandQueue05938c40 *queue; /* +0xb0 */
    Object016b7c28 *unknownb8;   /* +0xb8: tlg_game_object016b7c28.h */
    /* +0xc0: the holder the RagdollExt objects are added to by their
     * constructor (FUN_00d1da80) and taken out of by their destructor
     * (FUN_00d1dc40), null when there is none (`test rdi, rdi` at 0xd15790
     * and 0xd15801) */
    Object00d1da80 *holderc0;
    void *unknownc8; /* +0xc8: null from the constructor; not traced */
    /* +0xd0: the links between objects by name, the messages' dispatcher
     * (FUN_00c644d0's first argument at 0xcfedb7) */
    Dispatcher00c644d0 *links;
    /* +0xd8: the open script modules, from which FUN_00c1a0c0 takes a
     * behaviour's module (FUN_00cb58b0; tlg_game_module00cb57e0.h) */
    Pool00cb5ce0 *modules;
    u8 unknowne0[0x8];
    AtomicRef0045c470<State003e4440> unknowne8; /* +0xe8 */
    /* +0xf0: the emitters, each added by its constructor (FUN_00e871f0,
     * 0xe873a9: `mov r15, [rax+0xf0]`) */
    Emitters05938c40 *emitters; /* derived name */
    Table00ca41c0 *objects;     /* +0xf8: the counted objects by name (derived name) */
    /* +0x100: the lists of four classes of objects, each object added by
     * its constructor (tlg_game_list00d62e30.h) */
    List00d62e30 *unknown100;
    AtomicRef0045c470<World05938c40> world;       /* +0x108 */
    AtomicRef0045c470<Object016b9108> unknown110; /* +0x110: not traced */
    /* +0x118: the last eight objects FUN_00c36880 made (the destructor drops
     * them from the last, 0xc326a0) and the place of the next one, raised
     * without a bound (`lea ecx, [rax+1]` at 0xc36999) */
    AtomicRef0045c470<Object016b9108> viewports[8]; /* derived name */
    u32 viewportCount;                              /* derived name */
    /* +0x15c and +0x160: a number and a name the unique names of objects
     * are made with (FUN_00cbabf0: "%d%s%d%p" of a number, the name's
     * string, the number and the object) */
    int unknown15c;
    Name unknown160;
    Name unknown164; /* +0x164, +0x168, +0x16c: names, not traced */
    Name unknown168;
    Name unknown16c;
    Array01343a80<Name> names170; /* +0x170: not traced */
    /* +0x188: the longest step of a frame, in seconds: the debug command
     * "minfps <n>" stores 1 / n here (FUN_00203850) */
    float longestStep; /* derived name */
    float
        unknown18c; /* +0x18c: a time, by its use (FUN_00822740 takes the sine of five times it) */
    float unknown190; /* +0x190: a float (0xebddc0), not set by the constructor; not traced */
    /* +0x194: a frame's time, the "edt" key of the script's table "Engine"
     * (leaf_00c88150.cpp); timers add it (FUN_00b0ffe0), the script's
     * "Tick" (FUN_013a64a0) and its mission events (FUN_008ee400) take it
     * after the value at +0x19c */
    float edt;
    float unknown198; /* +0x198: a float (0xa5fcab); not traced */
    float
        unknown19c; /* +0x19c: a float (FUN_00a2a410 adds it, `vaddss xmm0, xmm0, [rdx+0x19c]`); FUN_007a9800 copies it whole into its two commands of kind 6, a load only stored that InstCombine makes an integer one */
    float unknown1a0; /* +0x1a0, +0x1a4: 0 from the constructor; not traced */
    float unknown1a4;
    int unknown1a8; /* +0x1a8: handed to every child of a runner (tlg_game_node0086b4d0.h) */
    u8 unknown1ac[0x4];
    float unknown1b0; /* +0x1b0, +0x1b4: 1 from the constructor; not traced */
    float unknown1b4;
    float unknown1b8; /* +0x1b8: 1, or a value of the script's (0x1b083d, 0x1b0862) */
    int unknown1bc;   /* +0x1bc: tested against 0 (0x1b1047) */
    /* +0x1c0: 1 while the game is paused by the debug command "pause", 0
     * again from "resume" (FUN_00203850) */
    int paused;        /* derived name */
    int unknown1c4;    /* +0x1c4: 0 from the constructor; not traced */
    int unknown1c8[4]; /* +0x1c8: 0 from the constructor; not traced */
    int width;         /* +0x1d8: 800 (0x210532); derived name */
    int height;        /* +0x1dc: 600 (0x21055b); derived name */
    int unknown1e0;    /* +0x1e0 to +0x1e8: 0, 1 and 0; not traced */
    int unknown1e4;
    int unknown1e8;
    u8 unknown1ec[0x4];
    int unknown1f0; /* +0x1f0: tested against 0 (0xd4df6e) */
    int unknown1f4; /* +0x1f4: no script command is made while it is zero */
    int unknown1f8; /* +0x1f8 to +0x20c: flags tested against 0 (0xc70980, */
    int unknown1fc; /* 0x13a304c, 0x205d3c, 0x882021, 0x1dcf70) */
    int unknown200;
    int unknown204;
    int unknown208;
    int unknown20c;
    int unknown210; /* +0x210: tested against 0 (0xb8a51e) */
    int value214;   /* +0x214, derived name */
    u8 unknown218[0x8];
    Input input;                /* +0x220 */
    Commands05938c40 *commands; /* +0xf30: the game's commands by name (FUN_00c52070) */
    int unknownf38;             /* +0xf38: 1, nothing is loaded (FUN_00d457d0) */
    int unknownf3c;             /* +0xf3c: 0 from the constructor; not traced */
    void *unknownf40;           /* +0xf40: null from the constructor; not traced */
    u8 unknownf48[0x8];
    void *unknownf50;       /* +0xf50: null from the constructor; not traced */
    Chunks05938c40 *chunks; /* +0xf58 */
    void *unknownf60;       /* +0xf60: null from the constructor; not traced */
    /* +0xf68: the trophies, handed with a trophy's name to FUN_00cb5f90
     * (leaf_001b3410.cpp, leaf_00ad11a0.cpp: `mov rdi, [rax+0xf68]`) */
    Trophies00cb5f90 *trophies;
    Object05938c40_f70 *unknownf70; /* +0xf70 */
    /* +0xf78: the rigid-body snoopers: an RBSnoopExt adds itself to them
     * from its constructor (FUN_00cf1d70, 0xceffbd); the script's
     * RBSnooper_AllSuspend reads them (leaf_00cf2ab0.cpp) */
    Object016b9a08 *snoopers; /* derived name */
    int unknownf80;           /* +0xf80: set to 1 by FUN_00afcf70 */
    int unknownf84;           /* +0xf84: 0 from the constructor; not traced */
    int unknownf88; /* +0xf88: while it is not 0, FUN_00ca1e90 leaves the first heaps their numbers (0xca2025) */
    u8 unknownf8c[0x4];
};

static_assert(offsetof(State003e4440, flags6c) == 0x6c, "State003e4440");
static_assert(offsetof(Input, cursorX) == 0xc04 && offsetof(Input, axes) == 0xc18 &&
                  offsetof(Input, buttons) == 0xc58 && sizeof(Input) == 0xd10,
              "Input");
static_assert(
    offsetof(Object00c324b0, views) == 0x58 && offsetof(Object00c324b0, current) == 0x88 &&
        offsetof(Object00c324b0, unknowna8) == 0xa8 && offsetof(Object00c324b0, links) == 0xd0 &&
        offsetof(Object00c324b0, modules) == 0xd8 && offsetof(Object00c324b0, objects) == 0xf8 &&
        offsetof(Object00c324b0, unknown1a8) == 0x1a8 && offsetof(Object00c324b0, world) == 0x108 &&
        offsetof(Object00c324b0, names170) == 0x170 && offsetof(Object00c324b0, width) == 0x1d8 &&
        offsetof(Object00c324b0, unknown210) == 0x210 &&
        offsetof(Object00c324b0, chunks) == 0xf58 &&
        offsetof(Object00c324b0, unknown1f4) == 0x1f4 &&
        offsetof(Object00c324b0, value214) == 0x214,
    "Object00c324b0::modules");
static_assert(offsetof(Object00c324b0, unknownf38) == 0xf38 &&
                  offsetof(Object00c324b0, trophies) == 0xf68 &&
                  offsetof(Object00c324b0, unknownf70) == 0xf70 && sizeof(Object00c324b0) == 0xf90,
              "Object00c324b0::trophies");

class Object013b3a80 : public Object00c324b0 /* derived name */
{
  public:
    Object013b3a80();
    virtual ~Object013b3a80();
    /* slot 24 (0x16b9d80), FUN_00cfebd0 (leaf_00cfebd0.cpp): a frame's
     * clock and the system screen's messages */
    virtual void slot24(); /* derived name */

    unsigned char blockf90[0x840]; /* +0xf90, derived name */
    /* +0x17d0: whether the system's screen was over the game or the game
     * in the background at the last frame (FUN_00cfebd0) */
    int systemScreen; /* derived name */

    /* derived names: the clock FUN_00cfebd0 keeps: the time stamp counter
     * now and at the last frame, the difference, and a rate the two are
     * scaled by */
    struct Clock013b3a80 {
        u64 now;     /* +0x0 */
        u64 last;    /* +0x8 */
        u64 elapsed; /* +0x10 */
        float rate;  /* +0x18 */
    };

    Clock013b3a80 clock; /* +0x17d8, derived name */
    unsigned char
        tail17f8[8]; /* +0x17f8, not set by the constructor (main's frame holds 0x1800 bytes) */
};

/* the game object, set by its constructor (0x5938c40) */
extern Object013b3a80 *D_5938c40;

inline Object013b3a80::Object013b3a80() : Object00c324b0(0)
{
    value214 = 0;
    memset(&clock, 0, sizeof(clock));
    memset(blockf90, 0, sizeof(blockf90));
    systemScreen = 0;
    D_5938c40 = this;
}

#endif
