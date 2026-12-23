/* src/include/tlg_game_object016d4d28.h: three track classes of the shape
 * of Object016d52c8 (tlg_game_object016d7a28.h), each built by a
 * constructor in its own file's stretch of inline functions (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D4D28_H
#define TLG_GAME_OBJECT016D4D28_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_libc.h"
#include "tlg_math.h"

Float4A *FUN_0135b050(const Quaternion *rotation,
                      Float4A *point); /* derived name; leaf_0135b050.cpp */

/* derived name: a frame with its position made relative to an origin's: the
 * frame's lanes copied, then x, y and z less the origin's point (slot 1 of
 * every class of this shape, FUN_013e73c0 and its seventeen copies): the
 * frame's two vectors read as plain floats, lane by lane (Frame016c1128's
 * constructor over Float4Data) */
inline Frame016c1128 offsetFrom(const Frame016c1128 &frame,
                                const Frame016c1128 &origin) /* derived name */
{
    Frame016c1128 offset(static_cast<const Float4Data &>(frame.unknown0),
                         static_cast<const Float4Data &>(frame.unknown10.xyzw));
    const Float4 point(origin.unknown0);
    offset.unknown0.x -= point.x;
    offset.unknown0.y -= point.y;
    offset.unknown0.z -= point.z;
    return offset;
}

/* derived name: a frame, its position already made relative to its
 * parent's, taken into the parent's space: the position turned back by the
 * parent's rotation and the rotation turned by the parent's conjugate */
inline Frame016c1128 underParent(Frame016c1128 frame,
                                 const Frame016c1128 &parent) /* derived name */
{
    FUN_0135b050(&parent.unknown10, &frame.unknown0);
    FUN_013cf1d0(&frame.unknown10.xyzw, Float4A(-parent.unknown10.xyzw.x, -parent.unknown10.xyzw.y,
                                                -parent.unknown10.xyzw.z, parent.unknown10.xyzw.w));
    return frame;
}

/* derived names: the class whose vtable is at 0x16d4d28 (three slots; the
 * row of config/vtables.derived.base.txt names it), stored by its
 * constructor FUN_013e5230 and by FUN_00fcd3c0. The slots are not traced.
 * The constructor is FUN_013ef390's body with func_00fda5c0.cpp's VECTOR_W,
 * defined there with FUN_013e71b0 declared only: with that body in the file,
 * the file's copy, the first the link meets, inlines FrameSet00fda5c0's
 * constructor (cost 210, the unit's threshold 225), which the base calls.
 * OPEN: the base's copy and both constructors lie in the file's stretch of
 * inline functions, so they were inline there; the reading, not compiled:
 * the inliner's check for an outer inline it would spoil
 * (Inliner.cpp:351-394 of 3.7.1, a linkonce_odr caller) kept the call, with
 * the constructor inline and its caller FUN_00fcc550 written. */
class Object016d4d28 /* derived name */
{
  public:
    /* FUN_013e5230 (func_00fda5c0.cpp): each array made one element for
     * each key, then every key cleared (the file's own VECTOR_W) */
    explicit Object016d4d28(unsigned count);

    virtual void slot0(); /* derived name; not traced */
    /* FUN_013e73c0 (leaf_013e73c0.cpp): each key's frame made relative to
     * the key before it (the first key's to frame60), stored as frame
     * `index` of its set */
    virtual void toLocal(int index); /* derived name */
    virtual void slot2();            /* derived name; not traced */

    /* FUN_013e7a70 (leaf_010efa90.cpp): frame `pose` of each key's set placed
     * under the key before it, the first under the root, into the keys'
     * frames; called on every class over this one (0x13e5e19, 0x13e6259,
     * 0x10efb37) */
    void FUN_013e7a70(const Frame016c1128 *root, int pose);

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (`vmovss xmm0, [rax+4]` at 0x13e6454: FUN_013e63b0) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: the part the classes whose vtables are at 0x16d4be0,
 * 0x16d4c20, 0x16d4c68 and 0x16d4ca8 share over Object016d4d28: slot 3 of
 * all four is FUN_013e7a50 (leaf_013e7a50.cpp, which stores +0x8 and the
 * three ints, written there over the poser's view until FUN_013e5560 takes
 * this class), and each constructor clears +0x9c (0xfccef4, 0xfcd102). No
 * vtable of its own is stored. */
class Track013e7a50 : public Object016d4d28 /* derived name */
{
  public:
    explicit Track013e7a50(unsigned count); /* in FUN_00fcc550, not written */

    virtual void slot3();            /* derived name; FUN_013e7a50 */
    virtual void toWorld(int index); /* derived name: slot 4 */
    /* slot 5: empty for the class at 0x16d4be0 (0x1af750) */
    virtual void reachTo(const Frame016c1128 &target); /* derived name */

  protected:
    /* derived name: slot 4's first step: the length of each key's position
     * in frame `index` of its set kept, then the keys posed under frame60 */
    void poseKeys(int index)
    {
        for (unsigned i = 0; i < count; ++i) {
            const Float4A &position = sets28.at(i).frames.at(index).unknown0;
            values80.at(i) =
                sqrtf(position.x * position.x + position.y * position.y + position.z * position.z);
        }
        FUN_013e7a70(&frame60, index);
    }

    /* derived name: key `index`'s position laid out from the one before
     * it, moved along that key's x axis by the length between them, its w
     * kept. In line in FUN_013e63b0 (three times) and FUN_013e5f70 (twice):
     * the length read before the call and kept on the stack (0x13e64fa,
     * 0x13e60d5, `[rbp-0x44]`), each copy's axis its own local, the copies
     * sharing the frame's first slot */
    void layKey(int index)
    {
        const float length = values80[index];
        const Frame016c1128 &previous = frames40.at(index - 1);
        Frame016c1128 &key = frames40.at(index);
        Float4A axis;
        FUN_01353470(&axis, previous.unknown10.xyzw);
        key.unknown0 =
            Float4A(previous.unknown0.x + axis.x * length, previous.unknown0.y + axis.y * length,
                    previous.unknown0.z + axis.z * length, previous.unknown0.w);
    }

    int unknown9c; /* +0x9c: 0 from the constructor */
    int unknowna0; /* +0xa0 */
    int unknowna4; /* +0xa4 */
};

/* derived names: the class whose vtable is at 0x16d4be0 (the row of
 * config/vtables.derived.base.txt names it), over Track013e7a50: the
 * members at +0x7e0 and +0x9b0 of Object016c0200, whose constructor
 * FUN_00fcc550 builds the part (0x13e5230) and stores this vtable
 * (0xfcceed), then sets the three frames at +0xb0 (zero and VECTOR_W,
 * 0xfccefe..0xfccf42) and clears +0x110 and +0x114; the class at 0x16d4c20
 * is built over it. The slots are not traced. */
class Object016d4be0 : public Track013e7a50 /* derived name */
{
  public:
    explicit Object016d4be0(unsigned count); /* in FUN_00fcc550, not written */

    /* slot 4, FUN_013e5d50 (func_00fda5c0.cpp): the keys posed from frame
     * `index` of their sets, then the reach between the second and the last
     * and the three frames at +0xb0 taken from them */
    virtual void toWorld(int index); /* derived name */

    /* FUN_013e5f70 (func_00fda5c0.cpp; FUN_00fce150 calls it on both
     * members at 0xfd4cf7 and 0xfd4d47): the keys' frames set from the
     * three frames at +0xb0, the second and third keys' rotations solved by
     * FUN_00f53f00 and the third turned by the second, the last two keys'
     * positions laid out from the second's */
    void FUN_013e5f70();

  protected:
    Frame016c1128 framesb0[3]; /* +0xb0: zero and VECTOR_W from the constructor */
    float reach;               /* derived name; +0x110: 0 from the constructor, set by slot 4 */
    int unknown114;            /* +0x114: 0 from the constructor */
};

/* derived names: the class whose vtable is at 0x16d4c68 (the row of
 * config/vtables.derived.base.txt names it), over Track013e7a50: the
 * members at +0xb80 and +0xcc0 of Object016c0200, whose constructor
 * FUN_00fcc550 builds the part (0x13e5230) and stores this vtable
 * (0xfcd0fb), then clears +0x9c..+0xa4, sets the four frames at +0xb0 (zero
 * and VECTOR_W, 0xfcd120..0xfcd17c) and clears +0x130 and +0x134; the class
 * at 0x16d4ca8 is built over it. The slots are not traced. */
class Object016d4c68 : public Track013e7a50 /* derived name */
{
  public:
    explicit Object016d4c68(unsigned count); /* in FUN_00fcc550, not written */

    /* slot 4, FUN_013e6190 (func_00fda5c0.cpp): the same for the first and
     * third keys and the last three of the four frames at +0xb0 */
    virtual void toWorld(int index); /* derived name */
    /* slot 5, FUN_013e7cf0 (func_00fda5c0.cpp): the end of the limb brought to
     * a target: the first and third frames at +0xb0 the target, the third's
     * position held within the longest reach of the second's, the second
     * turned toward it and the fourth kept where it was under the third */
    virtual void reachTo(const Frame016c1128 &target); /* derived name */

    /* FUN_013e63b0 (func_00fda5c0.cpp; FUN_00fce150 calls it at 0xfd4db6
     * and 0xfd4e22): the keys' frames set from the four frames at +0xb0, the
     * first two keys' rotations solved by FUN_00f53f00 and each key's
     * position the one before it moved along its x axis */
    void FUN_013e63b0();

  protected:
    /* derived name: a point held within `longestReach` of a root; inline in
     * the unit of slot 5, its only caller, and in line there in the base. A
     * method of each class: one function shared by the four classes would
     * have four callers and stay a call. */
    void holdWithin(Float4A &point, const Float4A &root);

    Frame016c1128 framesb0[4]; /* +0xb0: zero and VECTOR_W from the constructor */
    float reach;               /* derived name; +0x130: 0 from the constructor, set by slot 4 */
    float longestReach;        /* derived name; +0x134: 0 from the constructor, read by slot 5 */
};

/* derived names: the class whose vtable is at 0x16d4d50 (five slots: slot 1
 * 0x13e7680 and slot 4 0x13e6620 its own), over Object016d4d28, adding a
 * block at +0xa8: the member at +0x6d0 of Object016c0200, whose destructor
 * FUN_00fcd3c0 stores this vtable, releases the block, then stores the
 * part's (0xfcdcb5, 0xfcdd04). The slots are not traced. */
class Object016d4d50 : public Object016d4d28 /* derived name */
{
  public:
    /* slot 1, FUN_013e7680 (leaf_013e7680.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the keys taken
     * relative, keys 5 to 2 each to the one before, key 0 to key 1 and key 1 to
     * frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    virtual void slot3();            /* derived name; not traced */
    /* slot 4, FUN_013e6620 (leaf_013e6620.cpp): the lengths of the six keys'
     * positions in frame `index` of their sets, then the keys placed: key 1
     * under frame60, keys 2 to 5 each under the one before, key 0 under
     * key 1 */
    virtual void toWorld(int index); /* derived name */

  private:
    int unknown9c; /* +0x9c: in the base's tail padding, a frame of key 1's set (0x13e76bb) */
    u8 unknowna0[0x8];
    OwnedBlock05943280 blocka8; /* +0xa8: two frames, the third key's and the last's */

    /* derived name: the block's frames, set by slot 4 */
    Frame016c1128 *ends() const
    {
        return static_cast<Frame016c1128 *>(blocka8.get());
    }

    /* derived name: the last key's frame, handed back by value (slot 4 keeps
     * the copy's rotation on its stack, 0x13e6c27's `vmovaps [rsp+0x60]`) */
    Frame016c1128 lastFrame() const
    {
        return frames40.at(5);
    }

    /* derived name: the last key's frame and the third's kept at +0xa8, slot
     * 4's last step (in line there, its copy in the placed frame's slot) */
    void keepEnds()
    {
        ends()[1] = lastFrame();
        ends()[0] = frames40.at(2);
    }
};

/* derived names: the class whose vtable is at 0x16d56e8 (three slots), the
 * part of Object016d5760 and Object016d5710 that FUN_013fb5f0 and FUN_013fb820 destroy after
 * storing this vtable, with the fields of Object016d52c8 (as the parts of
 * tlg_game_object0143e060.h: its destructor, implicit, is inlined into
 * both).
 * No destructor of its own in the executable. The slots are not traced. */
class Object016d56e8 /* derived name */
{
  public:
    /* FUN_01400e60: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d56e8(unsigned count);

    /* slot 0, the class's key function: defined in func_0108cf60.cpp with
     * the constructor (FUN_013e7660's body; not a row) */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01400a40 (leaf_01400a40.cpp): Object016d4d28's toLocal,
     * the same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

  protected:
    /* derived name: key `index`'s position laid out from the one before
     * it, moved along that key's x axis by the length between them, its w
     * kept. In line four times in FUN_01400700 (0x14008df..0x1400a20): each
     * copy's axis its own local, the four sharing the frame's first slot
     * (re-formed for each call, `lea rdi, [rbp-0x30]`), the length read
     * after the call */
    void layKey(int index)
    {
        const Frame016c1128 &previous = frames40.at(index - 1);
        Frame016c1128 &key = frames40.at(index);
        Float4A axis;
        FUN_01353470(&axis, previous.unknown10.xyzw);
        const float length = values80[index];
        key.unknown0 =
            Float4A(previous.unknown0.x + axis.x * length, previous.unknown0.y + axis.y * length,
                    previous.unknown0.z + axis.z * length, previous.unknown0.w);
    }

    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (`vmovss xmm0, [rcx+8]` at 0x14007c7, `[rax+4]` at
     * 0x14008f7: FUN_01400700) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: the member at +0xa20 of Object016c1280: a class over
 * Object016d56e8 that adds no slot, so its vtable is the part's constant,
 * merged by the link stage (as Part016d6270): the blocks at +0xa8, +0xc8,
 * +0xe8 and +0x100, released last first, then the part's (FUN_0107a1c0
 * stores 0x16d56f8 at +0xa20 twice). Built in line by FUN_01078df0 from
 * 0x1079487: seven keys, three arrays of seven, one spring, the factors and
 * seven angles with their cosines. */
class Part016d56e8 : public Object016d56e8 /* derived name */
{
  public:
    Part016d56e8() : Object016d56e8(7), unknown9c(0), unknowna0(1.0f), unknowne0(0)
    {
        /* the block given back through the owner its header names (resizeOwned): 0x10795eb, 0x107967a, 0x1079709, 0x10797ac */
        valuesc8.resizeOwned(7);
        valuese8.resizeOwned(7);
        values100.resizeOwned(7);
        current = 1;
        unknownc4 = 0;
        springs.resizeOwned(1);
        unknown118[0] = 0.45f;
        unknown118[1] = 0.55f;
        unknown118[2] = 0.94f;
        unknown118[3] = 0.55f;
        unknown128 = 0.45f;
        unknown12c = 1.05f;
        unknown130 = 3;
        unknown134 = 0.65f;
        unknown138 = 0.2f;
        unknown13c = 0.925f;
        setAngle(0, 60.0f);
        setAngle(1, 65.0f);
        setAngle(2, 65.0f);
        setAngle(3, 65.0f);
        setAngle(4, 65.0f);
        setAngle(5, 75.0f);
        setAngle(6, 85.0f);
        unknown178[0] = 135.0f;
        unknown178[1] = 125.0f;
        unknown178[2] = 125.0f;
        unknown178[3] = 125.0f;
        unknown178[4] = 125.0f;
        unknown178[5] = 135.0f;
        unknown178[6] = 150.0f;
        for (int i = 0; i < 7; ++i) {
            valuesc8[i] = 0;
            valuese8[i] = 0;
        }
    }

  protected:
    /* an angle in degrees and its cosine (`call _FSin` with 1 at each; the
     * radians the degrees times pi / 180, 75 degrees giving 0x3fa78d36) */
    void setAngle(int i, float degrees) /* derived name */
    {
        angles[i] = degrees;
        cosines[i] = cosf(degrees * (3.14159265f / 180.0f));
    }

    int unknown9c;                         /* +0x9c: in the base's tail padding; 0 */
    float unknowna0;                       /* +0xa0: 1.0 from the constructor */
    Array01343a80<Spring01078df0> springs; /* +0xa8: one */
    int current;                           /* +0xc0: 1 from the constructor */
    int unknownc4;                         /* +0xc4: 0 from the constructor */
    Array01343a80<int> valuesc8;           /* +0xc8: seven, cleared */
    int unknowne0;                         /* +0xe0: 0 from the constructor */
    Array01343a80<int> valuese8;           /* +0xe8: seven, cleared */
    Array01343a80<float> values100;        /* +0x100: seven */
    float unknown118[4];                   /* +0x118: 0.45, 0.55, 0.94, 0.55 */
    float unknown128;                      /* +0x128: 0.45 */
    float unknown12c;                      /* +0x12c: 1.05 */
    int unknown130;                        /* +0x130: 3 */
    float unknown134;                      /* +0x134: 0.65 */
    float unknown138;                      /* +0x138: 0.2 */
    float unknown13c;                      /* +0x13c: 0.925 */
    float angles[7];                       /* +0x140: degrees */
    float cosines[7];                      /* +0x15c: their cosines */
    float unknown178[7];                   /* +0x178 */
};

/* derived names: the class whose vtable is at 0x16d56b0 (five slots: slot 1
 * 0x1401180, slots 3 and 4 its own; stored by FUN_01078df0), over
 * Object016d56e8: the member at +0x8e0 of Object016c1280. Its destructor is
 * held inlined: the blocks at +0xd0 and +0xa8, then the part's. Built in
 * line by FUN_01078df0 from 0x107913f: seven keys, one link, seven values
 * cleared, the factors. The slots are not traced (slot 4, FUN_01401530,
 * reads the links, the current index, the scale and the factors). */
class Object016d56b0 : public Object016d56e8 /* derived name */
{
  public:
    Object016d56b0()
        : Object016d56e8(7), unknown9c(0), unknowna0(0), scale(0.0f), unknowncc(1.0f), unknowne8(0)
    {
        /* the block given back through the owner its header names (resizeOwned): 0x1079284, 0x1079380 */
        valuesd0.resizeOwned(7);
        for (int i = 0; i < 7; ++i)
            valuesd0[i] = 0;
        current = 0;
        unknownc0 = 1;
        links.resizeOwned(1);
        unknown110 = 3;
        shortest = 0.999f;
        longest = 0.9f;
        softness = 0.05f;
        unknown120 = 0.935f;
        unknown124 = 0.995f;
    }

    /* slot 1, FUN_01401180 (leaf_01401180.cpp): key 1's rotation turned by
     * frame60's, then the keys taken relative as toLocal does, keys 2 to 6
     * each to the one before, key 0 to key 1 and key 1 to frame60 */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01432050 (leaf_01432050.cpp; one body for seven vtables):
     * frame `index` of the keys' sets posed under a frame */
    virtual void FUN_01432050(const Frame016c1128 &under, int index);
    virtual void slot4(); /* derived name; not traced */

  protected:
    int unknown9c;                     /* +0x9c: in the base's tail padding */
    int unknowna0;                     /* +0xa0 */
    Array01343a80<Link01078df0> links; /* +0xa8: one */
    int unknownc0;                     /* +0xc0: 1 from the constructor */
    int current;                       /* +0xc4: the current link */
    float scale;                       /* +0xc8 */
    float unknowncc;                   /* +0xcc: 1.0 from the constructor */
    Array01343a80<int> valuesd0;       /* +0xd0: seven, cleared */
    int unknowne8;                     /* +0xe8: 0 from the constructor */
    Frame016c1128 framef0;             /* +0xf0 */
    int unknown110;                    /* +0x110: 3 from the constructor */
    float shortest;                    /* +0x114 */
    float longest;                     /* +0x118 */
    float softness;                    /* +0x11c */
    float unknown120;                  /* +0x120 */
    float unknown124;                  /* +0x124 */
};

/* derived names: the class whose vtable is at 0x16d57d0 (four slots: slot 0
 * 0x1404b20 and slot 3 0x1404cc0 its own; stored by FUN_01078df0), over
 * Object016d56e8: the member at +0x1420 of Object016c1280. Its destructor is
 * held inlined: the blocks at +0x138 and +0x118, then the part's. Built in
 * line by FUN_01078df0 from 0x1079d42: 26 keys, two arrays of 26 (zero and
 * one), four indices and a count. The slots are not traced. */
class Object016d57d0 : public Object016d56e8 /* derived name */
{
  public:
    Object016d57d0()
        : Object016d56e8(26), unknowna0(), unknown114(0), unknown130(0), unknown150(25),
          unknown154(0), unknown158(0)
    {
        /* one vector store ahead of the first resize's (0x1079e4b, 0x1079e53) */
        _mm_store_ps(&axis180.x, _mm_setzero_ps());
        /* the block given back through the owner its header names (resizeOwned): 0x1079e8f, 0x1079f1a */
        values118.resizeOwned(26);
        weights138.resizeOwned(26);
        for (int i = 0; i < 26; ++i) {
            values118[i] = 0;
            weights138[i] = 1.0f;
        }
        starts100[0] = 0;
        starts100[1] = 8;
        starts100[2] = 18;
        starts100[3] = 25;
        unknown110 = 3;
    }

    /* slot 0, FUN_01404b20 (leaf_01404b20.cpp): the frame kept, the first
     * key's frame `unknown114` placed under it kept at +0x160 with its x axis */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    virtual void slot3(); /* derived name; not traced */

  protected:
    void *unknowna0[8]; /* +0xa0: zero from the constructor */
    u8 unknowne0[0x20];
    int starts100[4];                /* +0x100: 0, 8, 18, 25 */
    u8 unknown110;                   /* +0x110: 3 */
    int unknown114;                  /* +0x114: 0 */
    Array01343a80<int> values118;    /* +0x118: 26, cleared */
    void *unknown130;                /* +0x130: null */
    Array01343a80<float> weights138; /* +0x138: 26, one */
    int unknown150;                  /* +0x150: 25 */
    int unknown154;                  /* +0x154: 0 */
    int unknown158;                  /* +0x158: 0 */
    Frame016c1128 frame160;          /* +0x160 */
    Float4A axis180; /* +0x180: zero; slot 0 keeps the x axis of the rotation at +0x170 */
};

/* derived names: a joint's position and rotation, the first cleared and the
 * second the vector at 0x5ad0f80 (func_0108cf60.cpp's VECTOR_W) by the
 * constructor, each one aligned vector store; FUN_013fd250 copies a position
 * in whole (`vmovaps` at 0x13fd28e) and assigns a rotation whole, its
 * address taken before the rotation is built (0x13fd29e, 0x13fd32d) */
extern Vec4 D_5ad0f80;

struct Pair013fb000 { /* derived name */

    Pair013fb000()
    {
        _mm_store_ps(&position.x, _mm_setzero_ps());
        _mm_store_ps(&rotation.x, D_5ad0f80);
    }

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
};

/* derived names: the 0x70-byte element of the array FUN_01078df0 and
 * FUN_013fac20 size: the three joints of a limb and the two lengths between
 * them, cleared by the constructor (one qword store); its resize,
 * FUN_013fb000, is leaf_013fb000.cpp's. FUN_013fd250 sets one from the
 * object's frames, the lengths last (`vmovss [rax+rcx+0x60]` at 0x13fd4fa,
 * `[rax+rcx+0x64]` at 0x13fd557), as FrameTriple011b06a0's */
struct Record013fb000 { /* derived name */

    Record013fb000() : lengths() {}

    Pair013fb000 joints[3]; /* +0x0 */
    float lengths[2];       /* +0x60 */
};

/* derived name: func_0108cf60.cpp's frame entry (tlg_game_frames013fb310.h):
 * one element type per file, as the base holds one resize of them per file
 * (FUN_013fb310, instantiated there) */
struct FrameEntry0108cf60 : FrameEntry013fb310 { /* derived name */
};

/* derived name: this file's frame set (tlg_game_frames013fb310.h); its
 * constructor FUN_013fa8d0 is defined in func_0108cf60.cpp */
struct FrameSet0108cf60 : FrameSet013fa8d0 { /* derived name */
    FrameSet0108cf60();
};

/* derived names: the class whose vtable is at 0x16d5760 (twelve slots: the
 * next vtable starts at 0x16d57d0), over Object016d56e8, its data ending at
 * +0x11c (the class over it in Object016c1280 has its fields from +0x128). Its
 * constructor is FUN_013fb0e0 (func_0108cf60.cpp), which ends in slot 10; its
 * destructor FUN_013fb5f0 is not virtual (no slot holds it). The slots are
 * not traced. */
class Object016d5760 : public Object016d56e8 /* derived name */
{
  public:
    Object016d5760();
    ~Object016d5760();

    /* the current record set from the rest pose of the side
     * (func_0108cf60.cpp): FUN_01459de0's body */
    void FUN_013fc200(int side);

    /* FUN_01400700 (func_0108cf60.cpp; FUN_01088040 calls it at
     * 0x108c5e5 and 0x108ca45): the keys' frames set from the current entry's, the two
     * middle keys' rotations solved by FUN_00f53f00 and each key's position
     * the one before it moved along its x axis by the length between them */
    void FUN_01400700();

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_0108cf60.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    /* slot 4, FUN_01402640 (func_0108cf60.cpp): the entry's third frame
     * reached toward a target, handed back */
    virtual Frame016c1128 slot4(const Frame016c1128 &target); /* derived name */
    /* slot 5, FUN_01402e30 (func_0108cf60.cpp): the entry's second frame
     * drawn toward a target and the first two joints turned after it */
    virtual void slot5(const Frame016c1128 &target); /* derived name */
    /* slot 6 (FUN_01403470, func_0108cf60.cpp): FUN_014622f0's body over
     * this class's entries */
    virtual void FUN_01403470(const Frame016c1128 &target, const Frame016c1128 &next);
    /* slot 7, FUN_013ff4e0 (func_0108cf60.cpp): the entry's middle frames
     * swung and stretched so that its last frame meets the target */
    virtual void slot7(const Frame016c1128 &target); /* derived name */
    virtual void slot8();                            /* derived name; not traced */
    /* slot 9, FUN_01403660: the frame between two about a pivot,
     * FUN_01401a00's body with unknown114 and unknown118 as its two factors
     * (written beside slot 5 in its file since round 1942C) */
    virtual Frame016c1128 slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot10(); /* derived name; the constructor's last call */
    /* slot 11, FUN_01403bc0 (leaf_01403bc0.cpp): the current entry's last
     * frame's twist about its x axis held to the angles at +0x11c and
     * +0x120 */
    virtual void slot11(); /* derived name */

  protected:
    int unknown9c;         /* +0x9c: in the part's tail padding; set by slot 3 */
    Frame016c1128 framea0; /* +0xa0 */
    int unknownc0;         /* +0xc0: 0 from the constructor */
    int unknownc4;         /* +0xc4: 0 from the constructor */
    Array01343a80<FrameEntry0108cf60> entries; /* +0xc8: two (FUN_013fb310) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108;              /* +0x108: 0 from the constructor */
    float
        unknown10c[2]; /* +0x10c: zeros from the constructor; a distance and a sum of the lengths */
    float unknown114;  /* +0x114: 0.25 from the constructor */
    float unknown118;  /* +0x118: 0.35 from the constructor */
    /* +0x11c, +0x120: the twist (degrees) slot 11 starts to ease at and the
     * one it eases toward (`vmovss xmm3, [r15+0x11c]` at 0x1403d91, `[r15+0x120]`
     * at 0x1403dd6); in the tail padding the class over it builds on (its
     * fields from +0x128); not set by the constructor */
    float twistStart; /* derived name */
    float twistEnd;   /* derived name */
};

/* derived names: the class whose vtable is at 0x16d5710 (eight slots),
 * over Object016d56e8, 0x120 bytes (the class over it in Object016c1280 has
 * its fields from +0x128). Its constructor is FUN_013fac20
 * (func_0108cf60.cpp), which ends in slot 6; its destructor FUN_013fb820 is
 * not virtual (no slot holds it). The slots are not traced. */
class Object016d5710 : public Object016d56e8 /* derived name */
{
  public:
    Object016d5710();
    ~Object016d5710();

    /* the current record set from the rest pose of the side
     * (func_0108cf60.cpp): FUN_01459630's body */
    void FUN_013fba50(int side);

    /* FUN_013fd250 (leaf_013fd250.cpp): the current record's limb set from
     * the frames (called by FUN_0107b510 at 0x107c0aa and 0x107c25b) */
    void FUN_013fd250(); /* derived name */

    /* slot 3: the model kept at +0x8 and the int at +0x9c (FUN_014328e0,
     * leaf_014328e0.cpp, holds the body); the key function, defined in
     * func_0108cf60.cpp with the constructor */
    virtual void FUN_014328e0(FadeModel013d4610 *model, int value);
    virtual void slot4(); /* derived name; not traced */
    /* slot 5, FUN_01401a00 (func_0108cf60.cpp): the frame between two about a pivot,
     * unknown110[2] and unknown110[3] its two factors */
    virtual Frame016c1128 slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                const Float4A &pivot); /* derived name */
    virtual void slot6(); /* derived name; the constructor's last call */
    virtual void slot7(); /* derived name; not traced */

  protected:
    int unknown9c;                           /* +0x9c: in the base's tail padding; 0 */
    Frame016c1128 framea0;                   /* +0xa0 */
    int unknownc0;                           /* +0xc0: 0 from the constructor */
    int unknownc4;                           /* +0xc4: 0 from the constructor */
    Array01343a80<Record013fb000> recordsc8; /* +0xc8: two (FUN_013fb000) */
    int unknowne0;                 /* +0xe0: 2 from the constructor (one qword store with +0xe4) */
    int unknowne4;                 /* +0xe4: 0 from the constructor; the current record */
    int unknowne8;                 /* +0xe8: 1 from the constructor */
    Array01343a80<float> valuesf0; /* +0xf0: five, cleared */
    float unknown108[2];           /* +0x108: zeros from the constructor; two sums of the lengths */
    float unknown110[4];           /* +0x110: 0.98, 0.992, 0.25, 0.35 */
};

/* derived names: the class whose vtable is at 0x16d5668 (seven slots: slot 3
 * is FUN_01404480 and slot 4 FUN_01404660, VectorPoser01404660's view of it
 * in tlg_game_frames013fb310.h; its constructor FUN_013fb410 is in func_0108cf60.cpp), over Object016d56e8, ending with a vector
 * set per pose, five zero vectors, a vector of ones and four frames. The
 * slots are not traced. */
class Object016d5668 : public Object016d56e8 /* derived name */
{
  public:
    Object016d5668();

    /* slot 3, FUN_01404480 (func_0108cf60.cpp): the class's key function, so
     * that file emits the vtable */
    virtual void slot3(FadeModel013d4610 *model, int value, unsigned frames); /* derived name */
    /* slot 1, FUN_01404020 (leaf_01404020.cpp): toLocal over the keys'
     * sizes at +0xb8, declared after the key function */
    virtual void toLocal(int index); /* derived name */
    /* slot 4, FUN_01404660 (func_0108cf60.cpp): the frame of each of the five
     * poses' frame sets and the vector of its vector set take the model's
     * pose */
    virtual void slot4(int frame); /* derived name */
    virtual void slot5();          /* derived name; not traced */
    /* slot 6, FUN_014047f0 (func_0108cf60.cpp): the frame of each of the five
     * poses' frame sets the one between two of its frames at a fraction, and
     * the vector of its vector set the same mix of the two */
    virtual void slot6(int frame, int from, int to, float fraction); /* derived name */

  private:
    int unknown9c;                               /* +0x9c: in the base's tail padding */
    Array01343a80<VectorSet01404660> vectorSets; /* +0xa0: five */
    Array01343a80<ZeroVector013ef6b0> vectorsb8; /* +0xb8: five */
    Vec4 unknownd0;                              /* +0xd0: ones */
    Frame016c1128 framese0[4];                   /* +0xe0 */
};

/* derived names: the class whose vtable is at 0x16d6178 (three slots; the
 * row of config/vtables.derived.base.txt names it), stored by its
 * constructor FUN_01446a80 (func_01174d00.cpp) and by FUN_01166b80 and
 * FUN_01167470: Object016d56e8's slots, 0x13e7660, 0x1448040 and 0x1af750. */
class Object016d6178 /* derived name */
{
  public:
    /* FUN_01446a80: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d6178(unsigned count);

    /* slot 0, the class's key function: defined in func_01174d00.cpp with
     * the constructor (FUN_013e7660's body; not a row) */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01448040 (leaf_01448040.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2, not written */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: one for each key, cleared */
    unsigned count;              /* +0x98: the number of keys */
};

/* derived names: the class whose vtable is at 0x16d6130 (seven slots: slot 1
 * 0x14482e0, slot 3 0x1448740, slot 4 0x1447300, slot 6 0x1448aa0 its own),
 * Object016d5668's shape (func_0108cf60.cpp) over Object016d6178: an int in
 * the base's tail padding at +0x9c, a vector set per pose, five zero vectors,
 * a vector of ones and four frames. Slot 3, FUN_01448740, is defined out of
 * line in func_01174d00.cpp, the class's key function, so that unit emits the
 * vtable that Object01446550's merges with. The other slots are not traced. */
class Object016d6130 : public Object016d6178 /* derived name */
{
  public:
    Object016d6130();

    virtual void FUN_01448740(FadeModel013d4610 *model, int value, unsigned count);
    /* slot 1, FUN_014482e0 (leaf_014482e0.cpp): Object016d5668's toLocal
     * (leaf_01404020.cpp) over this class's keys, declared after the key
     * function */
    virtual void toLocal(int index); /* derived name */
    /* the frame of each of the five poses' frame sets and the vector of its
     * vector set take the model's pose (FUN_01404660's shape) */
    virtual void FUN_01447300(int frame);
    virtual void slot5(); /* derived name; not traced */
    /* the frame of each of the five poses' frame sets the one between two
     * of its frames at a fraction, and the vector of its vector set the
     * same mix of the two (func_01174d00.cpp) */
    virtual void FUN_01448aa0(int frame, int from, int to, float fraction);

  private:
    int unknown9c;                               /* +0x9c: in the base's tail padding */
    Array01343a80<VectorSet01404660> vectorSets; /* +0xa0: five */
    Array01343a80<ZeroVector013ef6b0> vectorsb8; /* +0xb8: five */
    Vec4 unknownd0;                              /* +0xd0: ones */
    Frame016c1128 framese0[4];                   /* +0xe0 */
};

/* the vector sets' array made five long through its resize (FUN_0108d540),
 * the zero vectors' in line (FUN_013fb410's body over Object016d6178), its
 * block reallocated through the owner its header names (FUN_01446550:
 * `movzx ecx, byte [rsi-0x10]; xor edi, edi; cmp ecx, 0xa; jne` at
 * 0x14466dd) */
inline Object016d6130::Object016d6130()
    : Object016d6178(5), unknown9c(0), unknownd0(_mm_set1_ps(1.0f))
{
    vectorSets.resize(5);
    vectorsb8.resizeOwned(5);
}

/* derived names: built by FUN_01446550 (called by FUN_01166b80, two of them
 * at +0x790 of Object016c17c0): over Object016d6130, four ints made -1 and
 * four frame sets, each made three frames long. No virtual of its own: its
 * vtable is the same constant as Object016d6130's, which the link stage
 * merges (FUN_01446550 stores 0x16d6140 twice, `mov [r12], r15` at 0x1446575
 * and 0x1446763; FUN_01167470 too, at 0x1167930 and 0x11679e8). */
class Object01446550 : public Object016d6130 /* derived name */
{
  public:
    Object01446550();

    void FUN_01447490(); /* derived name */

    /* derived names: a frame of one of the first set's poses, and of one of
     * the second set's joints (FUN_01448dd0, a function of the unit's own,
     * reads both through the object) */
    const Frame016c1128 &poseFrame(int pose, int frame) const
    {
        return sets28.at(pose).frames.at(frame);
    }

    Frame016c1128 &jointFrame(int joint, int frame)
    {
        return sets170.at(joint).frames.at(frame);
    }

  private:
    int unknown160[4];                       /* +0x160: -1 */
    Array01343a80<FrameSet00fda5c0> sets170; /* +0x170: four (FUN_013e71b0) */
};

#endif
