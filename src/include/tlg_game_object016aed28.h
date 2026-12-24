/* src/include/tlg_game_object016aed28.h: the class whose vtable is at
 * 0x16aed28, the base of seventeen game classes (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AED28_H
#define TLG_GAME_OBJECT016AED28_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an entry of the table at +0x2d0, 0x18 bytes: a hash, a
 * name (released when the entry is put back), a float that slots 13 and 47
 * test against zero (`vucomiss xmm0, [r15+8]` at 0x83ebf6) and the next
 * entry */
struct Entry016aed28 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name;         /* +0x4 */
    float value;       /* +0x8 */
    u8 unknownC[0x4];
    Entry016aed28 *next; /* +0x10 */
};

/* derived names: the two ends of a link, a class between the scene node and
 * Object016aed28: its constructor clears both before Object016aed28's vptr
 * is stored (0x83dcdb, cookbook 43, 2181); no vtable of its own is known
 * (its vptr store is dead where it is built) */
class LinkEnds016aed28 : public Object016b85e0 /* derived name */
{
  public:
    LinkEnds016aed28(const Name &name) : Object016b85e0(name), end238(0), end240(0) {}

    void *end238; /* +0x238: one end of the link (FUN_00823d60) */
    void *end240; /* +0x240: the other end */
};

/* derived names: the class whose vtable is at 0x16aed28
 * (config/vtables.derived.base.txt, stored by its constructor FUN_0083dcb0,
 * which its factory FUN_0083da00 calls on 0x580 bytes, and by its complete
 * destructor FUN_0083df00), over the scene node Object016b85e0 and the
 * link's two ends at +0x238: its own fields start at +0x248. Slots 3 to 9 but 8 and 9 are the node's; slots 15
 * to 42 are accessors the link placed with the inline functions at
 * 0x134a3b0 to 0x134a6e0, each slot of the sixteen classes derived from it
 * (0x16a7a50, 0x16a8260, 0x16ac218, 0x16ac3a8 and others). The destructor is
 * the key function: leaf_0083df00.cpp emits the vtable and holds the
 * constructor. The registration's names (the records before the factory's
 * registration call) are noted at their fields. */
class Object016aed28 : public LinkEnds016aed28 /* derived name */
{
  public:
    Object016aed28(const Name &name); /* FUN_0083dcb0 */
    virtual ~Object016aed28();
    /* slot 8, FUN_0083de30: the kept transform cleared, the name at +0x540 and
     * the int at +0x554 taken as current, then, with neither end set, the
     * object handed to the world's list (FUN_00845600) */
    virtual void slot8(); /* derived name */
    /* slot 9, FUN_0083def0: slot 47 with 0 */
    virtual void slot9(); /* derived name */
    /* slot 10, FUN_0083ede0: given the frame's time in seconds (slot 10 of
     * Object016b20d0, FUN_00a535c0, calls it with the time it was given; not
     * read here): the settings kept in their bounds after a change, then every
     * object of the filter's type judged and the table brought up to date */
    virtual void slot10(float time); /* derived name */
    virtual void slot11();           /* derived name; the empty body 0x1af750 */
    /* slot 12, FUN_0083fef0: slot 47 with 0, then the int at +0x2c0 copied
     * to +0x554 and, when it is positive, bit 0 of +0x4f8 cleared */
    virtual void slot12(); /* derived name */
    /* slot 13, FUN_00840710: the volume for a scene node written to `volume`
     * (the script's "JudgeVolume", FUN_008448f0, pushes it, 0 when nothing
     * is written); nonzero when it is above zero (`movzx eax, cl` at
     * 0x840a6a, 0 where the table is not in use, 0x840739) */
    virtual int slot13(Object016b85e0 *node, float *volume); /* derived name */
    /* slot 14, FUN_00840aa0 (not traced): the objects it holds appended to
     * the array, nonzero when it gave any (FUN_00296790: `call [rax+0x70]`
     * with the array, `test eax, eax`) */
    virtual int slot14(Array05943280<Object016b9108 *> *objects); /* derived name */
    /* slots 15 to 24: the addresses of fields */
    virtual Name *slot15();          /* derived name; FUN_0134a3b0 */
    virtual Name *slot16();          /* derived name; FUN_0134a3c0 */
    virtual Value0134a530 *slot17(); /* derived name; FUN_0134a3d0 */
    virtual u32 *slot18();           /* derived name; FUN_0134a3e0 */
    virtual float *slot19();         /* derived name; FUN_0134a3f0 */
    virtual float *slot20();         /* derived name; FUN_0134a400 */
    virtual float *slot21();         /* derived name; FUN_0134a410 */
    virtual int *slot22();           /* derived name; FUN_0134a420 */
    virtual Vec4 *slot23();          /* derived name; FUN_0134a430 */
    virtual Vec4 *slot24();          /* derived name; FUN_0134a440 */
    /* slots 25 to 33: fields set; those that change the shape mark it in
     * bit 4 of the root's flags (`or byte [rdi+0x20], 0x10`). Slots 28 and
     * 29 take a reference: their callers hand a constant's temporary, stored
     * after the slot is read (both slots in FUN_004cc900: 0x4ccc2f then
     * 0x4ccc36, 0x4cccf5 then 0x4cccfc; in FUN_004dc310: 0x4dc472 then
     * 0x4dc479, 0x4dc52a then 0x4dc531; slot 28 in FUN_00618dc0 on a
     * GcObjectVolume, whose parent is this class: 0x61a336 then 0x61a33d) */
    virtual void slot25(const Name &name);           /* derived name; FUN_0134a450 */
    virtual void slot26(const Name &name);           /* derived name; FUN_0134a4c0 */
    virtual void slot27(const Value0134a530 *value); /* derived name; FUN_0134a530 */
    virtual void slot28(const u32 &value);           /* derived name; FUN_0134a540 */
    virtual void slot29(const float &value);         /* derived name; FUN_0134a550 */
    virtual void slot30(const float *value);         /* derived name; FUN_0134a560 */
    virtual void slot31(const float *value);         /* derived name; FUN_0134a570 */
    virtual void slot32(const Name &name);           /* derived name; FUN_0134a580 */
    virtual void slot33(const Name &name);           /* derived name; FUN_0134a5f0 */
    /* slots 34 to 41: the bits at +0x4f8 (marked as above) and at +0x550
     * read, stored, set and cleared */
    virtual u32 slot34() const;                         /* derived name; FUN_0134a660 */
    virtual void slot35(u32 bits);                      /* derived name; FUN_0134a670 */
    virtual void slot36(u32 bits);                      /* derived name; FUN_0134a680 */
    virtual void slot37(u32 bits);                      /* derived name; FUN_0134a690 */
    virtual u32 slot38() const;                         /* derived name; FUN_0134a6a0 */
    virtual void slot39(u32 bits);                      /* derived name; FUN_0134a6b0 */
    virtual void slot40(u32 bits);                      /* derived name; FUN_0134a6c0 */
    virtual void slot41(u32 bits);                      /* derived name; FUN_0134a6d0 */
    virtual float slot42() const;                       /* derived name; FUN_0134a6e0 */
    virtual float slot43(const Float4A &point);         /* derived name; FUN_008400b0 */
    virtual int slot44(const Float4A &point, int clip); /* derived name; FUN_00840460 */
    virtual float slot45(const Float4A &point);         /* derived name; FUN_0083ff30 */
    /* slot 46, FUN_0083e370: an object, null or not, has entered (kind 0) or
     * left (1) the volume: its events posted, then its script's function
     * called (slot 47 hands it 1 and the object an entry's name names) */
    virtual void slot46(int kind, GameObjectExt *object); /* derived name */
    /* slot 47, FUN_0083ea20: with 0 and entries in the table, each entry
     * handled under the lock at +0x4f0 and the table emptied; then the
     * kept transform cleared */
    virtual void slot47(int keep); /* derived name */

    /* the settings brought into their bounds (in line in slot 10, 0x83eee1 to
     * 0x83f1e1) */
    void boundSettings(); /* derived name */

    /* slot 13's walk over the table (in line there, 0x84082e to 0x840a34):
     * the value of the first entry above zero that names the node */
    void judgeEntries(Object016b85e0 *node, float *value); /* derived name */

    /* derived name: a point less the falloff's offset at +0x530, its fourth
     * word kept (slot 43: the point taken by value, its four words read
     * first in each of slot 43's cases, then the scales) */
    Float4A offsetFrom(Float4A point) const
    {
        return Float4A(point.x - lane(unknown530, 0), point.y - lane(unknown530, 1),
                       point.z - lane(unknown530, 2), point.w);
    }

    /* the transform kept at +0x250 zeroed, so that the next slot 10 finds the
     * node moved: 64 bytes (two 32-byte stores, the upper first, 0x83de3d) */
    void clearJudgedMatrix() /* derived name */
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                judgedMatrix.rows[i][j] = 0;
    }

    u8 unknown248[0x8];
    /* +0x250: the node's own transform as slot 10 last judged with it: its
     * sixteen floats compared with +0x70's in turn (0x83f1ef to 0x83f369), then
     * copied whole (0x83f36b) */
    Matrix01343890 judgedMatrix;        /* derived name */
    Ref00503fb0<Object016b9108> ref290; /* +0x290 */
    Ref00503fb0<Object016b9108> ref298; /* +0x298 */
    Ref00503fb0<Object016b9108> ref2a0; /* +0x2a0 */
    Ref00503fb0<Object016b9108> ref2a8; /* +0x2a8 */
    u8 unknown2b0[0x8];
    int unknown2b8;   /* +0x2b8: zero from the constructor */
    int unknown2bc;   /* +0x2bc: zero from the constructor */
    int unknown2c0;   /* +0x2c0: -1 from the constructor, the value of +0x554 taken by slot 8 */
    float unknown2c4; /* +0x2c4: the cosine of the angle at +0x504 (0x83f04e), slot 44's */
    /* +0x2c8: the cosine of half the entity's angle at +0x510, -1 for a whole
     * turn (0x83f069 to 0x83f09f) */
    float unknown2c8;
    Name name2cc;                       /* +0x2cc: the name of +0x540 taken by slot 8 */
    NameTable<Entry016aed28, 64> table; /* +0x2d0 */
    /* +0x4f0: taken around the table's walk (slots 13, 14 and 47: `lock
     * cmpxchg [r14+0x4f0]` at 0x83ea64, given back at 0x83ed88) */
    Lock059458a4 lock;
    u32 unknown4f4;           /* +0x4f4: "Shape", 0 and 3 boxes (slot 43) */
    u32 unknown4f8;           /* +0x4f8: "Flags", bit 0 skips slot 45, bit 3 picks slot 43 */
    Value0134a530 unknown4fc; /* +0x4fc: "Color" */
    float unknown504;         /* +0x504: "Angle" */
    float unknown508;         /* +0x508: "InnerClip", the radius slot 44 tests with */
    float unknown50c;         /* +0x50c: "Transparency", the scale of slot 45's value */
    float unknown510;         /* +0x510: "EntityAngle", 360 from the constructor */
    u8 unknown514[0xc];
    /* +0x520 and +0x530: the registration's vectors (kind 7), each set in
     * one 16-byte store: the constructor's zero of +0x530 stays where its
     * statement is, before +0x558's (0x83ddc0), as one vector store is a
     * range of one to MemCpyOpt (four float stores would be merged where
     * the zero run ends, after it) */
    Vec4 unknown520; /* +0x520: "FalloffScale", the half extents (slot 43) */
    Vec4 unknown530; /* +0x530: "FalloffPosition", the offset (slot 43) */
    Name name540;    /* +0x540: "Filter" */
    Name name544;    /* +0x544: "OnEnter" */
    Name name548;    /* +0x548: "OnLeave" */
    Name name54c;    /* +0x54c: "Tag" */
    u32 unknown550;  /* +0x550: "Purpose", bits */
    int unknown554;  /* +0x554: "CountDown", -1 from the constructor */
    int unknown558;  /* +0x558: "NumHit", zero from the constructor; slot 13 needs it set */
    u8 unknown55c[0x4];
    /* +0x560: the lock word at +0x574 made free after the owner's index
     * (0x83dd72) */
    Array01343a80<Ref00503fb0<Object016b9108>> refs560;
    float unknown578; /* +0x578: "volumeBias", 1 from the constructor */
    int unknown57c;   /* +0x57c: zero from the constructor */
};

void FUN_00845600(void *list, Object016aed28 *object); /* derived name */

/* derived name: the GameObjectExt a name stands for, null when there is none */
GameObjectExt *findGameObjectExt(const Name &name);

#endif
