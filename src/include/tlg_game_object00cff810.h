/* src/include/tlg_game_object00cff810.h: the game object as its own
 * functions from 0xcff180 to 0xcff9f0 use it (game region;
 * docs/TARGETS.md): the object main() builds on its stack
 * (tlg_game_object013b3a80.h has its size and its constructor; the other
 * units' views of the object at 0x5938c40 are theirs, not merged). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT00CFF810_H
#define TLG_GAME_OBJECT00CFF810_H

#include "tlg_types.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object013b9d70.h"

/* derived name: what the object's pointer at +0x50 holds: slot 11 ends
 * the object's update (0xcff9f0) */
class Object00cff9f0_50 /* derived name */
{
  public:
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name */
};

/* derived names: the game's own half, the object "CreateGame" of the
 * game's module returns (FUN_00cff180); when no module has the name the
 * object is one of this class itself, 8 bytes (0xcff656; its vtable's
 * address point 0x16b7ea0: the shared empty function and FUN_00021a00 as
 * the two destructors, then FUN_00c18d40 to FUN_00c18d80) */
class Object016b7ea0 /* derived name */
{
  public:
    virtual ~Object016b7ea0();
    virtual int FUN_00c18d40();  /* derived name */
    virtual int FUN_00c18d50();  /* derived name */
    virtual void FUN_00c18d60(); /* derived name; not traced */
    virtual void FUN_00c18d70(); /* derived name; not traced */
    virtual void FUN_00c18d80(); /* derived name; not traced */
};

struct Renderer00cff180; /* derived name: what "CreateRenderer" returns; not traced */
struct Physics00cff180;  /* derived name: what "CreatePhysics" returns; not traced */

/* derived names: the record the object holds at +0xe8 (the other units'
 * Screen05938c40 and Record05938c40_e8 are views of it): the game module's
 * name at +0x88 when it is set, else the one at +0x8c (0xcff5d1) */
struct Settings00cff180 { /* derived name */
    u8 unknown0[0x88];
    Name moduleName;        /* +0x88 */
    Name defaultModuleName; /* +0x8c */
};

/* derived names: the object whose four open modules FUN_00cff810 closes
 * and whose update FUN_00cff9f0 is: a 1 KiB state copied each update from
 * +0x13b0 to +0x220, the values queued in the 256-entry ring at +0xfb0
 * (read and write counts at +0x17b0 and +0x17b4) taken into the array at
 * +0x620 (their count at +0xe20). The virtual functions are those of the
 * vtable at 0x16b9cb0 (address point 0x16b9cc0) that this header's
 * functions call. */
class Object00cff810 /* derived name */
{
  public:
    virtual ~Object00cff810();
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; called by FUN_00cff180 */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */
    virtual void slot16(); /* derived name; not traced */
    /* slot 17: the memory, the four modules and their objects, the user,
     * pad and save libraries, then the set-up (FUN_00c32940): 1 when all of
     * it is there, else 0 */
    virtual int FUN_00cff180();
    virtual void slot18(); /* derived name; not traced */
    virtual void slot19(); /* derived name; not traced */
    virtual void slot20(); /* derived name; not traced */
    virtual void slot21(); /* derived name; not traced */
    virtual void slot22(); /* derived name; not traced */
    virtual void slot23(); /* derived name; not traced */
    virtual void slot24(); /* derived name; called by FUN_00cff180 */

    u8 unknown8[0x30 - 0x8];
    Object016b7ea0 *game; /* +0x30 */
    u8 unknown38[0x48 - 0x38];
    Renderer00cff180 *renderer;   /* +0x48 */
    Object00cff9f0_50 *unknown50; /* +0x50 */
    u8 unknown58[0xb0 - 0x58];
    Physics00cff180 *physics; /* +0xb0 */
    u8 unknownB8[0xd8 - 0xb8];
    Pool00cb5ce0 *modules; /* +0xd8 */
    u8 unknownE0[0xe8 - 0xe0];
    Settings00cff180 *settings; /* +0xe8 */
    u8 unknownF0[0x100 - 0xf0];
    Object016ba8e0 *sound; /* +0x100: "CreateSoundManager"'s, else a plain one */
    u8 unknown108[0x1c0 - 0x108];
    int unknown1c0; /* +0x1c0: cleared each update when +0x1f8 is set */
    u8 unknown1c4[0x1f8 - 0x1c4];
    int unknown1f8; /* +0x1f8 */
    u8 unknown1fc[0x220 - 0x1fc];
    u8 previous[0x400]; /* +0x220 */
    int values[0x200];  /* +0x620 */
    int valueCount;     /* +0xe20 */
    u8 unknownE24[0xf90 - 0xe24];
    ModuleHandle00cb57e0 *moduleF90; /* +0xf90: "render_dev" */
    ModuleHandle00cb57e0 *moduleF98; /* +0xf98: "sndx" */
    ModuleHandle00cb57e0 *moduleFA0; /* +0xfa0: "havok" */
    ModuleHandle00cb57e0 *moduleFA8; /* +0xfa8: the game's */
    int ring[0x100];                 /* +0xfb0 */
    u8 current[0x400];               /* +0x13b0 */
    int ringRead;                    /* +0x17b0 */
    int ringWrite;                   /* +0x17b4 */
};

/* derived name: the giant set-up function (func_00c32940.cpp), not zero
 * when it is done (0xcff6dd) */
int FUN_00c32940(Object00cff810 *object);

#endif
