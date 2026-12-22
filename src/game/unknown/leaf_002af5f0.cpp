/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ai2volumeentity.h"
#include "tlg_game_object016a7ea8.h"

/* the type of the volume entity (registered "Ai2VolumeEntity", 0x270 bytes,
 * its record stored at 0x23b92e) */
extern Type00503fb0 *D_57cb848; /* derived name */

/* FUN_002af320, slot 7 of the vtables at 0x16a7ea8 and 0x16a7f18: a volume
 * whose parent is a volume entity is entered in the entity's volumes, once;
 * bit 7 of the flags at +0x24 is cleared */
// NONMATCHING: 182/185, 713 of 713 bytes (mini u5, round 2152C). One reload stands elsewhere: the
// stack guard's address `mov rdx, [rip]` at 0x2af5b9 is after `xor ecx, ecx; mov eax, 1` in the
// base and before them here. The scheduler after register allocation gives that load height 5 when
// the unlock's block falls into the flag's (0x2af5c6). Of the base's unlocks whose block falls into
// another with that address live, 29 have the load below the constants as here in the base, 4 above
// (round 2154C): the compiler's order, not this source's, a sibling of the reload D122 moved.
void Object016a7ea8::FUN_00c59010()
{
    if (parent->isKindOfInLine(D_57cb848))
        static_cast<Ai2VolumeEntity *>(parent)->addVolume(this);
    unknown24 &= ~0x80;
}

/* FUN_002af5f0, slot 8: the volume taken out of the entity's volumes, the
 * same bit cleared */
void Object016a7ea8::slot8()
{
    if (parent->isKindOfInLine(D_57cb848))
        static_cast<Ai2VolumeEntity *>(parent)->FUN_002c0750(this);
    unknown24 &= ~0x80;
}
