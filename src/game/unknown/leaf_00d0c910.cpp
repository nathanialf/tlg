/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_flagtext00d0c910.h"

/* derived name: the names of the flags set, from bit 0, joined by '|' into
 * the text, as many characters as it holds */
// NONMATCHING: one jump (46/54 at the base's 210 bytes): after the '|' the base falls into the test of the
// flags left (`test esi, esi` at 0xd0c9d0) where this build jumps past it to the next index; the path
// with no room for the '|' skips the test in both; written with the test in the loop's condition or as
// a break after the name, the same; round 1711E: the no-room path as a `continue`, the same (one IR); round
// 2420E: one append of a C string for the names and the '|', the same: by the unit's second Jump Threading the
// '|' is a plain block either way and is sent past the test
void FUN_00d0c910(const Object016c7020 *names, unsigned flags,
                  String01331840 *text) /* derived name */
{
    text->text[0] = '\0';
    text->length = 0;
    if (flags == 0)
        return;
    for (unsigned i = 0; i < unsigned(names->count); ++i) {
        const unsigned bit = flags & 1;
        flags >>= 1;
        if (bit && names->names[i].index) {
            for (const char *c = D_17ac870[names->names[i].index].string0; *c; ++c) {
                if (unsigned(text->length) >= sizeof text->text - 1)
                    break;
                text->text[unsigned(text->length++)] = *c;
            }
            text->text[unsigned(text->length)] = '\0';
            if (flags == 0)
                return;
            if (unsigned(text->length) < sizeof text->text - 2) {
                text->text[unsigned(text->length++)] = '|';
                text->text[unsigned(text->length)] = '\0';
            }
        }
        if (flags == 0)
            return;
    }
}
