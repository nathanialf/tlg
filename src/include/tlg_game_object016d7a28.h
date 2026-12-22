/* src/include/tlg_game_object016d7a28.h: the polymorphic members of the
 * classes whose destructors are 0x1281820, 0x10351b0 and 0x1016ab0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D7A28_H
#define TLG_GAME_OBJECT016D7A28_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_object0140ccc0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d7eb0.h"

/* derived names: the member whose complete destructor is 0x13f4200 (its row
 * named for it, D15): at +0xe0 of the classes below. Not polymorphic; not
 * written, and its fields are not traced. */
class Object013f4200 /* derived name */
{
  public:
    ~Object013f4200();

  private:
    u8 unknown0[0x450];
};

/* derived names: the class whose vtable is at 0x16d7a28
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_01486d60, FUN_001af750), no destructor among them, the fields of
 * Object016d7eb0 (tlg_game_object016d7eb0.h). Its destructor is inlined in
 * FUN_01281820 (the vtable kept in r12). The slots are not written; the rest
 * is not traced. */
class Object016d7a28 /* derived name */
{
  public:
    /* FUN_014854f0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d7a28(unsigned count);

    /* slot 0 (FUN_013e7660's body, leaf_013e7660.cpp): the frame kept at +0x60 */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01486d60 (leaf_01486d60.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (FUN_013e63b0's copies) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
    int unknown9c;  /* +0x9c: set by slot 3 */
};

/* derived names: the class over it whose vtable is at 0x16d7a50
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_01487000), slot 3
 * too (FUN_014873b0). Its destructor, inlined in FUN_01281820 (the member at
 * +0xc40), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d7a50 : public Object016d7a28 /* derived name */
{
  public:
    /* slot 1, FUN_01487000 (leaf_01487000.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the six keys'
     * frames made relative, keys 5 to 2 each to the one before, key 0 to
     * key 1 and key 1 to frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_0128dc30.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_014873b0(FadeModel013d4610 *model, unsigned frames, int value9c, int valuea0);
    /* slot 4, FUN_01487570 (leaf_01487570.cpp): the lengths of the six keys'
     * positions in frame `index` of their sets, then the keys placed: key 1
     * under frame60, keys 2 to 5 each under the one before, key 0 under
     * key 1 */
    virtual void toWorld(int index); /* derived name */

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    u8 unknowna4[0x4];
    OwnedBlock05943280 blocka8; /* +0xa8: two frames, the third key's and the last's */

    /* derived name: the block's frames, set by slot 4 */
    Frame016c1128 *ends() const
    {
        return static_cast<Frame016c1128 *>(blocka8.get());
    }

    /* derived name: the last key's frame, handed back by value (slot 4 keeps
     * the copy's rotation on its stack, 0x1487b77's `vmovaps [rsp+0x60]`) */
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

/* derived names: the class whose vtable is at 0x16d7a88
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_01486be0): its destructor, inlined in FUN_01281820 (the
 * member at +0x250), stores the vtable and destroys the parts at +0x530
 * (FUN_013e8670) and +0xe0 (FUN_013f4200). The slots are not written; the
 * rest is not traced. */
class Object016d7a88 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0; not traced */
    virtual void FUN_013e84b0(); /* slot 1; not traced */
    virtual void FUN_001af750(); /* slot 2; not traced */
    virtual void FUN_01486be0(); /* slot 3; not traced */

  private:
    u8 unknown8[0xd8];
    Object013f4200 parte0;  /* +0xe0 */
    Object013e8670 part530; /* +0x530 */
};

/* derived names: the class whose vtable is at 0x16d5498
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_013f5820, FUN_001af750), no destructor among them, the fields of
 * Object016d7eb0 (tlg_game_object016d7eb0.h). Its destructor is inlined in
 * FUN_010351b0 (the vtable kept in r12). The slots are not written; the rest
 * is not traced. */
class Object016d5498 /* derived name */
{
  public:
    /* FUN_013f3ee0: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d5498(unsigned count);

    /* slot 0 (FUN_013e7660's body, leaf_013e7660.cpp): the frame kept at +0x60 */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_013f5820 (leaf_013f5820.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (FUN_013e63b0's copies) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
    int unknown9c;  /* +0x9c: set by slot 3 */
};

/* derived names: the class over it whose vtable is at 0x16d54c0
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_013f5ac0), slot 3
 * too (FUN_013f5e70). Its destructor, inlined in FUN_010351b0 (the member at
 * +0xc60), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d54c0 : public Object016d5498 /* derived name */
{
  public:
    /* slot 1, FUN_013f5ac0 (leaf_013f5ac0.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the six keys'
     * frames made relative, keys 5 to 2 each to the one before, key 0 to
     * key 1 and key 1 to frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_01046bb0.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_013f5e70(FadeModel013d4610 *model, unsigned frames, int value9c, int valuea0);
    /* slot 4, FUN_013f6030 (leaf_013f6030.cpp): the lengths of the six keys'
     * positions in frame `index` of their sets, then the keys placed: key 1
     * under frame60, keys 2 to 5 each under the one before, key 0 under
     * key 1 */
    virtual void toWorld(int index); /* derived name */

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    u8 unknowna4[0x4];
    OwnedBlock05943280 blocka8; /* +0xa8: two frames, the third key's and the last's */

    /* derived name: the block's frames, set by slot 4 */
    Frame016c1128 *ends() const
    {
        return static_cast<Frame016c1128 *>(blocka8.get());
    }

    /* derived name: the last key's frame, handed back by value (slot 4 keeps
     * the copy's rotation on its stack, 0x13f6637's `vmovaps [rsp+0x60]`) */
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

/* derived names: the class whose vtable is at 0x16d54f8
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_013f56a0): its destructor, inlined in FUN_010351b0 (the
 * member at +0x270), stores the vtable and destroys the parts at +0x530
 * (FUN_013e8670) and +0xe0 (FUN_013f4200). The slots are not written; the
 * rest is not traced. */
class Object016d54f8 /* derived name */
{
  public:
    virtual void FUN_013e8390(); /* slot 0; not traced */
    virtual void FUN_013e84b0(); /* slot 1; not traced */
    virtual void FUN_001af750(); /* slot 2; not traced */
    virtual void FUN_013f56a0(); /* slot 3; not traced */

  private:
    u8 unknown8[0xd8];
    Object013f4200 parte0;  /* +0xe0 */
    Object013e8670 part530; /* +0x530 */
};

/* derived names: the class whose vtable is at 0x16d52c8
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_013f0120, FUN_001af750), no destructor among them, the fields of
 * Object016d7eb0 (tlg_game_object016d7eb0.h). Its destructor is inlined in
 * FUN_01016ab0 (the vtable kept in r12). The slots are not written; the rest
 * is not traced. */
class Object016d52c8 /* derived name */
{
  public:
    /* FUN_013ef390: each array made one element for each key, then every key
     * cleared (the file's own VECTOR_W) */
    explicit Object016d52c8(unsigned count);

    /* slot 0 (FUN_013e7660's body, leaf_013e7660.cpp): the frame kept at +0x60 */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_013f0120 (leaf_013f0120.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (FUN_013e63b0's copies) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
    int unknown9c;  /* +0x9c: set by slot 3 */
};

/* derived names: the class over it whose vtable is at 0x16d52f0
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_013f03c0), slot 3
 * too (FUN_013f0770). Its destructor, inlined in FUN_01016ab0 (the member at
 * +0x2b0), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d52f0 : public Object016d52c8 /* derived name */
{
  public:
    /* slot 1, FUN_013f03c0 (leaf_013f03c0.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the six keys'
     * frames made relative, keys 5 to 2 each to the one before, key 0 to
     * key 1 and key 1 to frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_0101dcc0.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_013f0770(FadeModel013d4610 *model, unsigned frames, int value9c, int valuea0);
    /* slot 4, FUN_013f0930 (leaf_013f0930.cpp): the lengths of the six keys'
     * positions in frame `index` of their sets, then the keys placed: key 1
     * under frame60, keys 2 to 5 each under the one before, key 0 under
     * key 1 */
    virtual void toWorld(int index); /* derived name */

  private:
    int unknowna0; /* +0xa0: set by slot 3 */
    u8 unknowna4[0x4];
    OwnedBlock05943280 blocka8; /* +0xa8: two frames, the third key's and the last's */

    /* derived name: the block's frames, set by slot 4 */
    Frame016c1128 *ends() const
    {
        return static_cast<Frame016c1128 *>(blocka8.get());
    }

    /* derived name: the last key's frame, handed back by value (slot 4 keeps
     * the copy's rotation on its stack, 0x13f0f37's `vmovaps [rsp+0x60]`) */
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

/* derived names: the class over Object016d52c8 whose vtable is at 0x16d5288
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_013f0fa0). The rest is not traced. */
class Object016d5288 : public Object016d52c8 /* derived name */
{
  public:
    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_0101dcc0.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_013f0fa0(FadeModel013d4610 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);
    /* slot 4, FUN_013ef880 (leaf_013ef880.cpp): the lengths of the keys' positions
     * in frame `index` of their sets, then the keys placed, the first under
     * frame60 and each other under the one before; then the frames at +0xb0:
     * the second the first key's position turned toward the third key's
     * (FUN_0101e490), the third and the fourth those keys' own */
    virtual void toWorld(int index); /* derived name */

    /* FUN_013efd30 (func_0101dcc0.cpp; called by FUN_01017500): FUN_013e63b0's copy
     * (Object016d4c68, tlg_game_object016d4d28.h), the same bytes */
    void FUN_013efd30();

  protected:
    /* derived name: Object016d4c68's layKey, in line three times in FUN_013efd30 */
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

  private:
    int unknowna0;             /* +0xa0: set by slot 3 */
    int unknowna4;             /* +0xa4: set by slot 3 */
    Frame016c1128 framesb0[4]; /* +0xb0: as Object016d4c68's */
    float reach130;            /* +0x130: the first key's distance to the third */
    int unknown134;            /* +0x134 */
};

/* derived names: the class over Object016d5498 whose vtable is at 0x16d5458
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_013f66a0). The rest is not traced. */
class Object016d5458 : public Object016d5498 /* derived name */
{
  public:
    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_01046bb0.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_013f66a0(FadeModel013d4610 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);
    /* slot 4, FUN_013f44a0 (leaf_013f44a0.cpp): the lengths of the keys' positions
     * in frame `index` of their sets, then the keys placed, the first under
     * frame60 and each other under the one before; then the frames at +0xb0:
     * the second the first key's position turned toward the third key's
     * (FUN_01047730), the third and the fourth those keys' own */
    virtual void toWorld(int index); /* derived name */

    /* FUN_013f51e0 (func_01046bb0.cpp; called by FUN_01035ba0 and FUN_01039fe0): FUN_013e63b0's copy
     * (Object016d4c68, tlg_game_object016d4d28.h), the same bytes */
    void FUN_013f51e0();

  protected:
    /* derived name: Object016d4c68's layKey, in line three times in FUN_013f51e0 */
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

  private:
    int unknowna0;             /* +0xa0: set by slot 3 */
    int unknowna4;             /* +0xa4: set by slot 3 */
    Frame016c1128 framesb0[4]; /* +0xb0: as Object016d4c68's */
    float reach130;            /* +0x130: the first key's distance to the third */
    int unknown134;            /* +0x134 */
};

/* derived names: the class over Object016d7a28 whose vtable is at 0x16d79e8
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_01487be0). The rest is not traced. */
class Object016d79e8 : public Object016d7a28 /* derived name */
{
  public:
    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_0128dc30.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_01487be0(FadeModel013d4610 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);
    /* slot 4, FUN_01485940 (leaf_01485940.cpp): the lengths of the keys' positions
     * in frame `index` of their sets, then the keys placed, the first under
     * frame60 and each other under the one before; then the frames at +0xb0:
     * the second the first key's position turned toward the third key's
     * (FUN_0128e690), the third and the fourth those keys' own */
    virtual void toWorld(int index); /* derived name */

    /* FUN_01486680 (func_0128dc30.cpp; called by FUN_01282210): FUN_013e63b0's copy
     * (Object016d4c68, tlg_game_object016d4d28.h), the same bytes */
    void FUN_01486680();

  protected:
    /* derived name: Object016d4c68's layKey, in line three times in FUN_01486680 */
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

  private:
    int unknowna0;             /* +0xa0: set by slot 3 */
    int unknowna4;             /* +0xa4: set by slot 3 */
    Frame016c1128 framesb0[4]; /* +0xb0: as Object016d4c68's */
    float reach130;            /* +0x130: the first key's distance to the third */
    int unknown134;            /* +0x134 */
};

#endif
