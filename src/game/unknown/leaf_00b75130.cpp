/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_subtitlesystem00b753d0.h"

extern const Type00503fb0 *D_5828438; /* derived name: the type of a subtitle's lines */

void FUN_00b753d0(SubtitleSystem00b753d0 *self); /* leaf_00b753d0.cpp */

/* derived names: the line as one of the type at 0x5828438, null when it is
 * not one */
static inline Line00b75130 *asLine(Object016b9108 *object) /* derived name */
{
    return object && object->isKindOf(D_5828438) ? static_cast<Line00b75130 *>(object) : 0;
}

/* derived names: a subtitle started (FUN_00b72f70 and FUN_00b73e10 call it):
 * the system holds it, and with no lines ends at once (FUN_00b753d0);
 * otherwise its first line gives the position (1080 less its float at
 * +0x48: the height of the screen), the colour opaque unless the line's
 * float at +0x30 is above zero, and +0x8 the index of the last line with a
 * name (-1 for none); then the state is marked shown */
void FUN_00b75130(SubtitleSystem00b753d0 *self, Subtitle00b75130 *subtitle) /* derived name */
{
    self->shown.unknown0 = 0;
    self->unknown20.set(subtitle);
    self->shown.unknown4 = 0;
    Subtitle00b75130 *shown = static_cast<Subtitle00b75130 *>(self->unknown20.get());
    self->unknownc = shown->unknown24;
    if (!shown->lines.size()) {
        FUN_00b753d0(self);
        return;
    }
    Line00b75130 *line = asLine(shown->lines.at(0).get());
    self->unknown28 = line;
    self->unknown48 = line->unknown44;
    self->unknown4c = line->unknown48;
    self->unknown40 = self->unknown60 + line->unknown3c;
    self->unknown44 = 1080.0f - self->unknown4c + self->unknown64 + line->unknown40;
    self->unknown10 = line->unknown34;
    self->unknown38[0] = 0xff;
    self->unknown38[1] = 0xff;
    self->unknown38[2] = 0xff;
    self->unknown38[3] = 0xff;
    self->unknown3c = 1.0f;
    self->unknown14 = 0;
    if (line->unknown30 > 0.0f)
        self->unknown38[3] = 0;
    self->unknown8 = -1;
    for (int i = subtitle->lines.size() - 1; i >= 0; --i) {
        const Line00b75130 *named = asLine(subtitle->lines.at(i).get());
        static Name D_5835618;
        if (!(named->name2c == D_5835618)) {
            self->unknown8 = i;
            break;
        }
    }
    self->shown.unknown0 = 1;
}
