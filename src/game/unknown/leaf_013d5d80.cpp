/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the mode a set of values is applied with (its int at +0x4,
 * compared unsigned: `cmp [rdx+4], 2; jae`) */
struct BlendMode013d5d80 { /* derived name */
    u8 unknown0[0x4];
    unsigned mode; /* +0x4: 0 and 1 set both values, 2 moves the target into the current */
};

/* derived names: a value and the value it moves to: modes 0 and 1 set the
 * target to the given one and the current to the target (a vector's copy
 * of the target becomes a copy of the given value, MemCpyOpt; an int's is
 * forwarded from the store), mode 2 makes the current the target. The
 * vectors are Float4A, copied as whole objects (memcpy), whose addresses the
 * selector does not fold (`lea r8, [rcx+0x60]`). */
template <class T> struct Blend013d5d80 { /* derived name */
    T current;                            /* +0x0 */
    T target; /* after the current (+0x10 for a vector, +0x4 for an int) */

    void apply(const T &value, const BlendMode013d5d80 &mode) /* derived name */
    {
        switch (mode.mode) {
        case 0:
        case 1:
            target = value;
            current = target;
            break;
        case 2:
            current = target;
            break;
        }
    }
};

/* derived names: the record the first binding leads to: two vectors and an
 * int, each a value and its target */
struct BlendRecordA013d5d80 { /* derived name */
    u8 unknown0[0x60];
    Blend013d5d80<Float4A> unknown60; /* +0x60 */
    u8 unknown80[0x20];
    Blend013d5d80<Float4A> unknowna0; /* +0xa0 */
    u8 unknownc0[0x28];
    Blend013d5d80<int> unknowne8; /* +0xe8 */
};

/* derived names: the record the second binding leads to: three vectors and
 * an int */
struct BlendRecordB013d5d80 { /* derived name */
    u8 unknown0[0x60];
    Blend013d5d80<Float4A> unknown60; /* +0x60 */
    u8 unknown80[0x20];
    Blend013d5d80<Float4A> unknowna0; /* +0xa0 */
    u8 unknownc0[0x20];
    Blend013d5d80<Float4A> unknowne0; /* +0xe0 */
    u8 unknown100[0x8];
    Blend013d5d80<int> unknown108; /* +0x108 */
};

/* derived names: a binding (0x30 bytes): a handle to its record at +0x8,
 * marked changed (+0x10) whenever the record is reached to be written */
template <class T> struct Binding013d5d80 { /* derived name */
    u8 unknown0[0x8];
    T **handle;  /* +0x8 */
    int changed; /* +0x10 */
    u8 unknown14[0x1c];

    T *edit() /* derived name */
    {
        changed = 1;
        return *handle;
    }
};

struct BlendBindings013d5d80 {                    /* derived name */
    Binding013d5d80<BlendRecordA013d5d80> first;  /* +0x0 */
    Binding013d5d80<BlendRecordB013d5d80> second; /* +0x30 */
};

/* derived names: the source the node at +0x68 holds: three vectors and an
 * int */
struct BlendSourceB013d5d80 { /* derived name */
    u8 unknown0[0x30];
    Float4A unknown30; /* +0x30 */
    u8 unknown40[0x10];
    Float4A unknown50; /* +0x50 */
    u8 unknown60[0x10];
    Float4A unknown70; /* +0x70 */
    u8 unknown80[0x4];
    int unknown84; /* +0x84 */
};

/* derived names: a node of FUN_013d3eb0's lists: two vectors and an int for
 * the first binding, its source at +0x68 for the second */
struct BlendNode013d5d80 { /* derived name */
    u8 unknown0[0x30];
    Float4A unknown30; /* +0x30 */
    u8 unknown40[0x10];
    Float4A unknown50; /* +0x50 */
    u8 unknown60[0x8];
    BlendSourceB013d5d80 *source; /* +0x68 */
    u8 unknown70[0x4];
    int unknown74; /* +0x74 */
};

/* derived names: a node's values applied to the records its two bindings
 * lead to, with the mode (FUN_013d3eb0 calls it for each node of its lists) */
void FUN_013d5d80(const BlendNode013d5d80 *node, BlendBindings013d5d80 *bindings,
                  const BlendMode013d5d80 *mode) /* derived name */
{
    bindings->first.edit()->unknown60.apply(node->unknown30, *mode);
    bindings->first.edit()->unknowna0.apply(node->unknown50, *mode);
    bindings->first.edit()->unknowne8.apply(node->unknown74, *mode);
    const BlendSourceB013d5d80 *source = node->source;
    bindings->second.edit()->unknown60.apply(source->unknown30, *mode);
    bindings->second.edit()->unknowna0.apply(source->unknown50, *mode);
    bindings->second.edit()->unknowne0.apply(source->unknown70, *mode);
    bindings->second.edit()->unknown108.apply(source->unknown84, *mode);
}

/* derived names: an int of the record the first binding of FUN_013d3eb0's
 * set leads to: its blend and 8 bytes after it (0x10 apart) */
struct BlendSlot013d3eb0 {    /* derived name */
    Blend013d5d80<int> blend; /* +0x0 */
    u8 unknown8[0x8];
};

/* derived names: the record of that first binding: six ints from +0x48 and
 * thirteen from +0x168 */
struct BlendRecordC013d3eb0 { /* derived name */
    u8 unknown0[0x48];
    BlendSlot013d3eb0 first[6]; /* +0x48 */
    u8 unknowna8[0xc0];
    BlendSlot013d3eb0 second[13]; /* +0x168 */
};

/* derived names: the bindings FUN_013d3eb0 applies to: the ints' record,
 * the pairs of five nodes, the source's record */
struct BlendSet013d3eb0 {                         /* derived name */
    Binding013d5d80<BlendRecordC013d3eb0> ints;   /* +0x0 */
    BlendBindings013d5d80 nodes[5];               /* +0x30 */
    Binding013d5d80<BlendRecordB013d5d80> source; /* +0x210 */
};

/* derived names: an int of the values below, 8 bytes apart */
struct BlendValue013d3eb0 { /* derived name */
    u8 unknown0[0x4];
    int value; /* +0x4 */
};

/* derived names: a node held 16 bytes apart */
struct BlendNodeEntry013d3eb0 { /* derived name */
    u8 unknown0[0x8];
    const BlendNode013d5d80 *node; /* +0x8 */
};

/* derived names: the values FUN_013d3eb0 applies: six ints from +0x20, the
 * source at +0x58, five nodes from +0x60, thirteen ints from +0xb0 */
struct BlendValues013d3eb0 { /* derived name */
    u8 unknown0[0x20];
    BlendValue013d3eb0 first[6]; /* +0x20 */
    u8 unknown50[0x8];
    const BlendSourceB013d5d80 *source; /* +0x58 */
    BlendNodeEntry013d3eb0 nodes[5];    /* +0x60 */
    BlendValue013d3eb0 second[13];      /* +0xb0 */
};

/* derived names: the values applied to the records of the set with the
 * mode: the ints one by one (the base's nineteen applies in a row: a loop
 * of thirteen is not unrolled here), each node (FUN_013d5d80), then the
 * source's three vectors and int. Called by FUN_00f602f0 and
 * FUN_01216580. */
void FUN_013d3eb0(const BlendValues013d3eb0 *values, BlendSet013d3eb0 *set,
                  const BlendMode013d5d80 *mode) /* derived name */
{
    set->ints.edit()->first[0].blend.apply(values->first[0].value, *mode);
    set->ints.edit()->first[1].blend.apply(values->first[1].value, *mode);
    set->ints.edit()->first[2].blend.apply(values->first[2].value, *mode);
    set->ints.edit()->first[3].blend.apply(values->first[3].value, *mode);
    set->ints.edit()->first[4].blend.apply(values->first[4].value, *mode);
    set->ints.edit()->first[5].blend.apply(values->first[5].value, *mode);
    set->ints.edit()->second[0].blend.apply(values->second[0].value, *mode);
    set->ints.edit()->second[1].blend.apply(values->second[1].value, *mode);
    set->ints.edit()->second[2].blend.apply(values->second[2].value, *mode);
    set->ints.edit()->second[3].blend.apply(values->second[3].value, *mode);
    set->ints.edit()->second[4].blend.apply(values->second[4].value, *mode);
    set->ints.edit()->second[5].blend.apply(values->second[5].value, *mode);
    set->ints.edit()->second[6].blend.apply(values->second[6].value, *mode);
    set->ints.edit()->second[7].blend.apply(values->second[7].value, *mode);
    set->ints.edit()->second[8].blend.apply(values->second[8].value, *mode);
    set->ints.edit()->second[9].blend.apply(values->second[9].value, *mode);
    set->ints.edit()->second[10].blend.apply(values->second[10].value, *mode);
    set->ints.edit()->second[11].blend.apply(values->second[11].value, *mode);
    set->ints.edit()->second[12].blend.apply(values->second[12].value, *mode);
    for (int i = 0; i < 5; ++i)
        FUN_013d5d80(values->nodes[i].node, &set->nodes[i], mode);
    const BlendSourceB013d5d80 *source = values->source;
    set->source.edit()->unknown60.apply(source->unknown30, *mode);
    set->source.edit()->unknowna0.apply(source->unknown50, *mode);
    set->source.edit()->unknowne0.apply(source->unknown70, *mode);
    set->source.edit()->unknown108.apply(source->unknown84, *mode);
}
