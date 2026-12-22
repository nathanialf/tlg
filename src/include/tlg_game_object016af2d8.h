/* src/include/tlg_game_object016af2d8.h: the class whose vtable is at 0x16af2d8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AF2D8_H
#define TLG_GAME_OBJECT016AF2D8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object01372e50.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_object016cc340.h"
#include "tlg_game_record01372af0.h"
#include "tlg_lua_bindings.h"
#include "tlg_game_object016bdb18.h"

/* derived names: the groups at +0xa0 and +0xc0 of the class below, 0x20 bytes
 * each: two ints cleared and the entries emptied by the constructor
 * (`mov qword [r12+0xa0], 0` then FUN_01372960 on +0xa8, the same for
 * +0xc0 and +0xc8), the first the state the group is in (0, 100 or 200:
 * FUN_00885840, FUN_00886300); the destructor empties the second group's entries,
 * then the first's, each in line (0x8808f2, 0x880a4f) */
struct Group00880310 /* derived name */
{
    /* made empty, then reset (0x87fee2, 0x87feee) */
    Group00880310()
    {
        reset();
    }

    /* the two ints cleared, then the entries emptied to no capacity (slot 11,
     * FUN_00882c10, in its cases 0 and 1: `mov qword [r14+0xa0], 0; ...
     * call 0x1372960`, the call kept) */
    void reset() /* derived name */
    {
        state = 0;
        unknown4 = 0;
        entries.clear(0);
    }

    int state;                            /* +0x0 (derived name) */
    int unknown4;                         /* +0x4 */
    Array01343a80<Entry01372960> entries; /* +0x8 */
};

/* derived names: the two words at +0x178 of the class below and the array of
 * polymorphic 48-byte elements after them, made empty, then reset: the words
 * cleared (one 16-byte store, 0x88008d), then the elements emptied and the
 * block given back in line (0x880091 to 0x88014d) */
struct Elements0087fe50 /* derived name */
{
    Elements0087fe50()
    {
        reset();
    }

    /* the words cleared, then the elements emptied (slot 11, FUN_00882c10,
     * in its case 4, the same in line) */
    void reset() /* derived name */
    {
        unknown0 = 0;
        unknown8 = 0;
        elements.clear();
    }

    void *unknown0;                         /* +0x0 */
    void *unknown8;                         /* +0x8 */
    Array01343a80<Object016cc378> elements; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16af2d8
 * (config/vtables.derived.base.txt, stored by FUN_0087fe50 FUN_00880310), 0x250 bytes
 * (`mov edi, 0x250` before operator new in its creator FUN_00879880),
 * derived from Object016c81c0 (its constructor 0x87fe50 first calls 0xd68470, that
 * class's constructor, then its own members in order and last the slot 7
 * call, `jmp [rax+0x38]`). The fields named are the type registration's
 * (kind 0 at +0x98, +0x240 and +0x244, kind 9 at +0x228, kind 0x0c at
 * +0x238); the others are traced where the destructor tears them down (FUN_00880310: the members,
 * last first, then the base's complete destructor, the tail jump to
 * 0xd687e0). The destructor is the class's key function
 * (leaf_00880310.cpp), so that unit emits the vtable and the destructors. */
class Object016af2d8 : public Object016c81c0 /* derived name */
{
  public:
    Object016af2d8(const Name &name); /* 0x87fe50, its row named after it (D15) */
    virtual ~Object016af2d8();
    virtual void slot5(); /* derived name; FUN_00881ef0 */
    virtual void slot7(); /* derived name; the empty FUN_008817c0 */
    /* derived name; FUN_008817d0 (leaf_008817d0.cpp): the game menu's script
     * functions registered, its two resources fetched by name and its links
     * made */
    virtual void slot8();

    /* derived name: the links slot 8 made taken out and dropped
     * (leaf_00881d80.cpp) */
    friend void FUN_00881d80(Object016af2d8 *menu);

    /* derived name: slot 9 (leaf_00881c80.cpp): the links dropped, the
     * volume viewer's script functions cleared, the menu handed to
     * FUN_00d6caf0 and the references at +0x1a0 and +0x1a8 emptied */
    friend void FUN_00881c80(Object016af2d8 *self);

    /* derived name: slot 11 (func_0087fe50.cpp): the mode set from the
     * case and, when asked, the case's member reset */
    friend void FUN_00882c10(Object016af2d8 *self, int mode, bool reset);

    /* derived names: slots 19 and 20 (func_0087fe50.cpp): the opening
     * credits of the first and the second group stepped through their
     * states */
    friend bool FUN_00885840(Object016af2d8 *self);
    friend bool FUN_00886300(Object016af2d8 *self);

    /* derived name: slot 18 (leaf_00882f30.cpp): the entries of the state's
     * case placed again */
    friend void FUN_00882f30(Object016af2d8 *self);

    /* derived name: the menu's setting object (+0x238, registered
     * "MenuManagerSetting") */
    Object016cc340 *setting() const
    {
        return MenuManagerSetting.get();
    }

    /* the menu held back for a reason (a bit of +0x9c: 1 while the spells
     * run, `or byte [rax+0x9c], 1` at 0xa5e43a; its converse at 0xb61e70) */
    void holdBack(int reason) /* derived name */
    {
        unknown9c |= reason;
    }

  private:
    int forceDisableTriDock;  /* +0x98 */
    int unknown9c;            /* +0x9c */
    Group00880310 groupa0;    /* +0xa0 */
    Group00880310 groupc0;    /* +0xc0 */
    Record01372af0 recorde0;  /* +0xe0: reset by FUN_01372af0 in the constructor */
    Record01372c50 record110; /* +0x110: reset by FUN_01372c50 in the constructor */
    /* +0x178: the elements at +0x188 emptied in line by the constructor
     * (0x880091) */
    Elements0087fe50 elements178;
    Ref00503fb0<Object016b9108> held1a0;                /* +0x1a0 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs1a8; /* +0x1a8 */
    Ref00503fb0<Object016b9108> held1c0;                /* +0x1c0 */
    Record01372d20 record1c8;                           /* +0x1c8: reset by FUN_01372d20 */
    /* +0x1e8: the links slot 8 makes, linked by reference (FUN_00c633b0) */
    AtomicRef0045c470<Object016bdb18> held1e8;
    Array01343a80<Name> names1f0; /* +0x1f0 */
    int unknown208;               /* +0x208 */
    int unknown20c;               /* +0x20c */
    int unknown210;               /* +0x210: -1 from the constructor */
    bool unknown214;              /* +0x214 */
    int unknown218;               /* +0x218 */
    int unknown21c;               /* +0x21c */
    bool unknown220;              /* +0x220: true from the constructor */
    bool unknown221;              /* +0x221 */
    bool unknown222;              /* +0x222 */
    int unknown224;               /* +0x224 */
    /* +0x228: kind 9, a colour and its intensity (the bytes 0, 0, 0, 255
     * and 1 from the constructor) */
    Color00c8abb0 colorSprayDebugColor;
    bool unknown230;                                /* +0x230 */
    Ref00503fb0<Object016cc340> MenuManagerSetting; /* +0x238 */
    int firstPowerOnGame;                           /* +0x240: 1 from the constructor */
    int guideProgressNumber;                        /* +0x244 */
    int unknown248;                                 /* +0x248 */
};

#endif
