/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_subtitlesystem00b753d0.h"

/* derived names: a script call's argument, 16 bytes: a 32-bit type code at
 * +0x0 and its value at +0x8, a string (type 2) or an int (type 3); made
 * empty (both words cleared: `mov dword [rbp-0x40], 0; mov dword
 * [rbp-0x38], 0` at 0xb7588b, kept for the argument set after the branch) */
struct ScriptArgument00a2efa0 {
    /* derived names: the type codes, a small closed set: FUN_00a2f370
     * switches on them (`dec eax; cmp eax, 4; ja`, a jump table of five) */
    enum Type { /* derived name */
                typeNone = 0,
                typeString = 2,
                typeInteger = 3
    };

    ScriptArgument00a2efa0() : type(typeNone)
    {
        value.integer = 0;
    }

    void set(Type type_, const char *string) /* derived name */
    {
        type = type_;
        value.string = string;
    }

    void set(Type type_, int integer) /* derived name */
    {
        type = type_;
        value.integer = integer;
    }

    Type type;
    u8 unknown4[4];

    union {
        const char *string;
        int integer;
    } value;
};

/* calls the script function its name gives with count arguments, its int
 * result through the last pointer; nonzero on success (FUN_00b10da0). */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

bool FUN_00b75570(SubtitleSystem00b753d0 *owner, unsigned name); /* leaf_00b75570.cpp */

/* derived names: the subtitle shown steps to its next line: none left
 * answers false. The line gives the position as FUN_00b75130's first line
 * does and hands its name at +0x24 to FUN_00b75570 (a copy of the name for
 * the call); refused, the state is 3. Else, with the line still in the
 * subtitle and named, "SubtitleSystem.CB_SetSound" is called with the
 * line's name, its int at +0x4c and the subtitle's name on its last named
 * line ("" on another); then the state is 4 with the line's float at +0x30
 * kept when that is above zero, else 5. */
// NONMATCHING: in a mini with leaf_00b75570.cpp (round 1326D, 1 compile) with the type code an enum
// (FUN_00a2f370 switches on it: a closed set) and the int at +0x4c read in place, every instruction
// is the base's in its order (the read now after the first argument's set, as in the base) but two:
// the second argument's zero stores (`mov dword [rbp-0x50], 0; mov dword [rbp-0x48], 0`) stay where
// the base has dropped them (517 bytes against 499; the 86/140 count is that shift). Round 1316D's
// local before the array dropped them but put the read before the third argument's zeros. Both of
// the second argument's zero stores stay, the enum's included, so the enum's own TBAA node did not
// free the type's store from the read: what keeps DSE from them is not yet measured (next: the IR
// before DSE, -mllvm -print-before=dse, and the alias query of the read against each store).
bool FUN_00b75750(SubtitleSystem00b753d0 *self) /* derived name */
{
    const int index = ++self->shown.unknown4;
    Subtitle00b75130 *shown = static_cast<Subtitle00b75130 *>(self->unknown20.get());
    if (shown->lines.size() <= unsigned(index))
        return false;
    Line00b75130 *line = asLine(shown->lines.at(index).get());
    self->unknown28 = line;
    self->unknown48 = line->unknown44;
    self->unknown4c = line->unknown48;
    self->unknown40 = self->unknown60 + line->unknown3c;
    self->unknown44 = 1080.0f - self->unknown4c + self->unknown64 + line->unknown40;
    self->unknown10 = line->unknown34;
    if (!FUN_00b75570(self, Name(line->name24).index)) {
        self->shown.unknown0 = 3;
        return true;
    }
    const int current = self->shown.unknown4; /* derived name */
    shown = static_cast<Subtitle00b75130 *>(self->unknown20.get());
    if (shown->lines.size() > unsigned(current) && self->unknown28->name2c.index != 0) {
        const char *sound = self->unknown28->name2c.string(); /* derived name */
        ScriptArgument00a2efa0 arguments[3];
        arguments[0].set(ScriptArgument00a2efa0::typeString, sound);
        arguments[1].set(ScriptArgument00a2efa0::typeInteger, self->unknown28->unknown4c);
        arguments[2].set(ScriptArgument00a2efa0::typeString,
                         self->unknown8 == current ? shown->name.string() : "");
        FUN_00a2efa0("SubtitleSystem.CB_SetSound", 3, arguments, 0);
    }
    if (self->unknown28->unknown30 > 0.0f) {
        self->unknown14 = 0;
        self->unknown18 = self->unknown28->unknown30;
        self->shown.unknown0 = 4;
    } else {
        self->shown.unknown0 = 5;
    }
    return true;
}
