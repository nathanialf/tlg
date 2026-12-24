/* src/include/tlg_game_object016a7650.h: the class whose vtable is at
 * 0x16a7650, the game's record the pointer at 0x57c9390 holds (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7650_H
#define TLG_GAME_OBJECT016A7650_H

#include "tlg_game_object016a7758.h"
#include "tlg_types.h"
#include "tlg_game_clamp.h"
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object00a073a0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b1bc8.h"
#include "tlg_game_object016b1bf0.h"
#include "tlg_game_object016a78c8.h"
#include "tlg_game_object016abe10.h"
#include "tlg_game_object016ac780.h"
#include "tlg_game_object016adf38.h"
#include "tlg_game_object016ae5d0.h"
#include "tlg_game_object016ae890.h"
#include "tlg_game_object016aeb28.h"
#include "tlg_game_object016b0f48.h"
#include "tlg_game_object016c7040.h"
#include "tlg_game_smallanimalnavipointmanager.h"
#include "tlg_game_tracking00830610.h"
#include "tlg_game_view01336680.h"

/* derived names: the class whose vtable is at 0x16a7650
 * (config/vtables.derived.base.txt, stored by its creator FUN_00203010,
 * which allocates 0x1a0 bytes, clears them and keeps the object at
 * 0x57c9390, and by its destructor FUN_001bbc30, which clears that pointer
 * first). Not a counted object (slot 2 is FUN_001bd010, not a release).
 * The destructor releases the 39 counted references from +0x8 to +0x138,
 * last first. The other files read the same object through partial views
 * (Game057c9390, Record057c9390), not yet merged into this class; the
 * view tlg_game_object016aed28.h had (World057c9390: +0x38 and +0x60) is
 * merged (round 1972S). The destructor is the class's key function
 * (leaf_001bbc30.cpp), so that unit emits the vtable and the destructors. */
class Object016a7650 /* derived name */
{
  public:
    /* the references empty, the four speeds 0, 0, 1 and 1, the word at
     * +0x150 -1 and the rest 0 (FUN_00203010) */
    Object016a7650()
        : unknown150(-1), unknown154(0), unknown158(0), unknown15c(0), unknown160(0), unknown164(0),
          unknown168(0), unknown16c(0), unknown170(0), unknown174(0), unknown178(0), unknown17c(0),
          unknown180(0.0f), unknown184(0), unknown188(0), unknown18c(0), unknown190(0),
          unknown194(0), unknown198(0), unknown19c(0)
    {
        speeds[0] = 0.0f;
        speeds[1] = 0.0f;
        speeds[2] = 1.0f;
        speeds[3] = 1.0f;
    }

    virtual ~Object016a7650();

    /* slot 2 (0x16a7670): the game's start, once, before its loop; it
     * answers 1 (func_001bd010.cpp) */
    virtual int FUN_001bd010(); /* derived name */

    /* slot 3 (0x16a7678): not written; that it takes and answers nothing is
     * inferred, and slots behind it were not read */
    virtual void FUN_001db8b0(); /* derived name */

    /* the object at +0x78, null when there is none */
    Member057c9390_78 *sounds() const /* derived name */
    {
        return held78.get();
    }

    /* the graphs' manager, at +0x68 (FUN_00822af0 adds a graph to it: `mov
     * rdi, [rax+0x68]` at 0x822afd) */
    Object016aeb28 *pathManager() const /* derived name */
    {
        return held68.get();
    }

    /* the holder of every relocater, at +0x118 (FUN_00b480b0 hands it a new
     * RBRelocateExt: `mov rdi, [rax+0x118]` at 0xb48236) */
    Object016b1bc8 *relocaters() const /* derived name */
    {
        return held118.get();
    }

    /* the game's object at +0x38, which holds the arrays FUN_00296790
     * searches (`mov rax, [rax+0x38]` after the load of 0x57c9390) */
    Object016a78c8 *game() const /* derived name */
    {
        return held38.get();
    }

    /* the holder of the physics' component lists, at +0x58 (FUN_01333b70,
     * FUN_00a108d0) */
    Object016b1bf0 *physics() const /* derived name */
    {
        return held58.get();
    }

    /* the list at +0x60 the volumes' slot 8 hands an object with no end to
     * (FUN_00845600, 0x83de30) */
    Object016b9108 *list60() const /* derived name */
    {
        return held60.get();
    }

    /* the cameras at +0x40, null when there are none (the camera's
     * constructor and destructor test them, `test rdi, rdi` at 0x617a9f) */
    Cameras00617af0 *cameras() const /* derived name */
    {
        return held40.get();
    }

    /* the list at +0x90 (FUN_01336680 walks its entries) */
    Object00217450 *list90() const /* derived name */
    {
        return held90.get();
    }

    /* the game objects by type at +0x48 (FUN_0075de10 finds a type's
     * objects in it, 0x75e238) */
    Object016ae890 *gameObjects() const /* derived name */
    {
        return held48.get();
    }

    /* the owner of the views at +0x98 (FUN_0075de10 tests bit 0 of its
     * flags, 0x75de39) */
    Owner01336680 *viewOwner() const /* derived name */
    {
        return held98.get();
    }

    /* the view in use: the owner's at +0x98, or while bit 0 of its flags is
     * set the game's current one (FUN_01336680, FUN_00a00010 at 0xa0013e) */
    Object00d25a10 *currentView() const /* derived name */
    {
        Owner01336680 *owner = held98.get();
        return (owner->flags & 1) ? D_5938c40->views[D_5938c40->current] : owner->view;
    }

    /* the tracking at +0x138 (FUN_00830b30 hands it a tracked object,
     * FUN_013403e0 walks its components) */
    Object016aec40 *tracking() const /* derived name */
    {
        return held138.get();
    }

    /* the small animals' navigation point manager at +0xc8
     * (tlg_game_smallanimalnavipointmanager.h), null when there is none */
    SmallAnimalNaviPointManager *smallAnimals() const /* derived name */
    {
        return heldc8.get();
    }

    /* the holder at +0x120 (tlg_game_object00a073a0.h): the components
     * whose node's vectors the task at 0x16c6a48 copies each step */
    Object00a073a0 *componentHolder() const /* derived name */
    {
        return held120.get();
    }

    /* the game's menu at +0xd0, Object016af2d8 (0xa5e42e, 0xb61e64) */
    Object016b9108 *menu() const /* derived name */
    {
        return heldd0.get();
    }

    /* one of the four speeds set and the game's speed made again, the first
     * of the four that is not 1 (tlg_game_speed.h has the same over its
     * model of the record; 0xa5e716 to 0xa5e743, 0xb61d22 to 0xb61d68) */
    void setSpeed(int slot, float speed); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held8;               /* +0x8 */
    Ref00503fb0<Object016b9108> held10;              /* +0x10 */
    Ref00503fb0<Object016b9108> held18;              /* +0x18 */
    Ref00503fb0<Object016adf38> held20;              /* +0x20 */
    Ref00503fb0<Object016ac780> held28;              /* +0x28 */
    Ref00503fb0<Object016b9108> held30;              /* +0x30 */
    Ref00503fb0<Object016a78c8> held38;              /* +0x38 */
    Ref00503fb0<Cameras00617af0> held40;             /* +0x40 */
    Ref00503fb0<Object016ae890> held48;              /* +0x48 */
    Ref00503fb0<Object016b9108> held50;              /* +0x50 */
    Ref00503fb0<Object016b1bf0> held58;              /* +0x58 */
    Ref00503fb0<Object016b9108> held60;              /* +0x60 */
    Ref00503fb0<Object016aeb28> held68;              /* +0x68: the "PathManager" */
    Ref00503fb0<Object016b9108> held70;              /* +0x70 */
    Ref00503fb0<Member057c9390_78> held78;           /* +0x78 */
    Ref00503fb0<Object016b9108> held80;              /* +0x80 */
    Ref00503fb0<Object016b9108> held88;              /* +0x88 */
    Ref00503fb0<Object00217450> held90;              /* +0x90 */
    Ref00503fb0<Owner01336680> held98;               /* +0x98 */
    Ref00503fb0<Object016c7040> helda0;              /* +0xa0 */
    Ref00503fb0<Object016b0f48> helda8;              /* +0xa8 */
    Ref00503fb0<Object016b9108> heldb0;              /* +0xb0 */
    Ref00503fb0<Object016a7758> heldb8;              /* +0xb8: "_fade_controller", FadeController */
    Ref00503fb0<Object016ae5d0> heldc0;              /* +0xc0: made at 0x1d7fd4 */
    Ref00503fb0<SmallAnimalNaviPointManager> heldc8; /* +0xc8 */
    Ref00503fb0<Object016b9108> heldd0;              /* +0xd0 */
    Ref00503fb0<Object016b9108> heldd8;              /* +0xd8 */
    Ref00503fb0<Object016b9108> helde0;              /* +0xe0 */
    Ref00503fb0<Object016b9108> helde8;              /* +0xe8 */
    Ref00503fb0<Object016b9108> heldf0;              /* +0xf0 */
    Ref00503fb0<Object016b9108> heldf8;              /* +0xf8 */
    Ref00503fb0<Object016b9108> held100;             /* +0x100 */
    Ref00503fb0<Object016b9108> held108;             /* +0x108 */
    Ref00503fb0<Object016b9108> held110;             /* +0x110 */
    Ref00503fb0<Object016b1bc8> held118;             /* +0x118 */
    Ref00503fb0<Object00a073a0> held120;             /* +0x120 */
    Ref00503fb0<Object016b9108> held128;             /* +0x128 */
    Ref00503fb0<Object016b9108> held130;             /* +0x130 */
    Ref00503fb0<Object016aec40> held138;             /* +0x138 */
    float speeds[4];                                 /* +0x140: the four speeds (Game057c9390) */
    int unknown150;
    int unknown154;
    int unknown158;
    int unknown15c;
    int unknown160;
    int unknown164;
    int unknown168;
    int unknown16c;
    int unknown170;
    int unknown174;
    int unknown178;
    int unknown17c;
    float
        unknown180; /* a float: FUN_001b1090 stores one there (`vmovss [rbx+0x180], xmm1` at 0x1b10d7) */
    int unknown184;
    int unknown188;
    int unknown18c;
    int unknown190;
    int unknown194;
    int unknown198;
    int unknown19c;
};

/* derived name: the pointer to the game's record (FUN_00203010 sets it, the
 * destructor FUN_001bbc30 clears it) */
extern Object016a7650 *D_57c9390;

inline void Object016a7650::setSpeed(int slot, float speed)
{
    speeds[slot] = clampTo(speed, 0.0f, 1.0f);
    for (int i = 0; i < 4; ++i) {
        if (speeds[i] != 1.0f) {
            D_5938c40->unknown1b8 = speeds[i];
            return;
        }
    }
    D_5938c40->unknown1b8 = 1.0f;
}

/* the camera's constructor (tlg_game_object016abe10.h), here after the
 * record's class: the record read first, then the kind 4 (its store after
 * the record's load, 0x617a87 and 0x617a8e), then the camera added to the
 * cameras when the record has them (FUN_00617960 from 0x617a6d) */
inline Object016abe10::Object016abe10(const Name &name) : Object01343880(name)
{
    Object016a7650 *record = D_57c9390;
    kind = 4;
    if (record && record->cameras())
        FUN_00613060(record->cameras(), this);
}

#endif
