/* src/include/tlg_game_restpose013fc8f0.h: a pose of the skeleton's data at
 * rest (Model0148a5e0::transforms), copied by FUN_013fc8f0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RESTPOSE013FC8F0_H
#define TLG_GAME_RESTPOSE013FC8F0_H

#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"

/* derived names: a frame as FUN_013fc8f0 keeps one: the position and the
 * rotation each four aligned floats copied whole, one 16-byte move a member
 * (0x13fc94f..0x13fc97b: the rotation of a pose, then its position; to a set's
 * frame the position first), the position cleared and the rotation set to this
 * file's VECTOR_W. No access is typed, so the frame stays in the stack frame
 * and each copy reads it again (cookbook 16980). The rotation is the class
 * tlg_math.h holds: copied whole, its lanes reached through its member, so
 * the two addresses are two expressions (FUN_01353fd0 copies a rotation in
 * each arm of a test and makes the address of its lanes again after them,
 * 0x1354107). */
struct RestFrame013fc8f0 { /* derived name */

    RestFrame013fc8f0()
    {
        memset(&position, 0, sizeof(position));
        rotation = VECTOR_W.rotation();
    }

    Float4A position;    /* +0x0 */
    Quaternion rotation; /* +0x10 */
};

#endif
