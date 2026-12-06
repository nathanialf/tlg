/* src/include/tlg_game_emitter013987a0.h: the emitters whose ranges
 * FUN_013989c0 and its family draw from (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_EMITTER013987A0_H
#define TLG_GAME_EMITTER013987A0_H

#include "tlg_types.h"
#include "tlg_game_ranges013989c0.h"

/* derived names throughout: an emitter seen from its own fields
 * (Ranges013989c0 types only the ranges, from +0x6c): the groups of the
 * particles it updates, each with two lists of particle indices written in
 * turn, and the particles, of the size its draws write (0x2c for
 * FUN_013987a0's, Draw013989c0's 0x44 for FUN_0139a270's). */
struct IndexList013987a0 {
    u32 *items; /* +0x0 */
    u32 count;  /* +0x8 */
    u8 padc[0xc];
};

struct Group013987a0 {
    IndexList013987a0 lists[2]; /* +0x0, double-buffered */
    u8 pad30[0x8];
    u32 start; /* +0x38 */
    u8 pad3c[0x4];
};

struct Groups013987a0 {
    u8 pad0[0x10];
    u32 current; /* +0x10, the list being written */
    u8 pad14[0xc];
    Group013987a0 *items; /* +0x20 */
    u32 count;            /* +0x28 */

    const Group013987a0 &group(int index) const
    {
        return items[index];
    }
};

/* the part of a draw FUN_013989c0, FUN_01398cb0 and FUN_01399060 write (the
 * first 0x2c bytes of Draw013989c0) */
struct Particle013987a0 {
    float origin[3];
    Vector2013989c0 points[4];
};

template <class T> struct Owner013987a0 {
    u8 pad0[0x10];
    T *particles; /* +0x10 */
};

/* the emitter's first 0x40 bytes and the part from +0x40, whose own
 * function FUN_01397c00 reaches the emitter from */
template <class T> struct Head013987a0 {
    u8 pad0[0x20];
    Groups013987a0 *groups; /* +0x20 */
    u8 pad28[0x8];
    Owner013987a0<T> *owner; /* +0x30 */
    u8 pad38[0x8];
};

struct Part013987a0 {
    u8 pad0[0x54];
    u32 mode; /* +0x54, +0x94 of the emitter */
};

template <class T> struct Emitter013987a0 : Head013987a0<T>, Part013987a0 {};

typedef void (*DrawFunction013987a0)(const Ranges013989c0 *, Draw013989c0 *);

/* every particle of the finished lists drawn anew */
template <class T>
inline void drawEach013987a0(const Emitter013987a0<T> *emitter, DrawFunction013987a0 draw)
{
    T *particles = emitter->owner->particles;
    if (!particles)
        return;
    const u32 count = emitter->groups->count;
    for (u32 i = 0; i < count; ++i) {
        const Groups013987a0 *groups = emitter->groups;
        const Group013987a0 &group = groups->group(i);
        const IndexList013987a0 &list = group.lists[groups->current ^ 1];
        const u32 *indices = list.items;
        const u32 end = list.count;
        for (u32 j = group.start; j < end; ++j)
            draw(reinterpret_cast<const Ranges013989c0 *>(emitter),
                 reinterpret_cast<Draw013989c0 *>(&particles[indices[j]]));
    }
}

#endif
