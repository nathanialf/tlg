/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: a list of up to 63 preprocessor definitions for a shader
 * build: pairs of a name and a value at +0x0, ended by a pair of nulls; the
 * names copied into 128-byte slots at +0x400 (strlcpy of 0x80); the number
 * of definitions at +0x2400 */
struct Defines00bd31e0 { /* derived name */

    struct Define {
        const char *name;  /* +0x0 */
        const char *value; /* +0x8 */
    };

    /* the name copied into its slot, the pair added and a pair of nulls
     * after it */
    void add(const char *name, const char *value) /* derived name */
    {
        strlcpy(names[count], name, sizeof names[0]);
        defines[count].name = names[count];
        defines[count].value = value;
        ++count;
        defines[count].name = 0;
        defines[count].value = 0;
    }

    Define defines[64];   /* +0x0 */
    char names[64][0x80]; /* +0x400 */
    unsigned count;       /* +0x2400 */
};

/* the base's own strings: the options' names and the value D_15b303f */
extern const char D_15b065d[9];
extern const char D_15b0666[10];
extern const char D_15b0670[14];
extern const char D_15b067e[13];
extern const char D_15b068b[15];
extern const char D_15b303f[2];

/* derived names: the definitions of the simulation's options set in the
 * flags, each defined as D_15b303f */
void FUN_00bd31e0(Defines00bd31e0 *defines, u32 flags) /* derived name */
{
    if (flags & 1)
        defines->add(D_15b065d, D_15b303f);
    if (flags & 2)
        defines->add(D_15b0666, D_15b303f);
    if (flags & 4)
        defines->add(D_15b0670, D_15b303f);
    if (flags & 8)
        defines->add(D_15b067e, D_15b303f);
    if (flags & 0x10)
        defines->add(D_15b068b, D_15b303f);
}
