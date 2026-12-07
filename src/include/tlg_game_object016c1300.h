/* src/include/tlg_game_object016c1300.h: the class whose vtable is at
 * 0x016c1300 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1300_H
#define TLG_GAME_OBJECT016C1300_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016ab1d8.h"

/* derived names: the class whose vtable is at 0x016c1300
 * (config/vtables.derived.base.txt, stored by FUN_0108d910), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0108dd90 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0108d7b0 takes the
 * first type of the pair at 0x5ad10c8. The fields are traced where
 * FUN_01090d70 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, ten scene
 * nodes from +0x218 each stopped (FUN_00516350), handed to FUN_00c57220 and
 * emptied while the object is active, and the two of them the object at
 * +0x208 holds likewise. */
class Object016c1300 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_0108d910 (func_0109d7d0.cpp, the unit whose VECTOR_W it reads):
     * the form of Object016c0180's constructor, with this class's
     * offsets */
    Object016c1300(const Name &name);

    virtual ~Object016c1300();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;             /* +0x1c0: zero from the constructor; not traced */
    float unknown1c4;           /* +0x1c4: 4.0f from the constructor; not traced */
    Name name1c8;               /* +0x1c8: set by the constructor, released by the destructor */
    bool unknown1cc;            /* +0x1cc: false from the constructor; not traced */
    int unknown1d0;             /* +0x1d0: -1 from the constructor; not traced */
    int unknown1d4;             /* +0x1d4: -1 from the constructor; not traced */
    int active1d8;              /* +0x1d8: cleared by the destructor where it is set */
    int unknown1dc;             /* +0x1dc: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x1e0: the array this object is entered in, or null */
    void *unknown1e8;           /* +0x1e8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x1f0: a counted reference */
    void *unknown1f8;                       /* +0x1f8: null from the constructor; not traced */
    void *unknown200;                       /* +0x200: null from the constructor; not traced */
    /* +0x208: an object of this class whose nodes at +0x250 and +0x258 the
     * destructor stops with its own (it reads them at the same offsets) */
    Object016c1300 *linked208; /* derived name */
    u8 unknown210[0x8];
    AtomicRef0045c470<Object016ab1d8> node218; /* +0x218 */
    AtomicRef0045c470<Object016ab1d8> node220; /* +0x220 */
    AtomicRef0045c470<Object016ab1d8> node228; /* +0x228 */
    AtomicRef0045c470<Object016ab1d8> node230; /* +0x230 */
    AtomicRef0045c470<Object016ab1d8> node238; /* +0x238 */
    AtomicRef0045c470<Object016ab1d8> node240; /* +0x240 */
    AtomicRef0045c470<Object016ab1d8> node248; /* +0x248 */
    AtomicRef0045c470<Object016ab1d8> node250; /* +0x250 */
    AtomicRef0045c470<Object016ab1d8> node258; /* +0x258 */
    AtomicRef0045c470<Object016ab1d8> node260; /* +0x260 */
    u8 unknown268[0x18];
    /* +0x280 and +0x310: eight vectors each, zero from the constructor in
     * its own list (their stores merged into one memset each after the
     * scene nodes': FUN_0108d910) */
    Vec4 unknown280; /* +0x280: zero from the constructor; not traced */
    Vec4 unknown290; /* +0x290: zero from the constructor; not traced */
    Vec4 unknown2a0; /* +0x2a0: zero from the constructor; not traced */
    Vec4 unknown2b0; /* +0x2b0: zero from the constructor; not traced */
    Vec4 unknown2c0; /* +0x2c0: zero from the constructor; not traced */
    Vec4 unknown2d0; /* +0x2d0: zero from the constructor; not traced */
    Vec4 unknown2e0; /* +0x2e0: zero from the constructor; not traced */
    Vec4 unknown2f0; /* +0x2f0: zero from the constructor; not traced */
    u8 unknown300[0x10];
    Vec4 unknown310; /* +0x310: zero from the constructor; not traced */
    Vec4 unknown320; /* +0x320: zero from the constructor; not traced */
    Vec4 unknown330; /* +0x330: zero from the constructor; not traced */
    Vec4 unknown340; /* +0x340: zero from the constructor; not traced */
    Vec4 unknown350; /* +0x350: zero from the constructor; not traced */
    Vec4 unknown360; /* +0x360: zero from the constructor; not traced */
    Vec4 unknown370; /* +0x370: zero from the constructor; not traced */
    Vec4 unknown380; /* +0x380: zero from the constructor; not traced */
    u8 unknown390[0x28];
    /* +0x3b8: four arrays (their owner's index at +0x10 of each, the
     * constructor's); the destructor gives their blocks back, last first;
     * the element is not traced */
    Array01343a80<int> array3b8;
    Array01343a80<int> array3d0;
    Array01343a80<int> array3e8;
    Array01343a80<int> array400;
    u8 unknown418[0x8];
    /* +0x420 to +0x6e0 and +0x700 to +0x780: vectors, zero from the
     * constructor in its own list (their stores merged into one memset each
     * after the body's: FUN_0108d910) */
    Vec4 unknown420; /* +0x420: zero from the constructor; not traced */
    Vec4 unknown430; /* +0x430: zero from the constructor; not traced */
    Vec4 unknown440; /* +0x440: zero from the constructor; not traced */
    Vec4 unknown450; /* +0x450: zero from the constructor; not traced */
    Vec4 unknown460; /* +0x460: zero from the constructor; not traced */
    Vec4 unknown470; /* +0x470: zero from the constructor; not traced */
    Vec4 unknown480; /* +0x480: zero from the constructor; not traced */
    Vec4 unknown490; /* +0x490: zero from the constructor; not traced */
    Vec4 unknown4a0; /* +0x4a0: zero from the constructor; not traced */
    Vec4 unknown4b0; /* +0x4b0: zero from the constructor; not traced */
    Vec4 unknown4c0; /* +0x4c0: zero from the constructor; not traced */
    Vec4 unknown4d0; /* +0x4d0: zero from the constructor; not traced */
    Vec4 unknown4e0; /* +0x4e0: zero from the constructor; not traced */
    Vec4 unknown4f0; /* +0x4f0: zero from the constructor; not traced */
    Vec4 unknown500; /* +0x500: zero from the constructor; not traced */
    Vec4 unknown510; /* +0x510: zero from the constructor; not traced */
    Vec4 unknown520; /* +0x520: zero from the constructor; not traced */
    Vec4 unknown530; /* +0x530: zero from the constructor; not traced */
    Vec4 unknown540; /* +0x540: zero from the constructor; not traced */
    Vec4 unknown550; /* +0x550: zero from the constructor; not traced */
    Vec4 unknown560; /* +0x560: zero from the constructor; not traced */
    Vec4 unknown570; /* +0x570: zero from the constructor; not traced */
    Vec4 unknown580; /* +0x580: zero from the constructor; not traced */
    Vec4 unknown590; /* +0x590: zero from the constructor; not traced */
    Vec4 unknown5a0; /* +0x5a0: zero from the constructor; not traced */
    Vec4 unknown5b0; /* +0x5b0: zero from the constructor; not traced */
    Vec4 unknown5c0; /* +0x5c0: zero from the constructor; not traced */
    Vec4 unknown5d0; /* +0x5d0: zero from the constructor; not traced */
    Vec4 unknown5e0; /* +0x5e0: zero from the constructor; not traced */
    Vec4 unknown5f0; /* +0x5f0: zero from the constructor; not traced */
    Vec4 unknown600; /* +0x600: zero from the constructor; not traced */
    Vec4 unknown610; /* +0x610: zero from the constructor; not traced */
    Vec4 unknown620; /* +0x620: zero from the constructor; not traced */
    Vec4 unknown630; /* +0x630: zero from the constructor; not traced */
    Vec4 unknown640; /* +0x640: zero from the constructor; not traced */
    Vec4 unknown650; /* +0x650: zero from the constructor; not traced */
    Vec4 unknown660; /* +0x660: zero from the constructor; not traced */
    Vec4 unknown670; /* +0x670: zero from the constructor; not traced */
    Vec4 unknown680; /* +0x680: zero from the constructor; not traced */
    Vec4 unknown690; /* +0x690: zero from the constructor; not traced */
    Vec4 unknown6a0; /* +0x6a0: zero from the constructor; not traced */
    Vec4 unknown6b0; /* +0x6b0: zero from the constructor; not traced */
    Vec4 unknown6c0; /* +0x6c0: zero from the constructor; not traced */
    Vec4 unknown6d0; /* +0x6d0: zero from the constructor; not traced */
    u8 unknown6e0[0x20];
    Vec4 unknown700; /* +0x700: zero from the constructor; not traced */
    Vec4 unknown710; /* +0x710: zero from the constructor; not traced */
    Vec4 unknown720; /* +0x720: zero from the constructor; not traced */
    Vec4 unknown730; /* +0x730: zero from the constructor; not traced */
    Vec4 unknown740; /* +0x740: zero from the constructor; not traced */
    Vec4 unknown750; /* +0x750: zero from the constructor; not traced */
    Vec4 unknown760; /* +0x760: zero from the constructor; not traced */
    Vec4 unknown770; /* +0x770: zero from the constructor; not traced */
    u8 unknown780[0x50];
    u8 unknown7d0[0x40]; /* +0x7d0: zero from the constructor; not traced */
    u8 unknown810[0x20];
    u8 unknown830[0xc0]; /* +0x830: zero from the constructor; not traced */
};

#endif
