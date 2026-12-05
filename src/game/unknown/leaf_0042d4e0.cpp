/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_slot9.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: the fields of the record FUN_0042d4e0 resets
 * (tlg_game_slot9.h): four vectors from +0x50 (the last two (0, 0, 1, 0))
 * and two arrays of names at +0xd8 and +0xf0 */
struct Record0042d4e0 : Object0042d4e0 { /* derived name */
    u8 unknown0[0x50];
    Float4 unknown50; /* +0x50 */
    Float4 unknown60; /* +0x60 */
    Float4 unknown70; /* +0x70 */
    Float4 unknown80; /* +0x80 */
    u8 unknown90[0x48];
    Array05943280<Name> namesd8; /* +0xd8 */
    Array05943280<Name> namesf0; /* +0xf0 */
};

/* FUN_0042d4e0: the four vectors set, then both arrays emptied (their
 * blocks kept) */
void FUN_0042d4e0(Object0042d4e0 *object) /* derived name */
{
    Record0042d4e0 *self = static_cast<Record0042d4e0 *>(object);
    self->unknown50 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    self->unknown60 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    self->unknown70 = FLOAT4_Z;
    self->unknown80 = FLOAT4_Z;
    self->namesd8.removeAll();
    self->namesf0.removeAll();
}
