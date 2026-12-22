/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

struct RecordHalf05a8df90;

extern const char D_15c3b7a[3]; /* " \t" */
extern const char D_14ccdc0[2]; /* "=" */

/* derived names: the runtime's tokenizer (leaf_00ec3c00.cpp) and the
 * variable `name` of the scope's buss FX `index` set to `value`
 * (leaf_00ebf620.cpp) */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);
int FUN_00ec1250(RecordHalf05a8df90 *half, u32 scope, u32 index, const char *name, f32 value);

/* derived name: at most size - 1 characters of `from`, the copy ended by a
 * terminator (the last byte one in any case; leaf_00ed43a0.cpp) */
static inline void copyString(char *to, const char *from, size_t size) /* derived name */
{
    if (size)
        to[size - 1] = 0;
    size_t n = size - 1;
    while (n && *from) {
        *to++ = *from++;
        --n;
    }
    if (n)
        *to = 0;
}

/* derived name: the number the text starts with (blanks skipped, a sign,
 * digits and a fraction; 0 for an empty text; the sign read as
 * leaf_00ebf620.cpp's is not) */
static inline f32 sndxParseFloat(const char *text) /* derived name */
{
    if (!*text)
        return 0.0f;
    char c;
    do
        c = *text++;
    while (c == ' ' || c == '\t');
    f32 sign;
    if (c == '-') {
        sign = -1.0f;
    } else {
        if (c != '+')
            --text;
        sign = 1.0f;
    }
    f32 value = 0.0f;
    for (; *text >= '0' && *text <= '9'; ++text)
        value = value * 10.0f + (*text - '0');
    if (*text == '.') {
        ++text;
        f32 scale = 0.1f;
        for (; *text >= '0' && *text <= '9'; ++text) {
            value += scale * (*text - '0');
            scale *= 0.1f;
        }
    }
    return sign * value;
}

/* derived name: a buss FX's variables set from a list of "name=value"
 * settings parted by blanks (FUN_00ec18b0 passes each scope's and FX's
 * list); an empty token is read as "" */
// NONMATCHING: 70/163 by position, 589 bytes of 573 (round 2208E, 2 compiles): the skip and the sign are the
// base's one switch on the char (0xec3725 to 0xec3760: made by the compiler from char compares, the pivot
// sign-extended and the equalities zero-extended). Left: the base loads 1.0 in one block after the `dec`, which
// '+' joins (0xec3765), and -1.0 ahead of the '-' test; here each arm loads its own; the digits' loop is entered
// by a jump to its test (0xec377b), here its test is copied ahead of it
void FUN_00ec3630(RecordHalf05a8df90 *half, u32 scope, u32 index, const char *settings)
{
    char value[0x20];
    char setting[0x20];
    char name[0x40];
    const char *rest = FUN_00ed2db0(settings, setting, sizeof(setting), D_15c3b7a, D_15c3b7a);
    if (!setting[0])
        copyString(setting, "", sizeof(setting));
    while (*rest || setting[0]) {
        const char *p = FUN_00ed2db0(setting, name, sizeof(name), D_14ccdc0, D_15c3b7a);
        if (!name[0])
            copyString(name, "", sizeof(name));
        FUN_00ed2db0(p, value, sizeof(value), D_15c3b7a, D_15c3b7a);
        FUN_00ec1250(half, scope, index, name, sndxParseFloat(value));
        rest = FUN_00ed2db0(rest, setting, sizeof(setting), D_15c3b7a, D_15c3b7a);
        if (!setting[0])
            copyString(setting, "", sizeof(setting));
    }
}
