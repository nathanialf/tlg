/* src/include/tlg_game_object016aeff0.h: the class whose vtable is at
 * 0x16aeff0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEFF0_H
#define TLG_GAME_OBJECT016AEFF0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_environment00b9ccb0.h"

class Object016bdb18; /* tlg_game_object016bdb18.h */

/* derived names: the class whose vtable is at 0x16aeff0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00848f80 and
 * its destructor FUN_00849620), derived from Object016c81c0 (the destructor
 * ends in that class's, `jmp 0xd687e0`). 0x110 bytes (`mov edi, 0x110`
 * before operator new in the creator). Its fields are traced where the
 * destructor tears them down. The destructor is the class's key function
 * (leaf_00849620.cpp), so that unit emits the vtable and the destructors. */
class Object016aeff0 : public Object016c81c0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00848f80 after the base's 0xd68470 (with
     * 0xffffffff, 0 and 0): the array empty (its lock word stored after its
     * heap index, 0x8490e0), the references and the two pointers empty, 30
     * at +0xf0, then DisableInterpolate 0 and AutoExposure 1 */
    Object016aeff0(const Name &name)
        : Object016c81c0(name, 0xffffffff, 0, 0), linkede0(0), unknowne8(0), unknownf0(30.0f),
          DisableInterpolate(0), AutoExposure(1)
    {
    }

    virtual ~Object016aeff0();
    virtual void slot5(); /* derived name; FUN_0084a0a0, not traced */
    /* FUN_0084cda0: with both arguments zero, AutoExposure set to 1 and
     * 0.0f stored at 0x581d040 (func_008503c0.cpp's vector, then not const);
     * 1 always. Not written: the store stays only while slot 5 reads that
     * vector (0x84b12d to 0x84b1a6), else GlobalOpt drops it */
    virtual int slot6(int first, int second); /* derived name */

    /* FUN_00849e00: the node offered for the reference at +0xd8, called for
     * each element of the array at +0x98 by FUN_0084a0a0 (0x84acb2); see
     * leaf_00849e00.cpp */
    int
    offer(Object016b85e0 *
              node); /* derived name: 1 when the node was taken (`test eax, eax` after each call) */

    /* called first by the destructor with the object (0x849637); see
     * leaf_00849a60.cpp */
    void FUN_00849a60(); /* derived name */

    /* every setting of the environment copied into the block of the object
     * at +0xd0, in the block's order, the settings read once and the object
     * read again for each (FUN_00849160 from 0x849497, and three times in
     * FUN_0084a0a0 from 0x84a3d6) */
    void copySettings(const Environment00b9ccb0 *environment) /* derived name */
    {
        const Settings00b9ccb0 *settings = environment->settings;
        heldd0.get()->parameters->unknown24 = settings->unknown50;
        heldd0.get()->parameters->unknown28 = settings->unknown54;
        heldd0.get()->parameters->unknown30 = settings->unknown90;
        heldd0.get()->parameters->unknown40 = settings->unknownf4;
        heldd0.get()->parameters->unknown44 = settings->unknownf8;
        heldd0.get()->parameters->unknown48 = settings->unknown268;
        heldd0.get()->parameters->unknown50 = settings->unknown1a0;
        heldd0.get()->parameters->unknown60 = settings->unknown1e0;
        heldd0.get()->parameters->unknown70 = settings->unknown150;
        heldd0.get()->parameters->unknown80 = settings->unknown160;
        heldd0.get()->parameters->unknown90 = settings->unknown170;
        heldd0.get()->parameters->unknown98 = settings->unknown178;
        heldd0.get()->parameters->unknowna0 = settings->unknown180;
        heldd0.get()->parameters->unknowna8 = settings->unknown188;
        heldd0.get()->parameters->unknownac = settings->unknown18c;
        heldd0.get()->parameters->unknownb0 = settings->unknown190;
    }

    /* derived name: FUN_0084c470; see leaf_0084c470.cpp */
    void blendParameters(Parameters00849160 *out, const Parameters00849160 *from,
                         const Parameters00849160 *to, const float &rate);

    Array01343a80<Ref00503fb0<Object016b9108>> refs98; /* +0x98 */
    Ref00503fb0<Environment00b9ccb0> heldb0;           /* +0xb0: an environment (FUN_00849160) */
    Ref00503fb0<Object016b9108> heldb8;                /* +0xb8 */
    Ref00503fb0<Environment00b9ccb0> heldc0;           /* +0xc0: an environment (FUN_00849160) */
    Ref00503fb0<Holder00849160> heldc8;                /* +0xc8 */
    Ref00503fb0<Holder00849160> heldd0;                /* +0xd0 */
    Ref00503fb0<Object016b85e0> heldd8;                /* +0xd8: a scene node (FUN_00849e00) */
    Object016bdb18 *linkede0; /* +0xe0: its links taken out, then cleared, by FUN_00849a60 */
    void *unknowne8;          /* +0xe8: cleared by FUN_00849a60; not traced */
    float unknownf0;          /* +0xf0: 30 from the creator; not traced */
    u8 unknownf4[0x4];
    Ref00503fb0<Object016b9108> heldf8;  /* +0xf8 */
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    /* the registered fields of EnvironmentManager (type record 0x581d028,
     * 0x110 bytes, FUN_0084cdc0), both kind 0 */
    int DisableInterpolate; /* +0x108 */
    int AutoExposure;       /* +0x10c */
};

/* derived name: the type of Object016aeff0, registered "EnvironmentManager"
 * (regs.txt: 0x110 bytes, parent "Task", FUN_0084cdc0 0x84d4d5) */
extern Type00503fb0 *D_581d028;

#endif
