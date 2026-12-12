/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0047dd90.h"

Object0047dd90::~Object0047dd90() {}

const char *Object0047dd90::FUN_0047ddb0()
{
    return text;
}

bool Object0047dd90::FUN_0047de50()
{
    return overflowed;
}

/* slots 9 and 10 of Object0047dea0's vtable (tlg_game_object0047dd90.h) */
const char *FUN_0047dd60(Object0047dea0 *self) /* derived name */
{
    return self->buffer->FUN_0047ddb0();
}

bool FUN_0047e4d0(Object0047dea0 *self) /* derived name */
{
    return self->buffer->FUN_0047de50();
}

/* slot 4: appends each character of the string through slot 3 */
void Object0047dd90::FUN_0047de10(const char *string)
{
    while (*string)
        FUN_0047ddc0(*string++);
}

/* slot 3: appends a character and keeps the text terminated; when full, the
 * last three characters become "..." and the overflow is recorded */
void Object0047dd90::FUN_0047ddc0(char character)
{
    if (length >= 0x20000) {
        text[length - 3] = '.';
        text[length - 2] = '.';
        text[length - 1] = '.';
        overflowed = true;
        return;
    }
    text[length++] = character;
    text[length] = 0;
}
