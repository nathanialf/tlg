/* The game object main() builds on its stack, the object the pointer at
 * 0x5938c40 holds (game region; derived names). Object00c324b0 is the base:
 * its constructor 0xc32190 (vtable 0x16c80a0) fills members up to the int
 * at +0xf88, so it is 0xf90 bytes; its destructor is 0xc324b0. Object013b3a80
 * derives from it (vtable 0x16b9cb0, config/vtables.derived.base.txt): the
 * modules it opens, the keyboard's and the cursor's state (+0xf90 to
 * +0x17d4) and a clock at +0x17d8, all cleared by its constructor, which
 * also clears the base's int at +0x214 and leaves itself in the global at
 * 0x5938c40 (FUN_001afd70, `mov [rip], r15` at 0x1afe4c). The members below
 * 0xf90 are the base's: the parts the game holds, as its users read them
 * (round 1976S: one class for what five headers declared as five views). */
#ifndef TLG_GAME_OBJECT013B3A80_H
#define TLG_GAME_OBJECT013B3A80_H

#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_debugprinter059386f8.h"
#include "tlg_game_float2.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object00d25a10.h"
#include "tlg_game_object00d317f0.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b7ea0.h"
#include "tlg_game_object016b89c8.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_save05938c40.h"

/* derived names: the object at +0xe8 of the game, as the script's command
 * makers read it: no command is made unless bit 3 at +0x6c is set
 * (tlg_game_command003e4440.h); a counted object, the game's constructor
 * and destructor dropping their reference to it. The name of the game's
 * module is the one at +0x88 when it is set, else the one at +0x8c
 * (0xcff5d1). */
struct State003e4440 : public Object016b9108 { /* derived name */
    u8 unknown24[0x8];
    int unknown2c; /* +0x2c: 1 once the start has made its objects (0x1db026); derived name */
    u8 unknown30[0x10];
    int width;  /* +0x40: the main viewport's (0xc35994); derived name */
    int height; /* +0x44; derived name */
    u8 unknown48[0x24];
    u8 flags6c; /* +0x6c */
    u8 unknown6d[0x1b];
    Name moduleName;        /* +0x88 */
    Name defaultModuleName; /* +0x8c */
    u8 unknown90[0x4];
    /* +0x94: the directory the data of the objects' properties are written
     * to, a file each (FUN_00c727d0, 0xc73a2d) */
    Name dataDirectory; /* derived name */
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

    int keys[256];    /* +0x0: the keys held, as of the last update */
    int pressed[512]; /* +0x400: the keys pressed since the one before, in their order */
    int pressedCount; /* +0xc00 */
    int cursorX;      /* +0xc04; derived name */
    int cursorY;      /* +0xc08; derived name */
    u8 unknownc0c[0xc];
    Axes axes[2];       /* +0xc18 */
    Buttons buttons[2]; /* +0xc58 */
    u8 unknownc78[0x98];
};

class Gui00c67ff0;    /* tlg_game_gui00c67ff0.h */
class Object016b86e0; /* tlg_game_object016b86e0.h */
class PlayGo00d006b0; /* tlg_game_playgo00d006b0.h */

/* derived names: two objects of the game's with nothing in them (operator new
 * of 1 byte, no store: 0xc337e6 and 0xc339f3) */
class Object05938c40_c8 /* derived name */
{
};

class Object05938c40_e0 /* derived name */
{
};

/* derived names: the title's id as text, "<id>_00" (0xc33990 to 0xc339e2) */
struct TitleId05938c40 {
    TitleId05938c40(); /* in line in FUN_00c32940 */

    char text[16];
};

/* derived names: the object at the game's +0x110, as far as FUN_00c32940
 * calls it: two steps of the set-up, each 0 when it fails (0xc35cf1 and
 * 0xc362da); its maker is not traced */
class Object05938c40_110 : public Object016b9108 /* derived name */
{
  public:
    virtual int slot5(); /* derived name; not traced */
    virtual int slot6(); /* derived name; not traced */
};

class Object00c324b0 /* derived name */
{
  public:
    /* the slots' names are derived; where no body is named the class has an
     * empty one (0x16c80a0, the vtable's address point; the four pure ones
     * hold the import __cxa_pure_virtual) */
    explicit Object00c324b0(int mode); /* 0xc32190; derived name */
    virtual ~Object00c324b0();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6(bool value); /* handed whether slot 8's value is 0 (0xcffcc0) */
    virtual void slot7();
    virtual void slot8(int value);
    virtual void slot9();
    virtual int slot10();                       /* 0 */
    virtual void slot11(int key, int down) = 0; /* a key pressed or let go (0xcffbe0) */
    virtual void slot12();
    virtual void slot13();
    virtual void *slot14(u32 size);   /* memory from malloc, by 32 bytes (0x13a6a20) */
    virtual void slot15(void *block); /* given back (0x13a6a40) */
    virtual void slot16() = 0;
    /* FUN_00c32940: the game's parts made one after another, then each set
     * up; 0 at the first failure */
    virtual int slot17();
    virtual void slot18(); /* FUN_00c36a80; not traced */
    virtual void slot19() = 0;
    virtual int slot20();  /* 0 */
    virtual int slot21();  /* FUN_00c3e720; 0 fails the set-up (0xc367d1); not traced */
    virtual void slot22(); /* FUN_00c4cc70; not traced */
    virtual void slot23(); /* FUN_00c51ba0 */
    virtual void slot24() = 0;
    /* slot 25 (0x16c8168), FUN_00c51940: handed the time now and the time
     * since the last frame, each scaled by a rate (0xcfeea5,
     * Object013b3a80's slot 24) */
    virtual void slot25(float now, float elapsed); /* derived name */

    /* +0x8: a locked array whose elements need no destructor (the base's
     * destructor gives its block back last, 0xc328b2); not traced */
    Array01343a80<void *> array8;
    u8 unknown20[0x8];
    FileSystem05938c40 *fileSystem; /* +0x28 */
    Object016b7ea0 *game;           /* +0x30: what the game's module makes; derived name */
    Member05938c40_38
        *unknown38; /* +0x38: its +0x30 is set at +0x40 of an object by FUN_00c68570 */
    /* +0x40: the script functions' registry, which also holds the scripts'
     * requests (0xe6fd61) */
    Object016b89c8 *functions;
    Holder0139d9f0 *unknown48; /* +0x48: what the module "render_dev" makes */
    /* +0x50: the task manager (FUN_00cffee0, 0xc33572) */
    Object016c8208 *tasks; /* derived name */
    /* +0x58: the views, one picked by +0x88 while bit 0 of the owner's
     * flags is set (Object016a7650::currentView, FUN_01336680): two, made
     * by FUN_00c32940 (0xc35f8a), as the two printers and the two objects
     * of 0x1a8 bytes after them (0xc32cc1 to 0xc32ebc) */
    Object00d25a10 *views[2];
    Object059386f8 *printers[2]; /* +0x68 */
    Gui00c67ff0 *guis[2];        /* +0x78 */
    u32 current;                 /* +0x88 */
    int unknown8c;               /* +0x8c, +0x90: 0 from the constructor; not traced */
    int unknown90;
    u8 unknown94[0x4];
    Object016b86e0 *pads[2]; /* +0x98 */
    /* +0xa8: made by FUN_00c32940 (operator new of 0x1c160 bytes at
     * 0xc33167, FUN_00d317f0 at 0xc3317c, stored at 0xc33186) */
    Object00d317f0 *unknowna8;
    CommandQueue05938c40 *queue; /* +0xb0: what the module "havok" makes */
    Object016b7c28 *unknownb8;   /* +0xb8: tlg_game_object016b7c28.h */
    /* +0xc0: the holder the RagdollExt objects are added to by their
     * constructor (FUN_00d1da80) and taken out of by their destructor
     * (FUN_00d1dc40), null when there is none (`test rdi, rdi` at 0xd15790
     * and 0xd15801) */
    Object00d1da30 *holderc0;
    Object05938c40_c8 *unknownc8; /* +0xc8 */
    /* +0xd0: the links between objects by name, the messages' dispatcher
     * (FUN_00c644d0's first argument at 0xcfedb7) */
    Dispatcher00c644d0 *links;
    /* +0xd8: the open script modules, from which FUN_00c1a0c0 takes a
     * behaviour's module (FUN_00cb58b0; tlg_game_module00cb57e0.h) */
    Pool00cb5ce0 *modules;
    Object05938c40_e0 *unknowne0;               /* +0xe0 */
    AtomicRef0045c470<State003e4440> unknowne8; /* +0xe8 */
    /* +0xf0: the emitters, each added by its constructor (FUN_00e871f0,
     * 0xe873a9: `mov r15, [rax+0xf0]`) */
    Emitters05938c40 *emitters; /* derived name */
    Table00ca41c0 *objects;     /* +0xf8: the counted objects by name (derived name) */
    /* +0x100: the sound manager, with the lists of four classes of objects,
     * each object added by its constructor (tlg_game_object013b9d70.h) */
    Object016ba8e0 *sound;                            /* derived name */
    AtomicRef0045c470<World05938c40> world;           /* +0x108 */
    AtomicRef0045c470<Object05938c40_110> unknown110; /* +0x110 */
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
    int paused;     /* derived name */
    int unknown1c4; /* +0x1c4: 0 from the constructor; not traced */
    int unknown1c8; /* +0x1c8: 0 from the constructor; not traced */
    int unknown1cc; /* +0x1cc: set by the set-up (0xc367eb), which sets +0x200 for it at its end */
    int unknown1d0[2]; /* +0x1d0: 0 from the constructor; not traced */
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
    Save05938c40 *unknownf50;    /* +0xf50 */
    PlayGo00d006b0 *chunks;      /* +0xf58: made by FUN_00cfeed0 */
    TitleId05938c40 *unknownf60; /* +0xf60 */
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
    /* the slots this class has bodies of its own for (0x16b9cc0) */
    virtual void slot5();                   /* FUN_00cffc50: the cursor put in the middle */
    virtual void slot6(bool value);         /* FUN_00cffcb0: empty */
    virtual void slot7();                   /* FUN_00cffca0: empty */
    virtual void slot8(int value);          /* FUN_00cffcc0 */
    virtual void slot9();                   /* FUN_00cffd00: the keyboard's state cleared */
    virtual int slot10();                   /* FUN_00cff170: 1 */
    virtual void slot11(int key, int down); /* FUN_00cffbe0 */
    virtual void slot13();                  /* FUN_00cff700: the splash screen hidden */
    virtual void slot16();                  /* FUN_00cff9f0: the update */
    virtual int slot17();                   /* FUN_00cff180: the set-up */
    virtual void slot18();                  /* FUN_00cff710: the program started again */
    virtual void slot19();                  /* FUN_00cff810: the modules closed */
    virtual int slot20();                   /* FUN_00cfeed0: the start (leaf_00cfeed0.cpp) */
    /* FUN_00cfebd0 (leaf_00cfebd0.cpp): a frame's clock and the system
     * screen's messages */
    virtual void slot24();

    /* derived names: the keyboard's state, cleared whole by slot 9 (0x810
     * bytes, 0xcffd00) and filled by slot 11 (0xcffbe0): the keys pressed in
     * a ring, how long each key has been held, the counts of keys read and
     * written, and whether the keys are mapped */
    struct Keys013b3a80 {
        int ring[256]; /* +0x0 */
        int held[256]; /* +0x400 */
        int read;      /* +0x800 */
        int write;     /* +0x804 */
        int unknown808;
        int mapped; /* +0x80c */
    };

    ModuleHandle00cb57e0 *renderModule;  /* +0xf90: "render_dev"; derived name */
    ModuleHandle00cb57e0 *soundModule;   /* +0xf98: "sndx"; derived name */
    ModuleHandle00cb57e0 *physicsModule; /* +0xfa0: "havok"; derived name */
    ModuleHandle00cb57e0 *gameModule;    /* +0xfa8: the game's; derived name */
    Keys013b3a80 keys;                   /* +0xfb0; derived name */
    /* +0x17c0: the cursor, put in the middle of the screen by slot 5, its
     * other two words cleared (0xcffc50) and cleared again by slot 9 */
    int cursor[4]; /* derived name */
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

static_assert(offsetof(State003e4440, moduleName) == 0x88, "State003e4440::moduleName");
static_assert(offsetof(Object013b3a80, keys) == 0xfb0 &&
                  offsetof(Object013b3a80, cursor) == 0x17c0 &&
                  offsetof(Object013b3a80, clock) == 0x17d8 && sizeof(Object013b3a80) == 0x1800,
              "Object013b3a80");

/* the members cleared in their order: +0xf90 to +0x17d4 become one call of memset, whose address is
 * formed ahead of the clock's zero (0x1afe14, 0x1afe1b; the clock a store of its own, 0x1afe37) */
inline Object013b3a80::Object013b3a80() : Object00c324b0(0)
{
    value214 = 0;
    renderModule = 0;
    soundModule = 0;
    physicsModule = 0;
    gameModule = 0;
    memset(&keys, 0, sizeof(keys));
    memset(cursor, 0, sizeof(cursor));
    systemScreen = 0;
    memset(&clock, 0, sizeof(clock));
    D_5938c40 = this;
}

#endif
