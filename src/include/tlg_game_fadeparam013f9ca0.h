/* src/include/tlg_game_fadeparam013f9ca0.h: the parameter records FUN_013f9ca0
 * and its three copies (FUN_01489b20, FUN_0148aaf0, FUN_0148b5b0) write into
 * an object or into one of its owner's elements, read from their bytes. Every
 * name here is derived. */
#ifndef TLG_GAME_FADEPARAM013F9CA0_H
#define TLG_GAME_FADEPARAM013F9CA0_H

#include "tlg_game_object016c7fb0.h"
#include "tlg_types.h"

/* derived name: four floats copied as one block (an unaligned 16-byte copy
 * both ways) */
struct ParamValue4 { /* derived name */
    float v[4];
};

/* derived names: one record of 0x70 bytes. A record whose +0x0 is not zero
 * is skipped; its kind picks the value written, its destination type where:
 * 0 the object itself, 1 the owner's element whose id it names. The value
 * lands at the byte offset at +0x20. */
struct ParamRecord013f9ca0 { /* derived name */
    int disabled;            /* +0x0: the record is skipped unless zero */
    unsigned kind;           /* +0x4: 0 to 4: which value below is written */
    int destination;         /* +0x8: 0 the object, 1 an element of the owner */
    u8 unknownc[0x4];
    const int *elementId; /* +0x10: the element's id (destination 1) */
    u8 unknown18[0x8];
    int offset; /* +0x20: the byte offset written */
    u8 unknown24[0xc];
    ParamValue4 value30; /* +0x30: kind 0 */
    ParamValue4 value40; /* +0x40: kind 1 */
    int value50;         /* +0x50: kind 2 */
    int value54;         /* +0x54: kind 3 */
    int value58;         /* +0x58: kind 4 */
    u8 unknown5c[0x14];
};

/* derived names: the records of one group (16 bytes) */
struct ParamGroup013f9ca0 {       /* derived name */
    ParamRecord013f9ca0 *records; /* +0x0 */
    int count;                    /* +0x8 */
    u8 unknownc[0x4];
};

/* derived names: the object the records are written into: its groups at
 * +0x58, chosen by an index the callers read from its +0x134 */
struct ParamTarget013f9ca0 { /* derived name */
    u8 unknown0[0x58];
    ParamGroup013f9ca0 *groups; /* +0x58 */
};

/* derived names: an element a record can name, by its id at +0x1c */
struct ParamElement013f9ca0 { /* derived name */
    int on;                   /* +0x0: whether the element is on (FUN_014753f0) */
    int state;                /* +0x4: 0, 1 or 2 from a rig's mode (FUN_013d5f10) */
    int fade;   /* +0x8: 1 when it came on at this step, else the set's flag (FUN_014753f0) */
    int ended;  /* +0xc: whether it went off at this step (FUN_014753f0) */
    int wasOn;  /* +0x10: `on` at the step before (FUN_014753f0) */
    float step; /* +0x14: the time step the listeners' levels move by (FUN_00f501f0) */
    float rate; /* +0x18: one over the step, zero for none (FUN_014753f0) */
    int id;     /* +0x1c */
};

struct LayerPose013fd770; /* derived name (tlg_game_layerposer013fcfd0.h) */

/* derived names: a layer of the elements' owner, 0xa8 bytes, its pose first
 * (FUN_013fd770 reads the fifth's: `mov rdi, [rdi+0x2a0]` at 0x13fd885) */
struct ParamLayer013fd770 {        /* derived name */
    const LayerPose013fd770 *pose; /* +0x0 */
    u8 unknown8[0xa0];
};

/* derived names: the elements an owner holds at its +0x28 */
struct ParamElementSet013f9ca0 { /* derived name */

    /* the element of the id, or the set's own when none has it (the
     * search's result tested once after the loop; the id read through its
     * pointer, after the elements, as findParamElement takes it:
     * FUN_013d5f10) */
    ParamElement013f9ca0 *elementOrOwn(const int *id) /* derived name */
    {
        ParamElement013f9ca0 *found = 0;
        for (int i = 0; i < count; ++i) {
            if (elements[i]->id == *id) {
                found = elements[i];
                break;
            }
        }
        return found ? found : &own;
    }

    u8 unknown0[0xf8];
    ParamLayer013fd770 *layers; /* +0xf8 */
    unsigned layerCount; /* +0x100: compared unsigned (`cmp [rbx+0x100], 5; jb`, 0x13fd871) */
    u8 unknown104[0x44];
    ParamElement013f9ca0 own; /* +0x148 */
    u8 unknown168[0x8];
    ParamElement013f9ca0 **elements; /* +0x170 */
    int count;                       /* +0x178 */
};

/* derived name: the object whose +0x28 holds the elements */
struct ParamOwner013f9ca0 { /* derived name */
    u8 unknown0[0x28];
    ParamElementSet013f9ca0 *set; /* +0x28 */
};

/* derived name: a value of any of a record's kinds written at an address */
template <class Value> inline void setParam(u64 address, const Value &value)
{
    *reinterpret_cast<Value *>(address) = value;
}

/* derived name: the record's value written at its offset from the address
 * `base` (an integer sum: the base's `[offset + base]` operand order, which
 * a pointer's subscript gives the other way round, FUN_01474b40). The
 * address is made before the value is read: the int cases then share the
 * store alone, which merges only where the last falls through to the next
 * record (0x13f9df5; the three at 0x13f9da7, 0x13f9db3 and 0x13f9dbf stay
 * apart) */
inline void writeParam(const ParamRecord013f9ca0 &record, u64 base)
{
    switch (record.kind) {
    case 0:
        setParam(base + record.offset, record.value30);
        break;
    case 1:
        setParam(base + record.offset, record.value40);
        break;
    case 2:
        setParam(base + record.offset, record.value50);
        break;
    case 3:
        setParam(base + record.offset, record.value54);
        break;
    case 4:
        setParam(base + record.offset, record.value58);
        break;
    }
}

/* derived name: the owner's element with the id, or null (the id read through
 * its pointer, as Object016d7b30::findElement takes it) */
inline ParamElement013f9ca0 *findParamElement(ParamOwner013f9ca0 *owner, const int *id)
{
    ParamElementSet013f9ca0 *set = owner->set;
    for (int i = 0; i < set->count; ++i) {
        if (set->elements[i]->id == *id)
            return set->elements[i];
    }
    return 0;
}

/* derived name: a clip played on a time (FUN_013fa6f0 and its copies): the
 * object a body's slots refer to (tlg_game_mover0059d4e0.h: FUN_0059cc80
 * reads the clip's frames and its records of limits through one pointer) */
struct Target0059d4e0;

/* derived names: one clip and the time it is played at (16 bytes) */
struct ClipEntry013fa6f0 { /* derived name */
    const float *time;     /* +0x0: seconds */
    Target0059d4e0 *clip;  /* +0x8 */
};

/* derived names: the clips (an array: data, count) */
struct ClipList013fa6f0 {       /* derived name */
    ClipEntry013fa6f0 *entries; /* +0x0 */
    int count;                  /* +0x8 */
};

/* derived names: a time in seconds and in frames, 30 a second, written as one
 * value (FUN_0059cc80 chooses the frame's word on the integer side, `vmovd
 * ecx, xmm0; cmove ecx, edx` at 0x59cffc) */
struct ClipTime013fa6f0 { /* derived name */

    ClipTime013fa6f0() {}

    explicit ClipTime013fa6f0(float time) : time(time) {}

    ClipTime013fa6f0(float time, float frame) : time(time), frame(frame) {}

    /* the frame written on its own, after the time (0x59cfea, then
     * 0x59d006): through a reference, so the choice against zero is made on
     * the word copied */
    void setFrame(const float &value) /* derived name */
    {
        frame = value;
    }

    float time;
    float frame;
};

/* derived names: where a clip is, handed to the applier (24 bytes): its
 * frames, the clip's +0x120, the time in the clip and the frame (the time at
 * thirty frames a second); the time starts at -1 */
struct ClipPosition013fa6f0 { /* derived name */

    ClipPosition013fa6f0() : at(-1.0f) {}

    Object016c7fb0 *frames;
    u8 *unknown8;
    ClipTime013fa6f0 at;
};

#endif
