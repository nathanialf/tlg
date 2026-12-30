/* src/include/tlg_game_object016d7a28.h: the polymorphic members of the
 * classes whose destructors are 0x1281820, 0x10351b0 and 0x1016ab0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D7A28_H
#define TLG_GAME_OBJECT016D7A28_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_object0140ccc0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d7eb0.h"

class Object016c0ed8; /* tlg_game_object016c0ed8.h */
class Object016c2e58;
class Track016d7a88;

/* derived names: the list of tlg_game_object013cf780.h with its own six
 * records at +0x30, as Object013e8670's four (tlg_game_object0140ccc0.h): its
 * constructor is in line in FUN_01280e30 (+0x330) and FUN_01034670 (+0x350).
 * The complete destructor is 0x13f4200 (its row named for it, D15): a loop
 * over an array of six (leaf_013f4200.cpp). */
class Object013f4200 : public Object013cf780 /* derived name */
{
  public:
    Object013f4200()
    {
        count = 6;
        capacity = 6;
        items = members30;
        unknown10 = -1;
        unknown14 = -1;
        unknown20 = 0;
    }

    ~Object013f4200();

  private:
    Member013455b0 members30[6]; /* +0x30 */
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

    /* derived name: the frames kept for a key (FUN_01485df0) */
    Frame016c1128 &kept(int key, int index)
    {
        return sets28.at(key).frames.at(index);
    }

    /* slot 0 (FUN_013e7660's body, leaf_013e7660.cpp): the frame kept at +0x60 */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_01486d60 (leaf_01486d60.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    /* slot 2: a drawing, empty in this build: a colour, whether, a size (0x128753b) */
    virtual void FUN_001af750(const Float4A &colour, int isDrawn, float size);

    /* derived names, as Object016d5498's: the number of keys (0x12879cf), the bones' block
     * (0x12879fb) */
    unsigned size() const
    {
        return count;
    }

    const u32 *bones() const
    {
        return values10.begin();
    }

    /* derived names, as Object016d5498's: a key's bone (0x1288e5f; read at 0x12892b2) */
    void setBone(int key, int bone)
    {
        values10.at(key) = bone;
    }

    int bone(int key) const
    {
        return values10.at(key);
    }

    /* derived name: the instance whose poses the keys are laid in (0x128752d, 0x12876ad) */
    Object016c2e58 *posed() const
    {
        return model;
    }

  protected:
    Object016c2e58 *model;                  /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (FUN_013e63b0's copies) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: the class over it whose vtable is at 0x16d7a50
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_01487000), slot 3
 * too (FUN_014873b0), slot 4 (FUN_01487570). Its destructor, inlined in FUN_01281820 (the
 * member at +0xc40), stores that vtable and releases the block at +0xa8 before
 * its base's. The rest is not traced. */
class Object016d7a50 : public Object016d7a28 /* derived name */
{
  public:
    /* in line in FUN_01280e30 with six keys: the two frames made, the frame
     * at +0x60 assigned anew (Object016d52f0's) */
    explicit Object016d7a50(unsigned count) : Object016d7a28(count), unknown9c(0), unknowna0(0)
    {
        framesa8.resize(2);
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    }

    /* slot 1, FUN_01487000 (leaf_01487000.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the six keys'
     * frames made relative, keys 5 to 2 each to the one before, key 0 to
     * key 1 and key 1 to frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_0128dc30.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_014873b0(Object016c2e58 *model, unsigned frames, int value9c, int valuea0);

    /* derived name: the frame of each set the model's poses are kept in (0x1289285) */
    int keptIndex() const
    {
        return unknowna0;
    }

    /* slot 4, FUN_01487570 (leaf_01487570.cpp): the lengths of the six keys'
     * positions in frame `index` of their sets, then the keys placed: key 1
     * under frame60, keys 2 to 5 each under the one before, key 0 under
     * key 1 */
    virtual void toWorld(int index); /* derived name */

  private:
    int unknown9c; /* +0x9c: in the base's tail padding; 0 from the constructor, set by slot 3 */
    int unknowna0; /* +0xa0: 0 from the constructor, set by slot 3 */
    /* +0xa8: two from the constructor: the third key's and the last's */
    Array01343a80<Frame016c1128> framesa8;

    /* derived name: the two frames, set by slot 4 */
    Frame016c1128 *ends()
    {
        return framesa8.begin();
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

/* derived names: the member FUN_01280e30 builds at +0xc40: the class over
 * Object016d7a50 whose vtable is at 0x16d79a8 (config/vtables.derived.base.txt),
 * with a slot 5 of its own (FUN_01485810, func_0128dc30.cpp) and its fields */
class Object016d79a8 : public Object016d7a50 /* derived name */
{
  public:
    Object016d79a8() : Object016d7a50(6), unknownc8(0), unknownd0(0)
    {
        unknowne0.floats() = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    /* slot 5: each bone takes its pose from the model; the body is a function
     * of func_0128dc30.cpp */
    virtual void FUN_01485810();

    /* FUN_014868f0 (leaf_014868f0.cpp; called twice by FUN_01282210, 0x128704e and 0x1287056) */
    void FUN_014868f0(); /* derived name */

    /* +0xc0: not set by the constructor; the track at +0x250, set by FUN_01287fd0 (0x1288daa) */
    Track016d7a88 *owner;
    /* +0xc8, +0xd0: null from the constructor, both set by FUN_01287fd0 (0x1289266, 0x128926d): the
     * records FUN_014868f0 measures, the one at rest and the one posed */
    FrameRecord013ef6b0 *unknownc8;
    FrameRecord013ef6b0 *unknownd0;

  private:
    friend class Object016c2e58; /* its member, whose keys FUN_01282210 places */

    /* derived name: its two keys settled and kept (func_0128dc30.cpp; 0x1286f58 to 0x12873a9) */
    void settleKeys();

    Vector4Loop unknowne0; /* +0xe0: zero from the constructor; walked by FUN_0128e2b0 */
};

/* derived names: the fading track whose vtable is at 0x16d7a88
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_01486be0): Object016d74b8's fields and constructor
 * (tlg_game_object016c2520.h) */
class Object016d7a88 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d7a88()
        : owner(0), control(0), unknown18(0), unknown40(), unknown50(), value(0.0f), time(0.0f),
          duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade (leaf_01486be0.cpp) */
    virtual void FUN_01486be0();

    const Object016c2e58 *instance() const /* derived name (0x128d010) */
    {
        return owner;
    }

    int isRestarted() const /* derived name (0x128d9e3) */
    {
        return restarted;
    }

    float step() const /* derived name (0x128da91, 0x128dac7) */
    {
        return control->step;
    }

    float share60() const /* derived name: Object016d54f8's, read by FUN_014868f0 */
    {
        return value;
    }

  protected:
    /* +0x8: null from the constructor; the object the track is a member of: FUN_01282210 reads its
     * _disp_param_2d there (0x1282765) */
    Object016c2e58 *owner;
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int unknown18;                /* +0x18: zero from the constructor */
    Frame016c1128 frame20;        /* +0x20: handed to the pose's slot 0 (0x1286cfb) */
    u8 unknown40[0x10];           /* +0x40: zero from the constructor */
    float unknown50[4];           /* +0x50: zero from the constructor; a normal (0x12838b9) */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 from the constructor */
    int restarted;                /* +0x6c */
};

/* derived names: two words copied as one, from the model's record into its track (0x1282252,
 * 0x1282259) */
struct WalkKinds01282252 { /* derived name */

    WalkKinds01282252(int kind_, int unknown4_) : kind(kind_), unknown4(unknown4_) {}

    int kind;     /* +0x0: the track's kind */
    int unknown4; /* +0x4: not traced */
};

/* derived names: the member FUN_01280e30 builds at +0x250: a class over
 * Object016d7a88 that adds no slot (its vtable's constant, merged, stored
 * again after the part's fields) and what the foot's steps keep: two lists
 * whose destructors FUN_01281820 calls (FUN_013e8670, FUN_013f4200), last first.
 * The fields' types are FUN_01282210's reads. */
class Track016d7a88 : public Object016d7a88 /* derived name */
{
  public:
    const Float4A &offset() const /* derived name (0x128da7d) */
    {
        return unknownc0;
    }

    float scale80() const /* derived name: Track016d54f8's, read by FUN_014868f0 */
    {
        return unknown80;
    }

    /* compared with 4 by FUN_0128d040 (0x128da42) */
    int kind() const /* derived name */
    {
        return kinds.kind;
    }

    /* derived names: Track016d54f8's two bodies: how quickly a foot is walked to its place
     * (0x128da3a to 0x128da79) */
    float speed(int quickKind) const /* derived name */
    {
        const float mixed = (1.0f - share()) * 8.0f + share() * 10.0f;
        return kind() == quickKind ? 10.0f : mixed;
    }

    float speedFor(int isLimited, int quickKind) const /* derived name */
    {
        const float own = speed(quickKind);
        if (!isLimited)
            return 10.0f;
        return own;
    }

    /* derived names: Track016d54f8's two shares: its own (0x1485e34) and the one kept for the
     * other of the track's two sides (0x1485e1d to 0x1485e3c) */
    float share() const
    {
        return unknownd0;
    }

    float shareBeside(int side) const
    {
        return unknownd4[side == 0];
    }

    Track016d7a88()
        : unknown70(0), kinds(-1, -1), unknown7c(0), unknown80(0.0f), unknown8c(1.0f),
          unknowna0(0.0f, 0.0f, 0.0f, 0.0f), unknownb0(0.0f, 0.0f, 0.0f, 0.0f),
          unknownc0(0.0f, 0.0f, 0.0f, 0.0f)
    {
        unknownd4[0] = unknownd4[1] = 0.0f;
        unknown84[0] = unknown84[1] = 0.0f;
        unknown90[0] = unknown90[1] = 0.0f;
        liste0.unknown10 = -1;
        liste0.unknown14 = 0x410002;
        liste0.unknown20 = 0;
        list530.unknown10 = -1;
        list530.unknown14 = 0x410002;
        list530.unknown20 = 0;
    }

  private:
    friend class Object016c2e58; /* its member, whose fields FUN_01282210 sets */

    /* derived name: one of the shares from +0x80 walked toward its target, set to it where the
     * track starts anew (func_0128dc30.cpp; three sites: 0x1282425, 0x1282485, 0x12824e5) */
    void walkShare(float target, float &share);

    /* derived names: three shares kept together, the track's own and its two sides', walked to one
     * (0x1282612 to 0x1282765) and to three asked for (0x1283aea to 0x1283be5) (func_0128dc30.cpp) */
    void walkSharesToOne();
    void walkSharesTo(float share, float behind, float ahead);

    int unknown70;           /* +0x70: zero from the constructor */
    WalkKinds01282252 kinds; /* +0x74: both -1 from the constructor */
    int unknown7c;           /* +0x7c: zero from the constructor, 0 or 1 */
    float unknown80;         /* +0x80: zero from the constructor */
    float unknown84[2];      /* +0x84: one for each foot (0x1285a99); zero from the constructor */
    float unknown8c;         /* +0x8c: 1.0 from the constructor */
    float unknown90[2];      /* +0x90: one for each foot (0x1285258); zero from the constructor */
    u8 unknown98[0x8];
    Float4A unknowna0;      /* +0xa0: the three vectors zero from the constructor */
    Float4A unknownb0;      /* +0xb0 */
    Float4A unknownc0;      /* +0xc0 */
    float unknownd0;        /* +0xd0: not set by the constructor */
    float unknownd4[2];     /* +0xd4: zero from the constructor; one a side */
    Object013f4200 liste0;  /* +0xe0: six records */
    Object013e8670 list530; /* +0x530: four records */
};

static_assert(sizeof(Track016d7a88) == 0x820, "Track016d7a88: 0x820 bytes");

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

    /* the copy, member by member, in the members' order (FUN_01035ba0, 0x103803c to 0x103838d). The
     * three arrays whose blocks are made in line are made through the owner their header names, null
     * for a header not tagged 10 (`movzx ecx, byte [rsi-0x10]; mov edi, 0; cmp ecx, 0xa; jne` at
     * 0x10380d5, 0x10381bd and 0x1038322, ahead of slot 5 at 0x1038102, 0x10381ea and 0x103834f);
     * the frames' array by the plain copy, a call of FUN_01047b50 (0x103826e). PROVISIONAL with
     * Array01343a80's Owned (tlg_game_array01343a80.h): the two spellings of the one lookup. */
    Object016d5498(const Object016d5498 &other)
        : model(other.model), values10(other.values10, Array01343a80<u32>::Owned()),
          sets28(other.sets28, Array01343a80<FrameSet00fda5c0>::Owned()), frames40(other.frames40),
          frame60(other.frame60), values80(other.values80, Array01343a80<float>::Owned()),
          count(other.count)
    {
    }

    /* derived names, from FUN_01035ba0: a key's bone set (0x10366f2), the frames kept for a key
     * (0x1037218, 0x1038863), the frame before made the frame now for every key (0x103960c), the
     * model whose poses are laid (0x10399a2) */
    void setBone(int key, int bone)
    {
        values10[key] = bone;
    }

    Frame016c1128 &kept(int key, int index)
    {
        return sets28.at(key).frames.at(index);
    }

    void shiftFrames()
    {
        for (unsigned i = 0; i < count; ++i)
            sets28.at(i).frames[0] = sets28.at(i).frames[1];
    }

    unsigned size() const
    {
        return count;
    }

    Object016c0ed8 *posed() const
    {
        return model;
    }

    /* the bone a key stands for (0x1045c63, 0x1045c7e) */
    int bone(int key) /* derived name */
    {
        return values10.at(key);
    }

    /* derived name: the bones' block (0x103999b, 0x1039ad3) */
    const u32 *bones() const
    {
        return values10.begin();
    }

    /* the frame of a key (0x1045def) */
    const Frame016c1128 &frame(int key) /* derived name */
    {
        return frames40[key];
    }

    /* slot 0 (FUN_013e7660's body, leaf_013e7660.cpp): the frame kept at +0x60 */
    virtual void FUN_013e7660(const Frame016c1128 &frame);
    /* slot 1, FUN_013f5820 (leaf_013f5820.cpp): Object016d4d28's toLocal, the
     * same bytes */
    virtual void toLocal(int index); /* derived name */
    /* slot 2: a drawing, empty in this build: a colour, whether, a size (0x10397b0) */
    virtual void FUN_001af750(const Float4A &colour, int isDrawn, float size);

  protected:
    Object016c0ed8 *model;                  /* +0x8: null from the constructor, set by slot 3 */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    /* +0x60, by its alignment: nothing stands at +0x58 (the copy in FUN_01035ba0 goes from the
     * array to this frame, 0x103826e, 0x1038273) */
    Frame016c1128 frame60;
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (FUN_013e63b0's copies) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

/* derived names: the class over it whose vtable is at 0x16d54c0
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_013f5ac0), slot 3
 * too (FUN_013f5e70), slot 4 (FUN_013f6030). Its destructor, inlined in FUN_010351b0 (the
 * member at +0xc60), stores that vtable and releases the block at +0xa8 before
 * its base's. The rest is not traced. */
class Object016d54c0 : public Object016d5498 /* derived name */
{
  public:
    /* in line in FUN_01034670 with six keys: the two frames made, the frame
     * at +0x60 assigned anew (Object016d52f0's) */
    int keptIndex() const /* derived name: the kept frame its rest pose is laid in (0x1036af0) */
    {
        return unknowna0;
    }

    explicit Object016d54c0(unsigned count) : Object016d5498(count), unknown9c(0), unknowna0(0)
    {
        framesa8.resize(2);
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    }

    /* slot 1, FUN_013f5ac0 (leaf_013f5ac0.cpp): key 1's rotation made frame60's
     * turned by the rotation of its frame `unknown9c`, then the six keys'
     * frames made relative, keys 5 to 2 each to the one before, key 0 to
     * key 1 and key 1 to frame60, each stored as frame `index` of its set */
    virtual void toLocal(int index); /* derived name */
    /* slot 3: the model and two values kept, then each key's frame set
     * made `frames` frames long (func_01046bb0.cpp, the unit of the VECTOR_W
     * its frames are built from) */
    virtual void FUN_013f5e70(Object016c0ed8 *model, unsigned frames, int value9c, int valuea0);
    /* slot 4, FUN_013f6030 (leaf_013f6030.cpp): the lengths of the six keys'
     * positions in frame `index` of their sets, then the keys placed: key 1
     * under frame60, keys 2 to 5 each under the one before, key 0 under
     * key 1 */
    virtual void toWorld(int index); /* derived name */

  private:
    int unknown9c; /* +0x9c: in the base's tail padding; 0 from the constructor, set by slot 3 */
    int unknowna0; /* +0xa0: 0 from the constructor, set by slot 3 */
    /* +0xa8: two from the constructor: the third key's and the last's */
    Array01343a80<Frame016c1128> framesa8;

    /* derived name: the two frames, set by slot 4 */
    Frame016c1128 *ends()
    {
        return framesa8.begin();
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

/* derived names: the member FUN_01034670 builds at +0xc60: the class over
 * Object016d54c0 whose vtable is at 0x16d5418 (config/vtables.derived.base.txt),
 * with a slot 5 of its own (FUN_013f4370, func_01046bb0.cpp) and its fields */
class Object016d5418 : public Object016d54c0 /* derived name */
{
  public:
    Object016d5418()
        : Object016d54c0(6), unknownc8(0), unknownd0(0), unknowne0(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    /* slot 5: each bone takes its pose from the model; the body is a function
     * of func_01046bb0.cpp */
    virtual void FUN_013f4370();

    void *owner;     /* +0xc0: not set by the constructor; not traced */
    void *unknownc8; /* +0xc8: null from the constructor; not traced */
    void *unknownd0; /* +0xd0: null from the constructor */

  private:
    Float4A unknowne0; /* +0xe0: zero from the constructor; not traced */
};

/* derived names: the fading track whose vtable is at 0x16d54f8
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_013f56a0): Object016d74b8's fields and constructor
 * (tlg_game_object016c2520.h) */
class Object016d54f8 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d54f8()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade (leaf_013f56a0.cpp) */
    virtual void FUN_013f56a0();

    /* read by FUN_01045bf0 (0x1045ce4, 0x1045e31) and FUN_01045f90 (0x1046958, 0x10469fd) */
    const FadeControl013e7030 *pace() const; /* derived name (0x1039288) */

    float share60() const /* derived name (0x1039c31) */
    {
        return value;
    }

    int bone() const /* derived name (0x1039cd4) */
    {
        return unknown18;
    }

    int isRestarted() const /* derived name */
    {
        return restarted;
    }

    float step() const /* derived name */
    {
        return control->step;
    }

    const Object016c0ed8 *instance() const /* derived name */
    {
        return owner;
    }

  protected:
    /* +0x8: null from the constructor; the object the track is a member of: FUN_01045f90 reads its
     * DisableFlag (0x10468c2, 0x10469b7) and the float at +0x1034 (0x10469cc) */
    Object016c0ed8 *owner;
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int unknown18;                /* +0x18: zero from the constructor */
    Vec4 unknown20;               /* +0x20: zero from the constructor */
    Vec4 unknown30;               /* +0x30: VECTOR_W from the constructor */
    u8 unknown40[0x20];           /* +0x40: zero from the constructor */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 from the constructor */
    int restarted;                /* +0x6c */
};

/* derived names: the member FUN_01034670 builds at +0x270: a class over
 * Object016d54f8 that adds no slot (its vtable's constant, merged, stored
 * again after the part's fields) and what the foot's steps keep: two lists
 * whose destructors FUN_010351b0 calls (FUN_013e8670, FUN_013f4200), last first.
 * The fields' types are FUN_01039fe0's reads. */
class Track016d54f8 : public Object016d54f8 /* derived name */
{
  public:
    /* the rays to cast (+0xe0), filled by the owner (0x103c27b, 0x103c285) */
    Object013f4200 &rays() /* derived name */
    {
        return liste0;
    }

    /* the vector at +0xc0 by reference: FUN_01045f90 reads its y alone, a float in the sum's
     * operand (0x10469ed); the copy whose y FUN_01045bf0 keeps as an integer (0x1045d1c) is that
     * function's own */
    const Float4A &offset() const /* derived name */
    {
        return unknownc0;
    }

    void setOffset(const Float4A &offset) /* derived name (0x1039314, 0x10393aa) */
    {
        unknownc0 = offset;
    }

    float scale80() const /* derived name (0x1039c3a) */
    {
        return unknown80;
    }

    /* compared with 9 by FUN_01045f90 (0x104697c) */
    int kind() const /* derived name */
    {
        return unknown74;
    }

    /* the share of the quicker of two speeds (0x1046986 to 0x10469a6) */
    float share() const /* derived name */
    {
        return unknownd0;
    }

    /* derived name: the share kept for the other of the track's two sides: the index is the test of
     * the side against zero (0x13f497d to 0x13f499c) */
    float shareBeside(int side) const
    {
        return unknownd4[side == 0];
    }

    /* derived names: how quickly a foot is walked to its place: 10 on a track of one kind, else
     * between 8 and 10 by the share; and 10 whatever the track for a foot that is not limited. Two
     * sites, the same reads in the same order, the kind alone another: FUN_01045f90 (0x1046974 to
     * 0x10469b3, the kind 9) and FUN_0128d040 (0x128da3a to 0x128da79, the kind 4). That they are
     * two bodies of the track's is INFERRED from the two sites */
    float speed(int quickKind) const /* derived name */
    {
        const float mixed = (1.0f - share()) * 8.0f + share() * 10.0f;
        return kind() == quickKind ? 10.0f : mixed;
    }

    float speedFor(int isLimited, int quickKind) const /* derived name */
    {
        const float own = speed(quickKind);
        if (!isLimited)
            return 10.0f;
        return own;
    }

    Track016d54f8()
        : unknown70(0), unknown74(-1), unknown78(-1), unknown7c(0), unknown80(0.0f),
          unknown8c(1.0f), unknowna0(0.0f, 0.0f, 0.0f, 0.0f), unknownb0(0.0f, 0.0f, 0.0f, 0.0f),
          unknownc0(0.0f, 0.0f, 0.0f, 0.0f)
    {
        unknownd4[0] = unknownd4[1] = 0.0f;
        unknown84 = unknown88 = 0.0f;
        unknown90 = unknown94 = 0.0f;
        liste0.unknown10 = -1;
        liste0.unknown14 = 0x410002;
        liste0.unknown20 = 0;
        list530.unknown10 = -1;
        list530.unknown14 = 0x410002;
        list530.unknown20 = 0;
    }

  private:
    int unknown70;   /* +0x70: zero from the constructor */
    int unknown74;   /* +0x74: -1 from the constructor */
    int unknown78;   /* +0x78: -1 from the constructor */
    int unknown7c;   /* +0x7c: zero from the constructor, 0 or 1 */
    float unknown80; /* +0x80: zero from the constructor */
    float unknown84; /* +0x84: zero from the constructor */
    float unknown88; /* +0x88: zero from the constructor */
    float unknown8c; /* +0x8c: 1.0 from the constructor */
    float unknown90; /* +0x90: zero from the constructor */
    float unknown94; /* +0x94: zero from the constructor */
    u8 unknown98[0x8];
    Float4A unknowna0;      /* +0xa0: the three vectors zero from the constructor */
    Float4A unknownb0;      /* +0xb0 */
    Float4A unknownc0;      /* +0xc0 */
    float unknownd0;        /* +0xd0: not set by the constructor */
    float unknownd4[2];     /* +0xd4: zero from the constructor; one a side */
    Object013f4200 liste0;  /* +0xe0: six records */
    Object013e8670 list530; /* +0x530: four records */
};

static_assert(sizeof(Track016d54f8) == 0x820, "Track016d54f8: 0x820 bytes");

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
};

/* derived names: the class over it whose vtable is at 0x16d52f0
 * (config/vtables.derived.base.txt): slot 1 its own (FUN_013f03c0), slot 3
 * too (FUN_013f0770). Its destructor, inlined in FUN_01016ab0 (the member at
 * +0x2b0), stores that vtable and releases the block at +0xa8 before its
 * base's. The slots are not written; the rest is not traced. */
class Object016d52f0 : public Object016d52c8 /* derived name */
{
  public:
    /* in line in FUN_01016390 with six keys: the two frames made, the frame
     * at +0x60 assigned anew */
    explicit Object016d52f0(unsigned count) : Object016d52c8(count), unknown9c(0), unknowna0(0)
    {
        framesa8.resize(2);
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    }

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
    int unknown9c; /* +0x9c: in the base's tail padding; 0 from the constructor, set by slot 3 */
    int unknowna0; /* +0xa0: 0 from the constructor, set by slot 3 */
    /* +0xa8: two from the constructor: the third key's and the last's */
    Array01343a80<Frame016c1128> framesa8;

    /* derived name: the two frames, set by slot 4 */
    Frame016c1128 *ends()
    {
        return framesa8.begin();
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

/* derived names: the member FUN_01016390 builds at +0x2b0: a class over
 * Object016d52f0 that adds no slot (its vtable 0x16d52f0's constant, merged,
 * stored again after the part's constructor, 0x101677c) and a pointer
 * (Track016d5eb8's form, tlg_game_object01439e30.h) */
class Track016d52f0 : public Object016d52f0 /* derived name */
{
  public:
    Track016d52f0() : Object016d52f0(6), owner(0) {}

    void *owner; /* +0xc0: null from the constructor, set by FUN_01017500 (0x1017cd4) */
};

/* derived names: the class over Object016d52c8 whose vtable is at 0x16d5288
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_013f0fa0). The rest is not traced. */
class Object016d5288 : public Object016d52c8 /* derived name */
{
  public:
    /* in line twice in FUN_01016390 with four keys: the fields cleared, the
     * frame at +0x60 assigned anew */
    explicit Object016d5288(unsigned count)
        : Object016d52c8(count), unknown9c(0), unknowna0(0), unknowna4(0), reach130(0.0f),
          longestReach(0.0f)
    {
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    }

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
    /* slot 5, FUN_013f1170 (func_0101dcc0.cpp): Object016d4c68's reachTo
     * (tlg_game_object016d4d28.h), the same bytes */
    virtual void reachTo(const Frame016c1128 &target); /* derived name */

    /* FUN_013efd30 (func_0101dcc0.cpp; called by FUN_01017500): FUN_013e63b0's copy
     * (Object016d4c68, tlg_game_object016d4d28.h), the same bytes */
    void FUN_013efd30();

  protected:
    /* derived name: Object016d4c68's holdWithin (tlg_game_object016d4d28.h) */
    void holdWithin(Float4A &point, const Float4A &root);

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
    int unknown9c; /* +0x9c: in the base's tail padding; 0 from the constructor, set by slot 3 */
    int unknowna0; /* +0xa0: 0 from the constructor, set by slot 3 */
    int unknowna4; /* +0xa4: 0 from the constructor, set by slot 3 */
    Frame016c1128 framesb0[4]; /* +0xb0: as Object016d4c68's */
    /* +0x130: the first key's distance to the third; 0 from the constructor, set by FUN_013ef880 (0x13efc1f) */
    float reach130;
    /* derived name; +0x134: 0 from the constructor, read by FUN_013f1170 (0x13f12c4) */
    float longestReach;
};

/* derived names: the members FUN_01016390 builds at +0x380 and +0x4c0: a
 * class over Object016d5288 that adds no slot (its vtable 0x16d5288's
 * constant, merged, stored again after the part's constructor, 0x1016869)
 * and a pointer, as Track016d52f0. 0x140 bytes. */
class Track016d5288 : public Object016d5288 /* derived name */
{
  public:
    Track016d5288() : Object016d5288(4), owner(0) {}

    void *owner; /* +0x138: null from the constructor, set by FUN_01017500 (0x1017cdb, 0x1017ce2) */
};

/* derived names: the class over Object016d5498 whose vtable is at 0x16d5458
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_013f66a0). The rest is not traced. */
class Object016d5458 : public Object016d5498 /* derived name */
{
  public:
    /* in line twice in FUN_01034670 with four keys: the fields cleared, the
     * frame at +0x60 assigned anew (Object016d5288's) */
    float reach() const /* derived name (0x10371f9) */
    {
        return longestReach;
    }

    explicit Object016d5458(unsigned count)
        : Object016d5498(count), unknown9c(0), unknowna0(0), unknowna4(0), reach130(0.0f),
          longestReach(0.0f)
    {
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    }

    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_01046bb0.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_013f66a0(Object016c0ed8 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);
    /* slot 4, FUN_013f44a0 (leaf_013f44a0.cpp): the lengths of the keys' positions
     * in frame `index` of their sets, then the keys placed, the first under
     * frame60 and each other under the one before; then the frames at +0xb0:
     * the second the first key's position turned toward the third key's
     * (FUN_01047730), the third and the fourth those keys' own */
    virtual void toWorld(int index); /* derived name */
    /* slot 5, FUN_013f6870 (func_01046bb0.cpp): Object016d4c68's reachTo
     * (tlg_game_object016d4d28.h), the same bytes */
    virtual void reachTo(const Frame016c1128 &target); /* derived name */

    /* FUN_013f51e0 (func_01046bb0.cpp; called by FUN_01035ba0 and FUN_01039fe0): FUN_013e63b0's copy
     * (Object016d4c68, tlg_game_object016d4d28.h), the same bytes */
    void FUN_013f51e0();

    /* FUN_01047010 (leaf_01047010.cpp; called twice by FUN_01035ba0): each key's kept frame laid from
     * its bone's rest pose, then the reach */
    void FUN_01047010();

  protected:
    /* derived name: Object016d4c68's holdWithin (tlg_game_object016d4d28.h) */
    void holdWithin(Float4A &point, const Float4A &root);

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

    int unknown9c; /* +0x9c: in the base's tail padding; 0 from the constructor, set by slot 3 */
    int unknowna0; /* +0xa0: 0 from the constructor, set by slot 3 */
    int unknowna4; /* +0xa4: 0 from the constructor, set by slot 3 */
    Frame016c1128 framesb0[4]; /* +0xb0: as Object016d4c68's */
    /* +0x130: the first key's distance to the third; 0 from the constructor, set by FUN_013f44a0 (0x13f483f) */
    float reach130;
    /* derived name; +0x134: 0 from the constructor, read by FUN_013f6870 (0x13f69c4) */
    float longestReach;
};

/* derived names: the members FUN_01034670 builds at +0xd50 and +0xe90: a
 * class over Object016d5458 that adds no slot (its vtable's constant,
 * merged, stored again after the part's constructor) and a pointer, as
 * Track016d5288. 0x140 bytes. */
class Track016d5458 : public Object016d5458 /* derived name */
{
  public:
    Track016d5458() : Object016d5458(4), owner(0) {}

    /* FUN_013f4950 (func_01046bb0.cpp; called twice by FUN_01035ba0): the end's frame brought toward
     * the one the keys' first frames give, by the owner's two shares */
    void FUN_013f4950(); /* derived name */

    Track016d54f8 *owner; /* +0x138: null from the constructor */
};

/* derived names: the class over Object016d7a28 whose vtable is at 0x16d79e8
 * (config/vtables.derived.base.txt): slot 1 its base's, slot 3 its own
 * (FUN_01487be0). The rest is not traced. */
class Object016d79e8 : public Object016d7a28 /* derived name */
{
  public:
    /* each key's frame at the index of +0xa4 set from its bone's transform in the model, then the
     * longest reach (leaf_0128e090.cpp) */
    void FUN_0128e090(); /* derived name */

    /* in line twice in FUN_01280e30 with four keys: the fields cleared, the
     * frame at +0x60 assigned anew (Object016d5288's) */
    explicit Object016d79e8(unsigned count)
        : Object016d7a28(count), unknown9c(0), unknowna0(0), unknowna4(0), reach130(0.0f),
          longestReach(0.0f)
    {
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    }

    /* slot 3: the model and three values kept, then each key's frame set
     * made `frames` frames long (func_0128dc30.cpp, the unit of the VECTOR_W its
     * frames are built from) */
    virtual void FUN_01487be0(Object016c2e58 *model, int value9c, unsigned frames, int valuea0,
                              int valuea4);
    /* slot 4, FUN_01485940 (leaf_01485940.cpp): the lengths of the keys' positions
     * in frame `index` of their sets, then the keys placed, the first under
     * frame60 and each other under the one before; then the frames at +0xb0:
     * the second the first key's position turned toward the third key's
     * (FUN_0128e690), the third and the fourth those keys' own */
    virtual void toWorld(int index); /* derived name */

    float reach() const /* derived name (0x1289996) */
    {
        return longestReach;
    }

    /* slot 5, FUN_01487db0 (func_0128dc30.cpp): Object016d4c68's reachTo
     * (tlg_game_object016d4d28.h), the same bytes */
    virtual void reachTo(const Frame016c1128 &target); /* derived name */

    /* FUN_01486680 (func_0128dc30.cpp; called by FUN_01282210): FUN_013e63b0's copy
     * (Object016d4c68, tlg_game_object016d4d28.h), the same bytes */
    void FUN_01486680();

  protected:
    /* derived name: Object016d4c68's holdWithin (tlg_game_object016d4d28.h) */
    void holdWithin(Float4A &point, const Float4A &root);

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

    int unknown9c; /* +0x9c: in the base's tail padding; 0 from the constructor, set by slot 3 */
    int unknowna0; /* +0xa0: 0 from the constructor, set by slot 3 */
    int unknowna4; /* +0xa4: 0 from the constructor, set by slot 3 */
    Frame016c1128 framesb0[4]; /* +0xb0: as Object016d4c68's */
    /* +0x130: the first key's distance to the third; 0 from the constructor, set by FUN_01485940 (0x1485cdf) */
    float reach130;
    /* derived name; +0x134: 0 from the constructor, read by FUN_01487db0 (0x1487f04) */
    float longestReach;
};

/* derived names: the members FUN_01280e30 builds at +0xd30 and +0xe70: a
 * class over Object016d79e8 that adds no slot (its vtable's constant,
 * merged, stored again after the part's constructor) and a pointer, as
 * Track016d5288. 0x140 bytes. */
class Track016d79e8 : public Object016d79e8 /* derived name */
{
  public:
    Track016d79e8() : Object016d79e8(4), owner(0) {}

    /* FUN_01485df0 (func_0128dc30.cpp; called twice by FUN_01282210): Track016d5458's
     * FUN_013f4950, the same bytes */
    void FUN_01485df0(); /* derived name */

    /* derived name: the place of a key's first frame (0x1284924 and 0x128493d read the fourth's) */
    const Float4A &placeOf(int key) const
    {
        return sets28.at(key).frames.at(0).unknown0;
    }

    Track016d7a88 *owner; /* +0x138: null from the constructor */
};

/* derived names: the member FUN_01280e30 builds at +0xa90 and FUN_01034670 at
 * +0xab0, each over its own model's track (0x1286407 reads it), 0xb0 bytes
 * (the array before it ends 8 bytes short of it): the track
 * (0x1288d73), two pointers (0x1289981, 0x1289988), three frames and the
 * floats of FUN_01282210's steps. The two floats at +0x90 are read by foot
 * (`[r + r*4 + 0xb20]`) and cleared after the members that follow them
 * (0x1281300 after 0x12812f6), so by the constructor's body: the class is one
 * of its own. */
template <class Track> class SlopeOf01281273 /* derived name */
{
  public:
    SlopeOf01281273()
        : track(0), unknown8(0), unknown10(0), unknown60(0.0f), unknown64(0.0f), unknowna0(0.0f),
          unknowna4(0.0f), unknowna8(0.0f)
    {
        for (int i = 0; i < 2; ++i)
            unknown90[i] = 0.0f;
    }

    Track *track;                   /* +0x0: null from the constructor */
    FrameRecord013ef6b0 *unknown8;  /* +0x8: null from the constructor; the frames before */
    FrameRecord013ef6b0 *unknown10; /* +0x10: null from the constructor; the frames after */

    void setReach(int foot, float reach) /* derived name (0x1037203, 0x1037211) */
    {
        unknown90[foot] = reach;
    }

    /* the first frame, copied whole by two callers (0x1283bff, 0x103c018) */
    Frame016c1128 frame() const /* derived name */
    {
        return frame20;
    }

  private:
    friend class Object016c2e58; /* its member, whose fields FUN_01282210 sets */

    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    float unknown60;       /* +0x60 */
    float unknown64;       /* +0x64 */
    Frame016c1128 frame70; /* +0x70 */
    float unknown90[2];    /* +0x90: one for each foot */
    float unknown98;       /* +0x98: not set by the constructor */
    float unknown9c;       /* +0x9c: not set by the constructor */
    float unknowna0;       /* +0xa0 */
    float unknowna4;       /* +0xa4 */
    float unknowna8;       /* +0xa8 */
};

/* derived name: Object016c0ed8's */
typedef SlopeOf01281273<Track016d54f8> Slope01281273;

/* derived names: the 0x30-byte element of the holders' array after the two
 * frame records (two from FUN_01287fd0, zero, 0x1288cff) */
struct Entry01288cff { /* derived name */

    Entry01288cff()
        : unknown0(0.0f, 0.0f, 0.0f, 0.0f), unknown10(0.0f, 0.0f, 0.0f, 0.0f),
          unknown20(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
};

/* derived name: the frames a leg's keys were moved to laid in the model's poses (0x1039971 to
 * 0x1039aa3, 0x1039aa9 to 0x1039bdb) */
template <class Track> inline void layPoses(Track &leg)
{
    for (unsigned i = 0; i < leg.size(); ++i) {
        const int key = i; /* the members take it signed (0x1039998, 0x1039ad0) */
        const u32 *bones = leg.bones();
        const Frame016c1128 &frame = leg.kept(key, 1);
        /* the bone's index is read behind the frame's place and shifted ahead of the rotation's
         * lanes (0x10399ad, 0x10399b1, 0x10399bc; 0x1039ae5, 0x1039ae9, 0x1039af4) */
        const int bone = bones[key];
        auto *model = leg.posed(); /* each track's own model */
        /* the rotation's four lanes are read together ahead of the squares (0x10399c0 to 0x10399cf,
         * 0x1039af8 to 0x1039b07): taken by value, as the position below */
        const Float4A rotation(frame.unknown10.xyzw);
        model->setRotation(bone, rotation, false);
        /* a local assigned whole and assigned on whole: one slot (rsp + 0xf0) stored at 0x1039a76
         * and 0x1039bae and read back at 0x1039a86 and 0x1039bbe, behind the poses' load
         * (0x1039a7f, 0x1039bb7); w is set in the pose behind it (0x1039a94, 0x1039bcc) */
        Float4A position;
        position = frame.unknown0;
        Float4A &out = model->poses[bone].transform.position;
        out = position;
        out.w = 1.0f;
    }
}

#endif
