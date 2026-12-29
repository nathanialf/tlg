/* src/include/tlg_game_volumeentry01366fb0.h: what the character keeps of each volume its markers may
 * put at a joint (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_VOLUMEENTRY01366FB0_H
#define TLG_GAME_VOLUMEENTRY01366FB0_H

#include "tlg_game_name.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: one volume's setting: its name (slot 26 of the volume is handed it, 0x72cdd8), the
 * joint it is put at (looked for among the model's, 0x72ca5b), its filter (slot 25, 0x72cdc9), its
 * scale and its position (0x72ce28 to 0x72ce78, 0x72cde1 to 0x72ce20) */
struct VolumeSetting0072c040 /* derived name */
{
    VolumeSetting0072c040() {}

    VolumeSetting0072c040(const Name &name_, const Name &joint_, const Name &filter_,
                          const Float4A &scale_, const Float4A &position_)
        : name(name_), joint(joint_), filter(filter_),
          scale(scale_[0], scale_[1], scale_[2], scale_[3]),
          position(position_[0], position_[1], position_[2], position_[3])
    {
    }

    Name name;            /* +0x0 */
    Name joint;           /* +0x4 */
    Name filter;          /* +0x8 */
    Vector4Loop scale;    /* +0x10 */
    Vector4Loop position; /* +0x20 */
};

/* derived names: an entry of the table of 32 buckets at +0x1070 of CustomProxyExt, emptied by
 * FUN_0072c040 and FUN_00712f40 through NameTable's clear (the free list at +0x1178, the count at
 * +0x1188), which calls this destructor for each entry (0x72c0e7) and links the entry by +0x40 */
struct Entry01366fb0 { /* derived name */
    ~Entry01366fb0();

    u32 hash;                    /* +0x0 */
    Name name;                   /* +0x4 */
    VolumeSetting0072c040 value; /* +0x10 */
    Entry01366fb0 *next;         /* +0x40 */
};

static_assert(sizeof(Entry01366fb0) == 0x50, "Entry01366fb0");

#endif
