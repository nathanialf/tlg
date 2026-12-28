/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa1b0.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

static const unsigned D_14effd0[5] = {
/* derived name: the entry of each pick */
#include "gen/D_14effd0.inc"
};

/* derived names: the point at +0x40, or, with the byte at +0x68 set, one of
 * the entries' five: from a random pick on, the first not yet used (its bit set in
 * the mask, which is cleared once all five are), the entry the table at
 * 0x14effd0 gives for it */
// NONMATCHING: 286 bytes as the base, 83/86 (single unit; round 1566D, 2 compiles; the same as a
// member, round 1708E: the table's entry
// read into a local before the mask is updated, the entry's address formed at the return, puts the two
// selects and the table's `lea` and load in the base's order and the address after the mask's store).
// Left: registers only, the shared zero of the two `cmove esi` in edi where the base has edx (0x4b3954).
const Float4A *SoldierTargetCondor::pickPoint() /* derived name */
{
    if (!unknown68)
        return &position;
    unsigned used = used640;
    const unsigned first = (unsigned)rand() % 5;
    unsigned pick = 0;
    unsigned bit = 0;
    bool found = false;
    for (unsigned i = 0; i < 5; ++i) {
        pick = (first + i) % 5;
        bit = 1 << pick;
        if (!(used & bit)) {
            found = true;
            break;
        }
    }
    if (!found) {
        pick = first;
        bit = 0;
    }
    const unsigned index = D_14effd0[pick];
    used |= bit;
    if (used == 31)
        used = 0;
    used640 = used;
    return &entries[index].point;
}

/* derived names: the point at +0x40, or, with the byte at +0x68 set, a point
 * on the segment from the second entry's point to the third's: from a random
 * pick on, the first of the five steps that is neither 0 nor 2 (its bit set
 * in the mask, cleared once all five are), the step's fifth of the length
 * past the first two units; the second entry's point itself when the segment
 * is two units or shorter */
// NONMATCHING: 562 bytes for 561, 106/141 (single unit), every block the base's (the loop, the
// mask, the two arms' stores with the shared w store). Left: the six loads at 0x4b3aa8 (the base
// pairs each axis's two loads, all before the first subtraction, the second entry's z in xmm8),
// the reciprocal's constant loaded at the top of the arm where the base loads it after the three
// products (0x4b3b64), and the adds with the start first (`vaddss xmm2, xmm2, xmm3`), which by
// Reassociate's ranks (cookbook 36945) wants the start ranked above the step. Round 1708E (as a
// static member: the answer's address is the first argument and is not returned): the point at
// +0x40 goes through a Float4 (one 16-byte unaligned copy; assigned lane by lane it is four dword
// pairs); each axis's start and difference read in turn (x, dx, y, dy, z, dz) scores 100/141.
void SoldierTargetCondor::pickPointOnSegment(Float4 *out,
                                             SoldierTargetCondor *self) /* derived name */
{
    if (!self->unknown68) {
        *out = Float4(self->position);
        return;
    }
    unsigned used = self->used640;
    const unsigned first = (unsigned)rand() % 5;
    unsigned pick = 0;
    unsigned bit = 0;
    bool found = false;
    for (unsigned i = 0; i < 5; ++i) {
        pick = (first + i) % 5;
        bit = 1 << pick;
        if (!(bit & 5)) {
            found = true;
            break;
        }
    }
    if (!found) {
        pick = first;
        bit = 0;
    }
    used |= bit;
    if (used == 31)
        used = 0;
    self->used640 = used;

    const Float4A &from = self->entries[1].point;
    const Float4A &to = self->entries[2].point;
    const float x = from.x;
    const float y = from.y;
    const float z = from.z;
    const float dx = to.x - x;
    const float dy = to.y - y;
    const float dz = to.z - z;
    const float length = sqrtf(dx * dx + dy * dy + dz * dz);
    if (length > 2.0f) {
        const float along = (int)pick * 0.2f * (length - 2.0f);
        *out = Float4(x + dx * along / length, y + dy * along / length, z + dz * along / length,
                      from.w);
    } else {
        out->x = x;
        out->y = y;
        out->z = z;
        out->w = from.w;
    }
}
