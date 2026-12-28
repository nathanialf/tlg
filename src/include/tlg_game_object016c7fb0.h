/* src/include/tlg_game_object016c7fb0.h: the class whose vtable is at 0x16c7fb0 and
 * whose complete destructor is 0xbe1980, a base of other game classes (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7FB0_H
#define TLG_GAME_OBJECT016C7FB0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_name.h"

/* derived names: one track of an animation (0x20 bytes): where its name
 * stands, counted from the start of the timing below */
struct AnimationTrack016c7fb0 { /* derived name */
    u8 unknown0[0x10];
    int name; /* +0x10 */
    u8 unknown14[0xc];
};

/* derived names: the frames' timing (the frames' +0x98): the frames a
 * second, the count of frames and the tracks, their place counted in bytes
 * from here */
struct ClipTiming013f9e20 { /* derived name */

    /* the name of a track (FUN_007ecec0, 0x7ee410 to 0x7ee425 and 0x7ee4d9 to
     * 0x7ee4e7) */
    const char *name(int index) const /* derived name */
    {
        const char *start = reinterpret_cast<const char *>(this);
        return start + reinterpret_cast<const AnimationTrack016c7fb0 *>(start + tracks)[index].name;
    }

    int rate; /* +0x0: frames a second */
    u8 unknown4[0x4];
    int count;  /* +0x8: the tracks */
    int frames; /* +0xc */
    int tracks; /* +0x10: the tracks' offset */
};

/* derived names: one channel of the frames (16 bytes): where its values
 * start in a frame's row, or negative for a channel that keeps one value,
 * held here */
struct ClipChannel013f9e20 { /* derived name */
    u8 unknown0[0x6];
    s16 data; /* +0x6: the value's place in a row; negative: constant */

    union {
        float number; /* +0x8 */
        int whole;    /* +0x8: a byte channel's value, kept as an int */
    } constant;

    u8 unknownc[0x4];
};

/* derived names: one group of the channels: the first of its names among the
 * animation's channel names, and how many follow (0xbe3f7a, 0xbe3f83) */
struct ClipGroup00be3e10 { /* derived name */
    u8 unknown0[0x4];
    u16 first; /* +0x4 */
    u16 count; /* +0x6 */
};

/* derived names: the frames' channels (the frames' +0xa0): the channels
 * and the rows of values lie at offsets from this header, a row for each
 * frame */
struct ClipChannels013f9e20 { /* derived name */

    /* derived name: the first channel; the others follow it */
    const ClipChannel013f9e20 *list() const
    {
        return reinterpret_cast<const ClipChannel013f9e20 *>(reinterpret_cast<u64>(this) +
                                                             channels);
    }

    /* derived name: the address of a channel's value in the first row */
    u64 values(const ClipChannel013f9e20 &of) const
    {
        return reinterpret_cast<u64>(this) + rows + of.data;
    }

    /* derived name: a group of the channels */
    const ClipGroup00be3e10 &group(int index) const
    {
        return reinterpret_cast<const ClipGroup00be3e10 *>(reinterpret_cast<u64>(this) +
                                                           groups)[index];
    }

    u8 unknown0[0x4];
    unsigned count;    /* +0x4 */
    unsigned groups;   /* +0x8: the groups' offset */
    unsigned channels; /* +0xc: the channels' offset */
    unsigned rows;     /* +0x10: the rows' offset */
    unsigned stride;   /* +0x14: a row's size */
};

/* derived names: what is worked out of the animation for a model: a word and two locked arrays, 0x38
 * bytes; one stands in the data bind (+0x50), one is made for each key of a table
 * (tlg_game_map00be3040.h). The first array's lock (+0x1c) is taken for the whole record
 * (FUN_00be20b0, 0xbe2118; FUN_00be2590, 0xbe2653) */
struct Record00be3040 { /* derived name */

    Record00be3040() : unknown0(0) {}

    int unknown0;                 /* +0x0 */
    Array01343a80<void *> list8;  /* +0x8 */
    Array01343a80<void *> list20; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16c7fb0
 * (config/vtables.derived.base.txt, stored by FUN_00be1980 FUN_00be4000 FUN_00be4a80), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced only where its destructor FUN_00be1980 tears them down
 * (the arrays of Names at +0xc0, +0xa8, the Name at +0x24, the blocks at +0x70, +0x58, the record at +0x28); the rest are not traced. */
class Object016c7fb0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creators of the derived classes (FUN_00be4a80): the
     * base built from the name, this class's vptr (kept: the arrays' tests of
     * the thread's heap come between it and the derived class's), the name and
     * the first array's block, count and capacity cleared in 20 bytes, `mov
     * dword` 0 at +0x40, +0x44, +0x48 and +0x50, the arrays at +0x58 and +0x70,
     * the 48 bytes from +0x88 cleared (eight ints and the array's block, count
     * and capacity: two 32-byte stores that overlap, the last one first), the
     * arrays at +0xa8 and +0xc0, each array with its owner index from the
     * thread's heap and its state */
    Object016c7fb0(const Name &name)
        : Object016b9108(name), unknown40(0), unknown44(0), unknown88(0), unknown8c(0),
          unknown90(0), frames(0), timing(0), channels(0)
    {
    }

    virtual ~Object016c7fb0();
    /* slots 5 to 7, pure here (the vtable's three words are the import's): 0xbe4a60, 0xbe4a70 and
     * 0xbe4a10 in RawAnimationDataBind, 0xbe5650, 0xbe5680 and 0xbe5610 in Object016b7a40; the
     * parameters are not traced */
    virtual void slot5() = 0; /* derived name */
    virtual void slot6() = 0; /* derived name */
    /* whether the frames were read (FUN_00be2bd0 makes its record again then) */
    virtual int slot7() = 0; /* derived name */

    /* derived name: the channel a group's name has in the animation, or
     * negative (leaf_00be1980.cpp) */
    int FUN_00be3e10(const Name &group, const Name &name);

    /* +0x24: the registered "animName" (AnimationDataBind, FUN_00be1050,
     * 0xbe17c5); released by the destructor (`mov eax, [rbx+0x24]; shl 5`);
     * a clip's records are kept by its index (FUN_00be3040) */
    Name animName;

    /* +0x28: the registered "attributes" (AnimationDataBind): what the
     * animation carries for a clip (FUN_0057d360 sorts them by type), torn
     * down by the destructor (`lea rdi, [rbx+0x28]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> attributes;

  private:
    int unknown40; /* +0x40: zero from the constructor; not traced */
    int unknown44; /* +0x44: zero from the constructor; not traced */

  public:
    /* +0x48: taken while a channel is looked for (0xbe3e5d to 0xbe3fd3) and while a record is made
     * (0xbe2ee0) */
    Lock059458a4 lock;
    u8 unknown4c[0x4];
    /* +0x50: the data bind's own record; its arrays' elements need no destructor: the
     * destructor only releases their blocks (`mov rax, [rbx+0x58]; ... cmp ecx, 0xa`) */
    Record00be3040 record50;
    /* +0x88: zero from the constructor; the model's number of joints when the record was last made
     * (FUN_00be2bd0) */
    unsigned unknown88;

    /* +0x8c: zero from the constructor; above zero, AnimationClip's slot 9
     * leaves the object it holds alone (FUN_00be0c40) */
    int unknown8c;

  private:
    int unknown90; /* +0x90: zero from the constructor; not traced */

  public:
    /* +0x94: zero from the constructor; the frames of the animation: one
     * more than the number a script C function pushes for the object
     * FUN_00be0220 finds (FUN_005f2490, `cvtsi2ss` of the count less one),
     * a clip's last frame one less (FUN_00586470) */
    int frames; /* derived name */

    const ClipTiming013f9e20 *timing;     /* +0x98 */
    const ClipChannels013f9e20 *channels; /* +0xa0: null without any (0xbe3e38) */

  private:
    /* +0xa8: the names of the channels' groups: an array of Names (the block at +0xa8, the count at +0xb0): the destructor releases each
     * (`mov r12, [r14+0xa8]; mov ecx, [r12+rbx*4]` ... `cmp ebx, eax; jb`), then the block */
    Array01343a80<Name> groupNames;
    /* +0xc0: the channels' names, each group's together: an array of Names (the block at +0xc0, the count at +0xc8): the destructor releases each
     * (`mov r12, [r14+0xc0]; mov ecx, [r12+rbx*4]` ... `cmp ebx, eax; jb`), then the block */
    Array01343a80<Name> channelNames;
};

#endif
