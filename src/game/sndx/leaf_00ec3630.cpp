/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_text.h"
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

/* derived name: the next token of the text (sndx_string.cpp) */
const char *nextToken(const char *string, char *token, size_t size, const char *delimiters,
                      const char *whitespace); /* derived name */

/* derived name: a buss FX's variables set from a list of "name=value"
 * settings parted by blanks (FUN_00ec18b0 passes each scope's and FX's
 * list); an empty token is read as "" */
void FUN_00ec3630(RecordHalf05a8df90 *half, u32 scope, u32 index, const char *settings)
{
    char value[0x20];
    char setting[0x20];
    char name[0x40];
    const char *rest = nextToken(settings, setting, sizeof(setting), D_15c3b7a, D_15c3b7a);
    while (*rest || setting[0]) {
        const char *p = nextToken(setting, name, sizeof(name), D_14ccdc0, D_15c3b7a);
        FUN_00ed2db0(p, value, sizeof(value), D_15c3b7a, D_15c3b7a);
        FUN_00ec1250(half, scope, index, name, sndxParseValue(value));
        rest = nextToken(rest, setting, sizeof(setting), D_15c3b7a, D_15c3b7a);
    }
}
